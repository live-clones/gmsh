// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

// Automatic extrusion constraints: the volumes that are sweeps of one of their
// faces (the source) to another (the target), whatever the motion, are meshed
// in layers. Each vertex of the source with a curve of the volume not on the
// source or the target starts a chain of such curves (a link) ending on the
// target; the links can go through vertices (stations), where the lateral
// faces are cut by curves (sections of the sweep). Each lateral face has 4
// sides: a chain of curves at the bottom (on the source or a station), a chain
// at the top (on the target or a station), and two links (or a seam playing
// both). The inner vertices of the chains (imprinted on one face, as often in
// CAD files) have no link; those of the top must face those of the source (at
// the same fraction of the length of the chain).
//
// The nodes follow a law built from the geometry: on a lateral face, a
// transfinite interpolation between its 4 sides in its parameter plane; inside,
// a least-squares affine map of the boundary at each layer plus an
// interpolation of its residuals, projected on the target at the end.

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <numeric>
#include <set>
#include <tuple>
#include "GmshConfig.h"
#include "GmshMessage.h"
#include "GModel.h"
#include "Context.h"
#include "ExtrudeParams.h"
#include "MVertex.h"
#include "SPoint3KDTree.h"
#include "STensor3.h"
#include "fullMatrix.h"

#if defined(HAVE_MESH)
#include "BackgroundMeshTools.h"
#endif

namespace {

  // the parameter of a curve at a fraction of its length, and back
  class arcLength {
  private:
    std::vector<double> _u, _s;

  public:
    double length = 0.;
    arcLength() {}
    arcLength(GEdge *e)
    {
      Range<double> r = e->parBounds(0);
      const int n = 256;
      _u.resize(n + 1);
      _s.resize(n + 1);
      GPoint p0 = e->point(r.low());
      _u[0] = r.low();
      _s[0] = 0.;
      for(int i = 1; i <= n; i++) {
        _u[i] = r.low() + (r.high() - r.low()) * i / n;
        GPoint p = e->point(_u[i]);
        _s[i] = _s[i - 1] + std::sqrt((p.x() - p0.x()) * (p.x() - p0.x()) +
                                      (p.y() - p0.y()) * (p.y() - p0.y()) +
                                      (p.z() - p0.z()) * (p.z() - p0.z()));
        p0 = p;
      }
      length = _s[n];
      for(int i = 0; i <= n; i++)
        _s[i] = (length > 0.) ? _s[i] / length : (double)i / n;
    }
    static double interp(const std::vector<double> &x,
                         const std::vector<double> &y, double v)
    {
      if(v <= x.front()) return y.front();
      if(v >= x.back()) return y.back();
      std::size_t i = std::upper_bound(x.begin(), x.end(), v) - x.begin();
      double d = x[i] - x[i - 1];
      double a = (d > 0.) ? (v - x[i - 1]) / d : 0.;
      return y[i - 1] + a * (y[i] - y[i - 1]);
    }
    double param(double f) const { return interp(_s, _u, f); }
    double fraction(double u) const { return interp(_u, _s, u); }
  };

  // a chain of curves, from vertex a to vertex b (or back to a)
  struct chain {
    std::vector<GEdge *> curves;
    std::vector<int> sign; // orientation of each curve along the chain
    std::vector<GVertex *> inner; // the vertices between the curves
    std::vector<double> start; // fraction of the length where each curve starts
    GVertex *a = nullptr, *b = nullptr;
  };

  // the link of a source vertex: its chain of curves to the target, through
  // the stations, with the fraction of the sweep b at each of its vertices
  struct link {
    chain c;
    std::vector<GVertex *> v; // v[0] on the source, v.back() on the target
    std::vector<double> b;
  };

  // a lateral face of a sweep: its bottom and top chains, at fractions b0 and
  // b1 of the sweep, between the links of the source vertices l0 and l1
  struct lateralFace {
    GFace *face = nullptr;
    chain bottom, top;
    GVertex *l0 = nullptr, *l1 = nullptr;
    double b0 = 0., b1 = 1.;
    int column = -1; // the face at the bottom of its column (on the source)
    // the top vertex facing each inner vertex of the source chain of the
    // column, if any; and for each top curve, the source curves it copies
    std::vector<GVertex *> innerImage;
    std::vector<std::vector<int>> copyOf;
  };

  // a volume swept from its face s to its face t
  struct sweep {
    GRegion *region = nullptr;
    GFace *source = nullptr, *target = nullptr;
    std::map<GVertex *, link, GEntityPtrLessThan> links; // of each vertex
    std::vector<lateralFace> lateral;
    std::vector<std::vector<int>> columns; // the faces of each column, upwards
    std::vector<double> stations; // the fractions of the sweep of the stations
    double linkLength = 0.; // mean length of the links
    // some links much shorter than others, or the bottom of a lateral face
    // much shorter than its top (or the other way round)
    bool wedge = false;
  };

  template <class T> std::set<T *, GEntityPtrLessThan> asSet(std::vector<T *> v)
  { return std::set<T *, GEntityPtrLessThan>(v.begin(), v.end()); }

  double chainLength(const chain &ch)
  {
    double l = 0.;
    for(auto c : ch.curves) l += arcLength(c).length;
    return l;
  }

  // the chain of the curves c, between two end vertices (or from one back to
  // itself) through inner vertices that are not ends; from start if given,
  // otherwise from the end with the smaller tag
  template <class F>
  bool findChain(const std::vector<GEdge *> &c, F isEnd, GVertex *start,
                 chain &ch)
  {
    ch = chain();
    std::map<GVertex *, int, GEntityPtrLessThan> count;
    for(auto e : c) {
      if(!e->getBeginVertex() || !e->getEndVertex()) return false;
      count[e->getBeginVertex()]++;
      count[e->getEndVertex()]++;
    }
    std::vector<GVertex *> ends, marked;
    for(auto &v : count) {
      if(v.second % 2) ends.push_back(v.first);
      if(isEnd(v.first)) marked.push_back(v.first);
    }
    if(ends.size() == 2) {
      ch.a = ends[0];
      ch.b = ends[1];
      if(start == ch.b) std::swap(ch.a, ch.b);
    }
    else if(ends.empty() && marked.size() == 1)
      ch.a = ch.b = marked[0];
    else
      return false;
    if(!isEnd(ch.a) || !isEnd(ch.b) || (start && start != ch.a)) return false;
    std::set<GEdge *, GEntityPtrLessThan> left(c.begin(), c.end());
    GVertex *v = ch.a;
    double length = 0.;
    while(!left.empty()) {
      GEdge *next = nullptr;
      for(auto e : left)
        if(e->getBeginVertex() == v || e->getEndVertex() == v) {
          next = e;
          break;
        }
      if(!next) return false;
      left.erase(next);
      int sign = (next->getBeginVertex() == v) ? 1 : -1;
      ch.curves.push_back(next);
      ch.sign.push_back(sign);
      ch.start.push_back(length);
      length += arcLength(next).length;
      v = (sign > 0) ? next->getEndVertex() : next->getBeginVertex();
      if(!left.empty()) {
        if(isEnd(v)) return false; // inner vertices are not ends
        ch.inner.push_back(v);
      }
    }
    for(auto &f : ch.start) f = (length > 0.) ? f / length : 0.;
    return v == ch.b;
  }

  // the curve of a chain at fraction s of its length, and the fraction along
  // that curve (in its own direction)
  std::size_t chainCurve(const chain &ch, double s, double &f)
  {
    std::size_t k =
      std::upper_bound(ch.start.begin(), ch.start.end(), s) - ch.start.begin();
    k = std::min(std::max<std::size_t>(k, 1), ch.curves.size()) - 1;
    double e = (k + 1 < ch.start.size()) ? ch.start[k + 1] : 1.;
    f = (e > ch.start[k]) ? (s - ch.start[k]) / (e - ch.start[k]) : 0.;
    if(ch.sign[k] < 0) f = 1. - f;
    return k;
  }

  // The side of curve c to use for its parameters on face f. A curve on the
  // line where a periodic surface closes has two images in the parameter plane
  // (e.g. at u = 0 and at u = 2 pi). When it bounds two faces of this surface,
  // one on each side of the line (e.g. a ring cut by a section there), each
  // face uses the image on its own side: the one within its parametric bounds.
  // (For a seam of the face itself both are, and the caller chooses.)
  int sideOnFace(GEdge *c, GFace *f)
  {
    if(!c->isSeam(f)) return 1;
    Range<double> t = c->parBounds(0);
    Range<double> bu = f->parBounds(0), bv = f->parBounds(1);
    auto outside = [&](int dir) {
      SPoint2 p = c->reparamOnFace(f, 0.5 * (t.low() + t.high()), dir);
      return std::max({0., bu.low() - p.x(), p.x() - bu.high()}) +
             std::max({0., bv.low() - p.y(), p.y() - bv.high()});
    };
    return (outside(-1) < outside(1)) ? -1 : 1;
  }

  // the parameters on face of the chain at fraction s
  SPoint2 chainUV(const chain &ch, GFace *face, double s)
  {
    double f;
    std::size_t k = chainCurve(ch, s, f);
    GEdge *c = ch.curves[k];
    return c->reparamOnFace(face, arcLength(c).param(f), sideOnFace(c, face));
  }

  // the same chain, the other way round (from the same vertex if closed)
  void reverseChain(chain &ch)
  {
    std::reverse(ch.curves.begin(), ch.curves.end());
    std::reverse(ch.sign.begin(), ch.sign.end());
    for(auto &g : ch.sign) g = -g;
    std::reverse(ch.inner.begin(), ch.inner.end());
    if(ch.a != ch.b) std::swap(ch.a, ch.b);
    double length = 0.;
    std::vector<double> l;
    for(auto c : ch.curves) l.push_back(arcLength(c).length);
    ch.start.clear();
    for(auto x : l) {
      ch.start.push_back(length);
      length += x;
    }
    for(auto &x : ch.start) x = (length > 0.) ? x / length : 0.;
  }

  // the unit tangent of curve e at its vertex v, pointing into the curve
  SVector3 tangentAt(GEdge *e, GVertex *v)
  {
    Range<double> r = e->parBounds(0);
    bool begin = (e->getBeginVertex() == v);
    double u = begin ? r.low() : r.high();
    SVector3 t = e->firstDer(u);
    if(!begin) t *= -1.;
    double n = t.norm();
    return (n > 0.) ? t * (1. / n) : t;
  }

  // the unit vector from vertex a to vertex b
  SVector3 chord(GVertex *a, GVertex *b)
  {
    SVector3 d(b->x() - a->x(), b->y() - a->y(), b->z() - a->z());
    double n = d.norm();
    return (n > 0.) ? d * (1. / n) : d;
  }

  // the link from source vertex v: the curves of r not on s or t, through
  // vertices not on s, each time the one going on the straightest, to t
  bool findLink(GVertex *v, const std::set<GEdge *, GEntityPtrLessThan> &other,
                const std::set<GVertex *, GEntityPtrLessThan> &sv,
                const std::set<GVertex *, GEntityPtrLessThan> &tv, link &l)
  {
    l = link();
    std::vector<GEdge *> first;
    for(auto e : v->edges())
      if(other.count(e)) first.push_back(e);
    if(first.empty()) return true; // no link (an inner vertex of the source)
    if(first.size() > 1) {
      Msg::Debug(" - several links from point %d", v->tag());
      return false;
    }
    std::vector<GEdge *> curves;
    std::vector<GVertex *> verts(1, v);
    GEdge *e = first[0];
    GVertex *w = v;
    std::set<GEdge *, GEntityPtrLessThan> used;
    while(true) {
      if(e->degenerate(0) || !used.insert(e).second) return false;
      GVertex *b = e->getBeginVertex(), *n = e->getEndVertex();
      if(!b || !n || b == n) return false;
      if(n == w) std::swap(b, n);
      if(b != w) return false;
      curves.push_back(e);
      verts.push_back(n);
      if(tv.count(n)) break;
      if(sv.count(n)) {
        Msg::Debug(" - the curves from point %d reach the source at point %d",
                   v->tag(), n->tag());
        return false;
      }
      // go on with the curve the most in line with this one, by its tangent
      // or its chord (e.g. a half circle going round a hollow, whose tangent
      // turns as much as a section)
      SVector3 in = tangentAt(e, n) * -1., inChord = chord(w, n);
      GEdge *next = nullptr;
      double best = -2.;
      for(auto c : n->edges()) {
        if(c == e || !other.count(c)) continue;
        GVertex *o =
          (c->getBeginVertex() == n) ? c->getEndVertex() : c->getBeginVertex();
        if(!o || o == n) continue;
        double d =
          std::max(dot(in, tangentAt(c, n)), dot(inChord, chord(n, o)));
        if(d > best) {
          best = d;
          next = c;
        }
      }
      if(!next || best < 0.5) {
        Msg::Debug(" - the curves from point %d do not go on at point %d",
                   v->tag(), n->tag());
        return false;
      }
      e = next;
      w = n;
    }
    // the chain of the link, and the fractions of its length at its vertices
    l.v = verts;
    l.c.a = v;
    l.c.b = verts.back();
    double length = 0.;
    for(std::size_t k = 0; k < curves.size(); k++) {
      l.c.curves.push_back(curves[k]);
      l.c.sign.push_back(curves[k]->getBeginVertex() == verts[k] ? 1 : -1);
      l.c.start.push_back(length);
      length += arcLength(curves[k]).length;
      if(k + 1 < curves.size()) l.c.inner.push_back(verts[k + 1]);
    }
    for(auto &f : l.c.start) f = (length > 0.) ? f / length : 0.;
    l.b = l.c.start;
    l.b.push_back(1.);
    return true;
  }

  // The search for a sweep of volume r from its face s to its face t, in
  // steps: the links from the vertices of s to t, the fractions of the sweep
  // at the stations, the lateral faces, their columns from the source up, the
  // copies of the source curves in the top chains, and the check that all of
  // s and t is used
  struct sweepSearch {
    GRegion *r;
    GFace *s, *t;
    sweep &sw;
    std::set<GVertex *, GEntityPtrLessThan> sv, tv, images;
    std::set<GEdge *, GEntityPtrLessThan> se, te, other, linkCurves;
    std::set<GEdge *, GEntityPtrLessThan> sourceUsed, targetUsed;
    std::map<GVertex *, double, GEntityPtrLessThan> vb; // fraction at vertices
    std::map<GEdge *, GVertex *, GEntityPtrLessThan> linkOf; // link of curves
    std::vector<lateralFace> faces;

    sweepSearch(GRegion *r_, GFace *s_, GFace *t_, sweep &sw_)
      : r(r_), s(s_), t(t_), sw(sw_)
    {
    }
    // the fraction of the sweep at vertex v (-1 if not known)
    double vertexB(GVertex *v)
    {
      auto it = vb.find(v);
      return (it == vb.end()) ? -1. : it->second;
    }
    bool start()
    {
      if(s == t) return false;
      // (no entities embedded in the volume or its faces: an extruded mesh
      // cannot have nodes on them)
      if(!r->embeddedFaces().empty() || !r->embeddedEdges().empty() ||
         !r->embeddedVertices().empty())
        return false;
      for(auto f : r->faces())
        if(!f->embeddedEdges().empty() || !f->embeddedVertices().empty())
          return false;
      sv = asSet(s->vertices());
      tv = asSet(t->vertices());
      se = asSet(s->edges());
      te = asSet(t->edges());
      // the source can have more curves than the target, not fewer
      if(sv.empty() || se.empty() || sv.size() < tv.size() ||
         se.size() < te.size())
        return false;
      for(auto v : sv)
        if(tv.count(v)) return false;
      for(auto e : se)
        if(te.count(e) || e->degenerate(0)) return false;
      Msg::Debug("Volume %d: sweep from surface %d to %d?", r->tag(), s->tag(),
                 t->tag());
      sw = sweep();
      sw.region = r;
      sw.source = s;
      sw.target = t;
      for(auto e : asSet(r->edges()))
        if(!se.count(e) && !te.count(e)) other.insert(e);
      return true;
    }
    bool findLinks()
    {
      // the links, through the stations
      std::set<GVertex *, GEntityPtrLessThan> stationVertices;
      double minLength = 1e300, maxLength = 0.;
      for(auto v : sv) {
        link l;
        if(!findLink(v, other, sv, tv, l)) {
          Msg::Debug(" - no link from point %d to the target", v->tag());
          return false;
        }
        if(l.c.curves.empty()) continue;
        if(!images.insert(l.v.back()).second) return false;
        for(std::size_t k = 1; k + 1 < l.v.size(); k++)
          if(!stationVertices.insert(l.v[k]).second) return false;
        for(auto c : l.c.curves) linkCurves.insert(c);
        double length = chainLength(l.c);
        sw.linkLength += length;
        minLength = std::min(minLength, length);
        maxLength = std::max(maxLength, length);
        sw.links[v] = l;
      }
      if(sw.links.empty()) return false;
      sw.linkLength /= sw.links.size();
      // (nearly collapsed links: not a sweep)
      if(minLength < 0.01 * maxLength) {
        Msg::Debug(" - links of lengths from %g to %g", minLength, maxLength);
        return false;
      }
      sw.wedge = minLength < 0.1 * maxLength;

      return true;
    }
    bool findStations()
    {
      // the fraction of the sweep at the stations: the curves between them
      // (the sections) join vertices at the same fraction, the mean of their
      // fractions along their links
      for(auto v : sv) vb[v] = 0.;
      for(auto v : tv) vb[v] = 1.;
      std::map<GVertex *, std::pair<GVertex *, int>, GEntityPtrLessThan> where;
      for(auto &l : sw.links)
        for(std::size_t k = 1; k + 1 < l.second.v.size(); k++)
          where[l.second.v[k]] = {l.first, (int)k};
      std::map<GVertex *, GVertex *, GEntityPtrLessThan> parent;
      std::function<GVertex *(GVertex *)> root = [&](GVertex *v) {
        auto it = parent.find(v);
        if(it == parent.end() || it->second == v) return v;
        return it->second = root(it->second);
      };
      std::vector<GEdge *> sections;
      for(auto e : other) {
        if(linkCurves.count(e)) continue;
        GVertex *a = e->getBeginVertex(), *b = e->getEndVertex();
        if(!a || !b) return false;
        if(sv.count(a) || sv.count(b) || tv.count(a) || tv.count(b)) {
          Msg::Debug(" - curve %d joins a station to the source or the target",
                     e->tag());
          return false;
        }
        parent[root(a)] = root(b);
        sections.push_back(e);
      }
      std::map<GVertex *, std::pair<double, int>, GEntityPtrLessThan> mean;
      for(auto &w : where) {
        auto &m = mean[root(w.first)];
        m.first += sw.links[w.second.first].b[w.second.second];
        m.second++;
      }
      for(auto &w : where) {
        auto &m = mean[root(w.first)];
        double b = m.first / m.second;
        sw.links[w.second.first].b[w.second.second] = b;
        vb[w.first] = b;
      }
      // (the inner vertices of the sections, on no link)
      for(auto e : sections)
        for(auto v : {e->getBeginVertex(), e->getEndVertex()}) {
          if(vb.count(v)) continue;
          auto it = mean.find(root(v));
          if(it == mean.end()) return false;
          vb[v] = it->second.first / it->second.second;
        }
      for(auto &l : sw.links)
        for(std::size_t k = 0; k + 1 < l.second.b.size(); k++)
          if(l.second.b[k + 1] <= l.second.b[k]) return false;
      for(auto &v : vb)
        if(v.second > 0. && v.second < 1.) {
          bool found = false;
          for(auto x : sw.stations)
            if(std::abs(x - v.second) < 1e-12) found = true;
          if(!found) sw.stations.push_back(v.second);
        }
      std::sort(sw.stations.begin(), sw.stations.end());

      return true;
    }
    bool findLateralFaces()
    {
      // the lateral faces: each one between two links (or a seam), from its
      // bottom chain to its top chain
      for(auto &l : sw.links)
        for(auto c : l.second.c.curves) linkOf[c] = l.first;
      for(auto f : r->faces()) {
        if(f == s || f == t) continue;
        lateralFace L;
        L.face = f;
        std::set<GVertex *, GEntityPtrLessThan> sides;
        std::vector<GEdge *> rest;
        L.b0 = 2.;
        L.b1 = -1.;
        for(auto e : asSet(f->edges())) {
          auto it = linkOf.find(e);
          if(it == linkOf.end()) {
            rest.push_back(e);
            continue;
          }
          sides.insert(it->second);
          for(auto v : {e->getBeginVertex(), e->getEndVertex()}) {
            L.b0 = std::min(L.b0, vertexB(v));
            L.b1 = std::max(L.b1, vertexB(v));
          }
        }
        if(sides.empty() || sides.size() > 2 || L.b0 < 0. || L.b1 <= L.b0) {
          Msg::Debug(" - surface %d is not between two links", f->tag());
          return false;
        }
        std::vector<GEdge *> bottom, top;
        for(auto e : rest) {
          double x = vertexB(e->getBeginVertex()),
                 y = vertexB(e->getEndVertex());
          if(std::abs(x - L.b0) < 1e-12 && std::abs(y - L.b0) < 1e-12)
            bottom.push_back(e);
          else if(std::abs(x - L.b1) < 1e-12 && std::abs(y - L.b1) < 1e-12)
            top.push_back(e);
          else {
            Msg::Debug(" - curve %d of surface %d is neither at its bottom nor "
                       "at its top",
                       e->tag(), f->tag());
            return false;
          }
        }
        if(bottom.empty() || top.empty()) return false;
        if((L.b0 == 0.) != (se.count(bottom[0]) > 0)) return false;
        if((L.b1 == 1.) != (te.count(top[0]) > 0)) return false;
        // the side links must span [b0, b1]
        std::vector<GVertex *> lv(sides.begin(), sides.end());
        for(auto l : lv) {
          const link &k = sw.links[l];
          auto in = [&](double b) {
            return b >= L.b0 - 1e-12 && b <= L.b1 + 1e-12;
          };
          for(std::size_t i = 0; i < k.c.curves.size(); i++) {
            bool inFace = false;
            for(auto e : f->edges())
              if(e == k.c.curves[i]) inFace = true;
            if(inFace != (in(k.b[i]) && in(k.b[i + 1]))) return false;
          }
        }
        L.l0 = lv[0];
        L.l1 = lv.back();
        faces.push_back(L);
      }

      return true;
    }
    bool stackColumns()
    {
      // the columns of faces, from the source upwards: the bottom of a face is
      // the top of the face below it, and the links of its sides stay the same
      // (l0 at the start of the chains)
      std::map<GVertex *, GVertex *, GEntityPtrLessThan> at; // link of a vertex
      for(auto &l : sw.links)
        for(auto v : l.second.v) at[v] = l.first;
      auto vertexAt = [&](GVertex *l, double b) -> GVertex * {
        const link &k = sw.links[l];
        for(std::size_t i = 0; i < k.v.size(); i++)
          if(std::abs(k.b[i] - b) < 1e-12) return k.v[i];
        return nullptr;
      };
      std::vector<bool> done(faces.size(), false);
      std::vector<int> order;
      for(std::size_t pass = 0; pass <= sw.stations.size(); pass++) {
        for(std::size_t i = 0; i < faces.size(); i++) {
          lateralFace &L = faces[i];
          if(done[i]) continue;
          std::vector<GEdge *> bottom, top;
          for(auto e : asSet(L.face->edges())) {
            if(linkOf.count(e)) continue;
            if(std::abs(vertexB(e->getBeginVertex()) - L.b0) < 1e-12)
              bottom.push_back(e);
            else
              top.push_back(e);
          }
          if(L.b0 == 0.) {
            // a face on the source: its chain from the end with the smaller tag
            auto onSide = [&](GVertex *v) {
              return v == vertexAt(L.l0, 0.) || v == vertexAt(L.l1, 0.);
            };
            if(!findChain(bottom, onSide, nullptr, L.bottom)) return false;
            L.l0 = at[L.bottom.a];
            L.l1 = at[L.bottom.b];
            L.column = order.size();
          }
          else {
            // the face below: its top is this bottom
            int below = -1;
            for(auto j : order) {
              const lateralFace &B = faces[j];
              if(std::abs(B.b1 - L.b0) > 1e-12) continue;
              for(auto e : B.top.curves)
                if(std::find(bottom.begin(), bottom.end(), e) != bottom.end())
                  below = j;
            }
            if(below < 0) continue; // not yet
            const lateralFace &B = faces[below];
            if(B.top.curves.size() != bottom.size()) return false;
            L.bottom = B.top;
            L.l0 = B.l0;
            L.l1 = B.l1;
            L.column = B.column;
          }
          auto onSideTop = [&](GVertex *v) {
            return v == vertexAt(L.l0, L.b1) || v == vertexAt(L.l1, L.b1);
          };
          if(!findChain(top, onSideTop, vertexAt(L.l0, L.b1), L.top))
            return false;
          // a closed top goes round the way the bottom does
          if(L.top.a == L.top.b) {
            SPoint2 s0 = chainUV(L.bottom, L.face, 1e-3);
            if(chainUV(L.top, L.face, 1. - 1e-3).distance(s0) <
               chainUV(L.top, L.face, 1e-3).distance(s0))
              reverseChain(L.top);
          }
          done[i] = true;
          order.push_back(i);
        }
      }
      for(auto d : done)
        if(!d) {
          Msg::Debug(" - lateral surfaces not stacked on the source");
          return false;
        }
      sw.lateral.clear();
      std::map<int, int> index;
      for(auto i : order) {
        index[i] = sw.lateral.size();
        sw.lateral.push_back(faces[i]);
      }
      for(auto &L : sw.lateral) L.column = index[order[L.column]];
      sw.columns.clear();
      std::map<int, int> columnOf;
      for(std::size_t i = 0; i < sw.lateral.size(); i++) {
        lateralFace &L = sw.lateral[i];
        if(!columnOf.count(L.column)) {
          columnOf[L.column] = sw.columns.size();
          sw.columns.push_back({});
        }
        sw.columns[columnOf[L.column]].push_back(i);
      }

      return true;
    }
    bool findCopies()
    {
      // each inner vertex of a top chain faces an inner vertex of the source
      // chain of its column, and each top curve copies the source curves
      // between them
      const double tol = 1e-6;
      for(auto &L : sw.lateral) {
        const chain &src = sw.lateral[L.column].bottom;
        L.innerImage.assign(src.inner.size(), nullptr);
        std::vector<std::size_t> cut(1, 0);
        for(std::size_t j = 0; j < L.top.inner.size(); j++) {
          double ft = L.top.start[j + 1];
          std::size_t k = 0;
          while(k < src.inner.size() && std::abs(src.start[k + 1] - ft) > tol)
            k++;
          if(k == src.inner.size()) {
            Msg::Debug(" - point %d of surface %d faces no point of the "
                       "source",
                       L.top.inner[j]->tag(), L.face->tag());
            return false;
          }
          L.innerImage[k] = L.top.inner[j];
          cut.push_back(k + 1);
        }
        cut.push_back(src.curves.size());
        L.copyOf.clear();
        for(std::size_t j = 0; j + 1 < cut.size(); j++) {
          if(cut[j + 1] <= cut[j]) return false;
          std::vector<int> c;
          for(std::size_t k = cut[j]; k < cut[j + 1]; k++) c.push_back(k);
          L.copyOf.push_back(c);
        }
        if(L.b0 == 0.)
          for(auto e : L.bottom.curves)
            if(!sourceUsed.insert(e).second) return false;
        if(L.b1 == 1.)
          for(auto e : L.top.curves)
            if(!targetUsed.insert(e).second) return false;
      }
      for(auto &L : sw.lateral) {
        double b = chainLength(L.bottom), t = chainLength(L.top);
        if(std::min(b, t) < 0.01 * std::max(b, t)) {
          Msg::Debug(" - surface %d of lengths %g and %g at its ends",
                     L.face->tag(), b, t);
          return false;
        }
        if(std::min(b, t) < 0.1 * std::max(b, t)) sw.wedge = true;
      }
      return true;
    }
    bool usesAll()
    {
      // all the curves and points of s and t are on the lateral faces
      std::size_t ns = 0, nt = 0;
      for(auto &L : sw.lateral) {
        if(L.b0 == 0.) ns += L.bottom.inner.size();
        if(L.b1 == 1.) nt += L.top.inner.size();
      }
      bool ok =
        sourceUsed.size() == se.size() && targetUsed.size() == te.size() &&
        ns + sw.links.size() == sv.size() && nt + images.size() == tv.size();
      if(!ok)
        Msg::Debug(" - source %zu/%zu curves, %zu+%zu/%zu points; target "
                   "%zu/%zu curves, %zu+%zu/%zu points",
                   sourceUsed.size(), se.size(), ns, sw.links.size(), sv.size(),
                   targetUsed.size(), te.size(), nt, images.size(), tv.size());
      return ok;
    }
  };

  // whether region r is a sweep from its face s to its face t
  bool findSweep(GRegion *r, GFace *s, GFace *t, sweep &sw)
  {
    sweepSearch x(r, s, t, sw);
    return x.start() && x.findLinks() && x.findStations() &&
           x.findLateralFaces() && x.stackColumns() && x.findCopies() &&
           x.usesAll();
  }

  // the law of a sweep: where a node of the source is at the fraction b of the
  // sweep (or a node at fraction a, as computed by the law)
  class sweepLaw : public ExtrudeLaw {
  private:
    // the paths on a lateral face: its sides in its parameter plane
    struct lateralUV {
      int dir[2] = {1, 1}; // the pcurves of the links (sides of a seam)
      SPoint2 corner[4]; // bottom start, bottom end, top start, top end
    };
    sweep _sw;
    std::map<GEdge *, arcLength, GEntityPtrLessThan> _arc;
    std::vector<lateralUV> _uv;
    // the boundary nodes of the source, by coordinates: their linked vertex,
    // or their column and their fraction along its source chain (and the
    // inner source vertex they are, if any)
    struct boundaryNode {
      GVertex *v = nullptr;
      int column = -1, inner = -1;
      double s = 0.;
    };
    mutable std::map<std::array<double, 3>, boundaryNode> _boundary;
    // the same at the fractions a of the stations: by their positions there
    mutable std::map<double, std::map<std::array<double, 3>, boundaryNode>>
      _levels;
    mutable std::size_t _signature = 0;
    // the affine map and the residuals of the boundary at each fraction
    struct frame {
      SVector3 c0, c1;
      double B[3][3];
      std::vector<SVector3> p, r;
      std::vector<SPoint2> uv; // at the end: on the target, to start projecting
    };
    mutable std::map<double, frame> _frames;
    // the side of the curves on the faces (see sideOnFace)
    mutable std::map<std::pair<GEdge *, GFace *>, int> _side;
    mutable std::mutex _mutex;
    // the target meshed by another sweep: the nodes inside are put on its
    // nodes
    bool _snap = false;
    mutable SPoint3Search _targetNodes;
    mutable bool _targetIndexed = false;

    const arcLength &arc(GEdge *e) const { return _arc.at(e); }
    int side(GEdge *c, GFace *f) const
    {
      auto k = std::make_pair(c, f);
      auto it = _side.find(k);
      if(it != _side.end()) return it->second;
      return _side[k] = sideOnFace(c, f);
    }
    // the curve of link l at fraction b of the sweep, and its parameter; at a
    // station, the curve above it if from is true (the one below otherwise)
    GEdge *linkCurve(GVertex *l, double b, double &u, bool above = false) const
    {
      const link &k = _sw.links.at(l);
      std::size_t i = 0;
      while(i + 2 < k.b.size() && (above ? b >= k.b[i + 1] : b > k.b[i + 1]))
        i++;
      double f = (b - k.b[i]) / (k.b[i + 1] - k.b[i]);
      f = std::min(1., std::max(0., f));
      if(k.c.sign[i] < 0) f = 1. - f;
      GEdge *c = k.c.curves[i];
      u = arc(c).param(f);
      return c;
    }
    // the parameters of a chain at fraction s on a face
    SPoint2 chainParam(const chain &ch, GFace *face, double s) const
    {
      double f;
      std::size_t k = chainCurve(ch, s, f);
      GEdge *c = ch.curves[k];
      return c->reparamOnFace(face, arc(c).param(f), side(c, face));
    }
    SPoint2 linkUV(const lateralFace &L, const lateralUV &u, int i,
                   double b) const
    {
      // (the curve of the link on this face: above its bottom)
      double t;
      GEdge *c = linkCurve(i ? L.l1 : L.l0, b, t, b < L.b1);
      // (the two sides of a seam of the face; otherwise the side of the face)
      return c->reparamOnFace(L.face, t,
                              (L.l0 == L.l1) ? u.dir[i] : side(c, L.face));
    }
    void setLateral(const lateralFace &L)
    {
      lateralUV u;
      // the sides of a seam: the pcurve starting next to each end of the chain
      SPoint2 s0 = chainParam(L.bottom, L.face, 1e-3);
      SPoint2 s1 = chainParam(L.bottom, L.face, 1. - 1e-3);
      if(L.l0 == L.l1) {
        u.dir[0] = 1;
        u.dir[1] = -1;
        SPoint2 a = linkUV(L, u, 0, L.b0), b = linkUV(L, u, 1, L.b0);
        if(a.distance(s0) + b.distance(s1) > a.distance(s1) + b.distance(s0))
          std::swap(u.dir[0], u.dir[1]);
      }
      for(int i = 0; i < 2; i++) {
        u.corner[i] = linkUV(L, u, i, L.b0);
        u.corner[2 + i] = linkUV(L, u, i, L.b1);
      }
      _uv.push_back(u);
    }
    // the point of a chain at fraction s
    SPoint3 chainPoint(const chain &ch, double s) const
    {
      double f;
      std::size_t k = chainCurve(ch, s, f);
      GEdge *c = ch.curves[k];
      GPoint p = c->point(arc(c).param(f));
      return SPoint3(p.x(), p.y(), p.z());
    }
    // the transfinite interpolation of the sides of lateral face i (on its
    // bottom and top chains: their points, as the nodes of their meshes)
    SPoint3 lateralPoint(int i, double s, double b) const
    {
      const lateralFace &L = _sw.lateral[i];
      const lateralUV &u = _uv[i];
      double t = (b - L.b0) / (L.b1 - L.b0);
      if(t <= 0.) return chainPoint(L.bottom, s);
      if(t >= 1.) return chainPoint(L.top, s);
      SPoint2 S = chainParam(L.bottom, L.face, s);
      SPoint2 T = chainParam(L.top, L.face, s);
      SPoint2 L0 = linkUV(L, u, 0, b), L1 = linkUV(L, u, 1, b);
      SPoint2 uv =
        S * (1. - t) + T * t + L0 * (1. - s) + L1 * s -
        (u.corner[0] * ((1. - s) * (1. - t)) + u.corner[1] * (s * (1. - t)) +
         u.corner[2] * ((1. - s) * t) + u.corner[3] * (s * t));
      GPoint p = L.face->point(uv.x(), uv.y());
      return SPoint3(p.x(), p.y(), p.z());
    }
    // the position of a boundary node at fraction b
    SPoint3 boundaryPoint(const boundaryNode &n, const SPoint3 &p,
                          double b) const
    {
      if(b <= 0.) return p;
      if(n.v) {
        const link &k = _sw.links.at(n.v);
        for(std::size_t i = 1; i < k.v.size(); i++)
          if(b == k.b[i]) return k.v[i]->xyz(); // at a station or the end
        double u;
        GEdge *c = linkCurve(n.v, b, u);
        GPoint q = c->point(u);
        return SPoint3(q.x(), q.y(), q.z());
      }
      // the face of the column at b; at the top of a face, the vertex the
      // inner vertex faces, if any
      const std::vector<int> &col = _sw.columns[n.column];
      int i = col.back();
      for(auto j : col)
        if(b < _sw.lateral[j].b1) {
          i = j;
          break;
        }
      for(auto j : col) {
        const lateralFace &L = _sw.lateral[j];
        if(b == L.b1 && n.inner >= 0 && L.innerImage[n.inner])
          return L.innerImage[n.inner]->xyz();
      }
      return lateralPoint(i, n.s, b);
    }
    // the parameters on the target of the image of a boundary node
    SPoint2 targetParam(const boundaryNode &n) const
    {
      if(n.v) return _sw.links.at(n.v).v.back()->reparamOnFace(_sw.target, 1);
      const lateralFace &L = _sw.lateral[_sw.columns[n.column].back()];
      if(n.inner >= 0 && L.innerImage[n.inner])
        return L.innerImage[n.inner]->reparamOnFace(_sw.target, 1);
      return chainParam(L.top, _sw.target, n.s);
    }
    // the boundary nodes of the source as meshed now
    void indexBoundary() const
    {
      // (a new mesh can have the same numbers of nodes, numbered the same,
      // e.g. when meshing again with a guiding field: their positions too)
      std::size_t sig = 0;
      std::hash<double> h;
      for(auto v : _sw.source->vertices()) sig += v->mesh_vertices.size();
      for(auto e : _sw.source->edges()) {
        const std::vector<MVertex *> &mv = e->mesh_vertices;
        sig = sig * 31 + mv.size();
        if(mv.empty()) continue;
        for(auto w : {mv[0], mv[mv.size() / 2]})
          sig =
            sig * 31 + w->getNum() + h(w->x()) + 3 * h(w->y()) + 7 * h(w->z());
      }
      if(sig == _signature && !_boundary.empty()) return;
      _signature = sig;
      _boundary.clear();
      _levels.clear();
      _frames.clear();
      _targetIndexed = false;
      auto add = [&](MVertex *mv, const boundaryNode &n) {
        _boundary[{mv->x(), mv->y(), mv->z()}] = n;
      };
      for(auto &l : _sw.links) {
        boundaryNode n;
        n.v = l.first;
        for(auto mv : l.first->mesh_vertices) add(mv, n);
        if(l.first->mesh_vertices.empty())
          _boundary[{l.first->x(), l.first->y(), l.first->z()}] = n;
      }
      for(std::size_t ci = 0; ci < _sw.columns.size(); ci++) {
        const chain &ch = _sw.lateral[_sw.columns[ci][0]].bottom;
        for(std::size_t k = 0; k < ch.curves.size(); k++) {
          GEdge *c = ch.curves[k];
          double e = (k + 1 < ch.start.size()) ? ch.start[k + 1] : 1.;
          for(auto mv : c->mesh_vertices) {
            double t;
            if(!mv->getParameter(0, t)) t = c->parFromPoint(mv->point());
            double f = arc(c).fraction(t);
            if(ch.sign[k] < 0) f = 1. - f;
            boundaryNode n;
            n.column = ci;
            n.s = ch.start[k] + f * (e - ch.start[k]);
            add(mv, n);
          }
          if(k + 1 < ch.curves.size()) {
            boundaryNode n;
            n.column = ci;
            n.s = e;
            n.inner = k;
            for(auto mv : ch.inner[k]->mesh_vertices) add(mv, n);
          }
        }
      }
    }
    // the boundary nodes at fraction a, by their positions there
    const std::map<std::array<double, 3>, boundaryNode> &level(double a) const
    {
      auto it = _levels.find(a);
      if(it != _levels.end()) return it->second;
      std::map<std::array<double, 3>, boundaryNode> m;
      for(auto &n : _boundary) {
        SPoint3 p(n.first[0], n.first[1], n.first[2]);
        SPoint3 q = boundaryPoint(n.second, p, a);
        m[{q.x(), q.y(), q.z()}] = n.second;
      }
      return _levels[a] = m;
    }
    const frame &getFrame(double b) const
    {
      auto it = _frames.find(b);
      if(it != _frames.end()) return it->second;
      frame f;
      for(auto &n : _boundary) {
        SPoint3 p(n.first[0], n.first[1], n.first[2]);
        f.p.push_back(SVector3(p.x(), p.y(), p.z()));
        SPoint3 q = boundaryPoint(n.second, p, b);
        f.r.push_back(SVector3(q.x(), q.y(), q.z()));
        if(b >= 1.) f.uv.push_back(targetParam(n.second));
      }
      const double N = f.p.size();
      for(std::size_t i = 0; i < f.p.size(); i++) {
        f.c0 += f.p[i] * (1. / N);
        f.c1 += f.r[i] * (1. / N);
      }
      // B = M C^+ with C = sum x x^T, M = sum y x^T
      STensor3 C(0.);
      double M[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
      for(std::size_t i = 0; i < f.p.size(); i++) {
        SVector3 x = f.p[i] - f.c0, y = f.r[i] - f.c1;
        for(int a = 0; a < 3; a++)
          for(int c = 0; c < 3; c++) {
            C(a, c) += x[a] * x[c];
            M[a][c] += y[a] * x[c];
          }
      }
      fullMatrix<double> V(3, 3);
      fullVector<double> S(3);
      C.eig(V, S, true);
      double smax =
        std::max(std::abs(S(0)), std::max(std::abs(S(1)), std::abs(S(2))));
      double Ci[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
      for(int k = 0; k < 3; k++) {
        if(std::abs(S(k)) <= 1e-12 * smax) continue;
        for(int a = 0; a < 3; a++)
          for(int c = 0; c < 3; c++) Ci[a][c] += V(a, k) * V(c, k) / S(k);
      }
      for(int a = 0; a < 3; a++)
        for(int c = 0; c < 3; c++) {
          f.B[a][c] = 0.;
          for(int k = 0; k < 3; k++) f.B[a][c] += M[a][k] * Ci[k][c];
        }
      // the residuals of the boundary nodes
      for(std::size_t i = 0; i < f.p.size(); i++) f.r[i] -= affine(f, f.p[i]);
      return _frames[b] = f;
    }
    static SVector3 affine(const frame &f, const SVector3 &p)
    {
      SVector3 x = p - f.c0, q = f.c1;
      for(int a = 0; a < 3; a++)
        for(int c = 0; c < 3; c++) q[a] += f.B[a][c] * x[c];
      return q;
    }

  public:
    sweepLaw(const sweep &sw) : _sw(sw)
    {
      for(auto &l : sw.links)
        for(auto c : l.second.c.curves) _arc[c] = arcLength(c);
      for(auto &L : sw.lateral) {
        for(auto c : L.bottom.curves) _arc[c] = arcLength(c);
        for(auto c : L.top.curves) _arc[c] = arcLength(c);
      }
      for(auto &L : sw.lateral) setLateral(L);
    }
    void snapToTarget() { _snap = true; }
    void move(double a, double b, double &x, double &y,
              double &z) const override
    {
      if(b == a) return;
      std::lock_guard<std::mutex> lock(_mutex);
      indexBoundary();
      SPoint3 p(x, y, z), q;
      const std::map<std::array<double, 3>, boundaryNode> &nodes =
        (a > 0.) ? level(a) : _boundary;
      auto it = nodes.find({x, y, z});
      if(it == nodes.end() && a > 0.) {
        // a vertex at a station: the source vertex of its link
        const double tol = 1e-12 * CTX::instance()->lc;
        for(auto &l : _sw.links)
          for(std::size_t i = 1; i < l.second.v.size(); i++)
            if(std::abs(l.second.b[i] - a) < 1e-12 &&
               p.distance(l.second.v[i]->xyz()) <= tol) {
              boundaryNode n;
              n.v = l.first;
              q = boundaryPoint(n, p, b);
              x = q.x();
              y = q.y();
              z = q.z();
              return;
            }
        Msg::Warning("Point (%g, %g, %g) not found at %g of the sweep of "
                     "volume %d",
                     x, y, z, a, _sw.region->tag());
        return;
      }
      if(it == nodes.end()) {
        // a vertex of the source not meshed yet (when meshing its link)
        const double tol = 1e-12 * CTX::instance()->lc;
        for(auto &l : _sw.links) {
          if(p.distance(l.first->xyz()) <= tol) {
            boundaryNode n;
            n.v = l.first;
            q = boundaryPoint(n, p, b);
            x = q.x();
            y = q.y();
            z = q.z();
            return;
          }
        }
      }
      if(it != nodes.end()) { q = boundaryPoint(it->second, p, b); }
      else {
        // inside: the affine map of the boundary and its residuals, weighted
        // by the inverse squared distances to the boundary nodes
        const frame &f = getFrame(b);
        SVector3 P(x, y, z), Q = affine(f, P), R(0., 0., 0.);
        SPoint2 uv(0., 0.);
        double w = 0.;
        for(std::size_t i = 0; i < f.p.size(); i++) {
          double d2 = (P - f.p[i]).normSq();
          if(d2 == 0.) { d2 = 1e-300; }
          R += f.r[i] * (1. / d2);
          if(!f.uv.empty()) uv += f.uv[i] * (1. / d2);
          w += 1. / d2;
        }
        if(w > 0.) {
          Q += R * (1. / w);
          uv *= 1. / w;
        }
        q = SPoint3(Q.x(), Q.y(), Q.z());
        if(b >= 1.) {
          // projected on the target, from the parameters of the boundary
          double guess[2] = {uv.x(), uv.y()};
          GPoint g = _sw.target->closestPointFromTrustedGuess(q, guess);
          if(g.succeeded()) q = SPoint3(g.x(), g.y(), g.z());
          if(_snap) {
            if(!_targetIndexed) {
              _targetNodes.clear();
              for(auto v : _sw.target->mesh_vertices)
                _targetNodes.points().push_back(v->point());
              if(_targetNodes.size()) _targetNodes.build();
              _targetIndexed = true;
            }
            std::size_t k;
            double d2;
            if(_targetNodes.size() && _targetNodes.nearest(q, 1, &k, &d2))
              q = _targetNodes.point(k);
          }
        }
      }
      x = q.x();
      y = q.y();
      z = q.z();
    }
  };

  bool hasExtrusion(GEntity *e)
  {
    if(e->dim() == 1) return static_cast<GEdge *>(e)->meshAttributes.extrude;
    if(e->dim() == 2) return static_cast<GFace *>(e)->meshAttributes.extrude;
    if(e->dim() == 3) return static_cast<GRegion *>(e)->meshAttributes.extrude;
    return false;
  }

  // the role of an entity in a sweep: extruded from, or copied from, a source
  // entity (the first curve of a chain), or a chain of curves (signed tags),
  // over the part [a, b] of the sweep
  // the mode of an entity kept as it is by a sweep closing a cycle of copies
  const int KEPT = -1;

  struct role {
    int mode;
    GEntity *source;
    std::vector<int> chain;
    double a = 0., b = 1.;
    const sweep *sw = nullptr; // the sweep giving the role
    // can be glued to the role of another sweep: a link over the whole sweep,
    // or a lateral face between single curves over the whole sweep (with the
    // curves of its links), in a sweep without stations
    bool simple = false;
    std::vector<GEntity *> sides;
    bool operator==(const role &o) const
    {
      return mode == o.mode && source == o.source && chain == o.chain &&
             a == o.a && b == o.b;
    }
  };

  void roles(const sweep &sw, std::vector<std::pair<GEntity *, role>> &r)
  {
    auto add = [&](GEntity *e, int mode, GEntity *source,
                   const std::vector<int> &chain, double a, double b) {
      role x;
      x.mode = mode;
      x.source = source;
      x.chain = chain;
      x.a = a;
      x.b = b;
      x.sw = &sw;
      r.push_back({e, x});
      return &r.back().second;
    };
    add(sw.region, EXTRUDED_ENTITY, sw.source, {}, 0., 1.);
    add(sw.target, COPIED_ENTITY, sw.source, {}, 0., 1.);
    auto tags = [](const chain &ch, const std::vector<int> &k) {
      std::vector<int> t;
      if(k.size() > 1)
        for(auto i : k) t.push_back(ch.sign[i] * ch.curves[i]->tag());
      return t;
    };
    for(auto &L : sw.lateral) {
      // extruded from its bottom chain; its top curves are copies of the
      // source curves below them
      std::vector<int> all(L.bottom.curves.size());
      std::iota(all.begin(), all.end(), 0);
      role *x = add(L.face, EXTRUDED_ENTITY, L.bottom.curves[0],
                    tags(L.bottom, all), L.b0, L.b1);
      if(sw.stations.empty() && L.bottom.curves.size() == 1 &&
         L.top.curves.size() == 1) {
        x->simple = true;
        for(auto l : {L.l0, L.l1})
          x->sides.push_back(sw.links.at(l).c.curves[0]);
      }
      const chain &src = sw.lateral[L.column].bottom;
      for(std::size_t j = 0; j < L.top.curves.size(); j++)
        add(L.top.curves[j], COPIED_ENTITY, src.curves[L.copyOf[j][0]],
            tags(src, L.copyOf[j]), 0., L.b1);
    }
    for(auto &l : sw.links)
      for(std::size_t i = 0; i < l.second.c.curves.size(); i++) {
        role *x = add(l.second.c.curves[i], EXTRUDED_ENTITY, l.second.v[i], {},
                      l.second.b[i], l.second.b[i + 1]);
        x->simple = sw.stations.empty() && l.second.c.curves.size() == 1;
      }
  }

  // the number of elements along the links, from the element size if size > 0,
  // otherwise from the mesh sizes and the transfinite curves
  int numLayers(const sweep &sw, double size)
  {
    int n = 1;
    for(auto &l : sw.links) {
      double sum = 0.;
      for(auto e : l.second.c.curves) {
        if(size <= 0. && e->meshAttributes.method == MESH_TRANSFINITE) {
          sum += e->meshAttributes.nbPointsTransfinite - 1;
          continue;
        }
        Range<double> r = e->parBounds(0);
        const int N = 20;
        GPoint p0 = e->point(r.low());
        for(int i = 1; i <= N; i++) {
          double u = r.low() + (r.high() - r.low()) * i / N;
          double um = r.low() + (r.high() - r.low()) * (i - 0.5) / N;
          GPoint p = e->point(u), pm = e->point(um);
          double ds = std::sqrt((p.x() - p0.x()) * (p.x() - p0.x()) +
                                (p.y() - p0.y()) * (p.y() - p0.y()) +
                                (p.z() - p0.z()) * (p.z() - p0.z()));
          p0 = p;
          double h = size;
#if defined(HAVE_MESH)
          if(h <= 0.) h = BGM_MeshSize(e, um, 0, pm.x(), pm.y(), pm.z());
#else
          if(h <= 0.) h = CTX::instance()->lc / 10.;
#endif
          if(h > 0.) sum += ds / h;
        }
      }
      n = std::max(n, (int)std::ceil(sum - 1e-6));
    }
    return n;
  }

  // the layers of the part [a, b] of a sweep whose layers are ne (numbers of
  // elements) and h (cumulative heights), cut at the stations
  void restrictLayers(const std::vector<int> &ne, const std::vector<double> &h,
                      const std::vector<double> &stations, double a, double b,
                      std::vector<int> &ne1, std::vector<double> &h1)
  {
    ne1.clear();
    h1.clear();
    double h0 = 0.;
    for(std::size_t i = 0; i < h.size(); i++) {
      std::vector<double> cuts = {h0};
      for(double c : stations)
        if(c > h0 + 1e-12 && c < h[i] - 1e-12) cuts.push_back(c);
      cuts.push_back(h[i]);
      for(std::size_t j = 0; j + 1 < cuts.size(); j++) {
        if(cuts[j] < a - 1e-12 || cuts[j + 1] > b + 1e-12) continue;
        ne1.push_back(std::max(
          1, (int)std::lround(ne[i] * (cuts[j + 1] - cuts[j]) / (h[i] - h0))));
        h1.push_back((cuts[j + 1] - a) / (b - a));
      }
      h0 = h[i];
    }
    if(h1.empty()) { // (a copy only uses the end)
      ne1.push_back(1);
      h1.push_back(1.);
    }
    h1.back() = 1.;
  }

} // namespace

std::vector<int> GModel::addAutomaticExtrusionConstraints(
  const std::vector<int> &regionTags, const std::vector<int> &sourceTags,
  const std::vector<int> &numElements, const std::vector<double> &heights,
  bool recombine, double size)
{
  Msg::Info("Setting automatic extrusion constraints...");
  if(!numElements.empty() &&
     !ExtrudeParams::checkLayers(numElements, heights, true))
    return {};
  if(!numElements.empty() && size > 0.) {
    Msg::Error("Automatic extrusion takes either a number of elements or an "
               "element size, not both");
    return {};
  }

  std::vector<GRegion *> regs;
  if(regionTags.empty()) regs.insert(regs.end(), firstRegion(), lastRegion());
  for(auto t : regionTags) {
    GRegion *r = getRegionByTag(t);
    if(r)
      regs.push_back(r);
    else
      Msg::Error("Unknown volume %d for automatic extrusion", t);
  }
  std::set<int> sources(sourceTags.begin(), sourceTags.end());

  // the possible sweeps of each volume
  std::vector<std::vector<sweep>> cand(regs.size());
  for(std::size_t i = 0; i < regs.size(); i++) {
    GRegion *r = regs[i];
    if(r->meshAttributes.extrude ||
       r->meshAttributes.method == MESH_TRANSFINITE)
      continue;
    std::vector<sweep> all;
    for(auto s : r->faces())
      for(auto t : r->faces()) {
        sweep sw;
        if(findSweep(r, s, t, sw)) all.push_back(sw);
      }
    std::string list;
    for(auto &sw : all)
      list += " " + std::to_string(sw.source->tag()) + "->" +
              std::to_string(sw.target->tag()) + (sw.wedge ? " (wedge)" : "");
    Msg::Debug("Volume %d: %zu possible sweeps:%s", r->tag(), all.size(),
               list.c_str());
    // the given sources, if one of them can be
    std::vector<sweep> given;
    for(auto &sw : all)
      if(sources.count(sw.source->tag())) given.push_back(sw);
    cand[i] = given.empty() ? all : given;
  }

  // choose the sweeps one at a time: the ones that are not wedges first (with
  // links much shorter on one side than on the other, or lateral faces much
  // shorter at one end: the elements fold on the thin side), then those
  // agreeing with most of the sweeps already chosen, then those of the
  // volumes with the fewest possible sweeps left (their neighbours then
  // follow them), then the sweeps with the fewest stations (a sweep across a
  // profile cut by many sections is worse than along it), then the shortest
  // links. A first choice can lock its neighbours out: the choices are made
  // again from each possible first sweep (for not too many), keeping those
  // sweeping the most volumes. The roles are stored by dimension and tag
  // (GEntityPtrLessThan only compares the tags).
  //
  // An entity can have roles in several sweeps if they give it the same mesh
  // (glued sweeps): the same role; for a curve, copies of the same curve, or
  // links over whole sweeps (whose numbers of layers are then tied); for a
  // face (meshed with quadrangles), a lateral face of two sweeps whose links
  // are the bottom curves of the other one, or a lateral face of a sweep that
  // is the target of another one, whose source is a lateral face as well (its
  // structured mesh is copied, on the nodes of the target).
  // (links of two sweeps going opposite ways, and lateral faces between them,
  // get the same mesh only if the layers are the same both ways)
  bool symmetric = true;
  {
    std::vector<int> n = numElements;
    std::vector<double> h = heights, dh;
    if(n.empty()) n.push_back(1);
    if(h.empty())
      for(std::size_t k = 0; k < n.size(); k++)
        h.push_back((k + 1.) / n.size());
    for(std::size_t k = 0; k < h.size(); k++)
      dh.push_back(h[k] - (k ? h[k - 1] : 0.));
    for(std::size_t k = 0, l = n.size() - 1; k < n.size(); k++, l--)
      if(n[k] != n[l] || std::abs(dh[k] - dh[l]) > 1e-12) symmetric = false;
  }
  auto key = [](GEntity *e) { return std::make_pair(e->dim(), e->tag()); };
  std::map<std::pair<int, int>, std::vector<role>> assigned;
  std::vector<const sweep *> chosen;
  std::vector<std::vector<std::pair<GEntity *, role>>> chosenRoles;
  // pairs of sweeps whose numbers of layers must be the same
  using tieList = std::vector<std::pair<const sweep *, const sweep *>>;
  tieList ties;
  std::vector<bool> done(regs.size(), false);

  // the origin of the nodes of a curve with role x: a curve (copies), the
  // layers of a sweep (links), or unique (or a cycle of copies)
  enum originKind { CURVE, LAYERS, UNIQUE, CYCLE };
  struct origin {
    originKind kind = UNIQUE;
    int tag = 0;
    const sweep *sw = nullptr;
    GEntity *from = nullptr; // (the first point of a link)
  };
  using roleMap = std::map<std::pair<int, int>, std::vector<role>>;
  // (the roles of the sweep being tried, seen with those already assigned)
  const roleMap *mine = nullptr;
  auto rolesOf = [&](GEntity *e) {
    std::vector<const role *> r;
    const roleMap *maps[2] = {&assigned, mine};
    for(auto m : maps) {
      if(!m) continue;
      auto it = m->find(key(e));
      if(it != m->end())
        for(auto &x : it->second)
          if(x.mode != KEPT) r.push_back(&x);
    }
    return r;
  };
  std::function<origin(const role &, int)> originOf = [&](const role &x,
                                                          int depth) {
    origin o;
    if(depth > 1000) {
      o.kind = CYCLE;
      return o;
    }
    if(x.mode == COPIED_ENTITY && x.chain.empty() && x.source->dim() == 1) {
      auto r = rolesOf(x.source);
      if(r.empty()) {
        o.kind = CURVE;
        o.tag = x.source->tag();
        return o;
      }
      return originOf(*r[0], depth + 1);
    }
    if(x.mode == EXTRUDED_ENTITY && x.source->dim() == 0 && x.simple) {
      o.kind = LAYERS;
      o.sw = x.sw;
      o.from = x.source;
    }
    return o;
  };
  // whether two roles of an entity give it the same mesh (with the layers of
  // sweeps to tie)
  auto sameOrigin = [&](const origin &a, const origin &b, tieList &t) {
    if(a.kind == CURVE && b.kind == CURVE) return a.tag == b.tag;
    if(a.kind == LAYERS && b.kind == LAYERS) {
      if(a.from != b.from && !symmetric) return false;
      if(a.sw != b.sw) t.push_back({a.sw, b.sw});
      return true;
    }
    return false;
  };
  auto compatible = [&](GEntity *e, const role &x, const role &y, tieList &t) {
    // (an entity kept by a sweep closing a cycle keeps its mesh)
    if(x.mode == KEPT) return false;
    if(y.mode == KEPT) return true;
    if(x == y) return true;
    if(e->dim() == 1) return sameOrigin(originOf(x, 0), originOf(y, 0), t);
    if(e->dim() != 2 || !recombine || !symmetric) return false;
    auto has = [](const role &r, GEntity *c) {
      return std::find(r.sides.begin(), r.sides.end(), c) != r.sides.end();
    };
    if(x.mode == EXTRUDED_ENTITY && y.mode == EXTRUDED_ENTITY)
      return x.simple && y.simple && has(x, y.source) && has(y, x.source);
    const role &lat = (x.mode == EXTRUDED_ENTITY) ? x : y;
    const role &cop = (x.mode == EXTRUDED_ENTITY) ? y : x;
    if(lat.mode != EXTRUDED_ENTITY || cop.mode != COPIED_ENTITY || !lat.simple)
      return false;
    for(auto r : rolesOf(cop.source))
      if(r->mode == EXTRUDED_ENTITY && r->simple) return true;
    return false;
  };

  auto choose = [&](int firstVolume, int firstSweep) {
    assigned.clear();
    chosen.clear();
    chosenRoles.clear();
    ties.clear();
    done.assign(regs.size(), false);
    std::map<GFace *, GFace *, GEntityPtrLessThan> copiedFrom;
    while(true) {
      int best = -1;
      std::tuple<bool, int, int, int, double> bestKey;
      const sweep *bestSweep = nullptr;
      tieList bestTies;
      std::vector<std::pair<GEntity *, role>> bestRoles;
      bool bestClosing = false;
      for(std::size_t i = 0; i < regs.size(); i++) {
        if(done[i]) continue;
        if(firstVolume >= 0 && chosen.empty() && (int)i != firstVolume)
          continue;
        struct option {
          const sweep *sw;
          int shared;
          tieList ties;
          std::vector<std::pair<GEntity *, role>> roles;
          bool closing;
        };
        std::vector<option> okSweeps;
        for(std::size_t c = 0; c < cand[i].size(); c++) {
          const sweep &sw = cand[i][c];
          if(firstVolume >= 0 && chosen.empty() && (int)c != firstSweep)
            continue;
          std::vector<std::pair<GEntity *, role>> r;
          roles(sw, r);
          // a sweep whose source is a copy of its target, through other
          // sweeps (e.g. the last piece of a ring), closes a cycle of copies:
          // its target and the curves of the target are not copied but kept
          // as they are, if the copies of the curves go back to them
          bool closing = false;
          for(GFace *f = sw.source; f;) {
            auto c = copiedFrom.find(f);
            f = (c == copiedFrom.end()) ? nullptr : c->second;
            if(f == sw.target) closing = true;
          }
          std::vector<std::pair<GEntity *, role>> kept;
          if(closing) {
            auto te = asSet(sw.target->edges());
            for(auto &e : r)
              if(e.second.mode == COPIED_ENTITY &&
                 (e.first == sw.target ||
                  (e.first->dim() == 1 &&
                   te.count(static_cast<GEdge *>(e.first))))) {
                kept.push_back(e);
                e.second.mode = KEPT;
              }
          }
          std::map<std::pair<int, int>, std::vector<role>> m;
          for(auto &e : r) m[key(e.first)].push_back(e.second);
          mine = &m;
          bool ok = true;
          int shared = 0;
          tieList t;
          for(auto &e : kept) {
            if(e.first->dim() != 1) continue;
            auto d = rolesOf(e.first);
            origin o;
            if(d.empty()) {
              o.kind = CURVE;
              o.tag = e.first->tag();
            }
            else
              o = originOf(*d[0], 0);
            if(!sameOrigin(originOf(e.second, 0), o, t)) ok = false;
          }
          for(auto &e : r) {
            // (no cycle of copies)
            if(e.second.mode == COPIED_ENTITY && e.first->dim() == 1 &&
               originOf(e.second, 0).kind == CYCLE)
              ok = false;
            auto it = assigned.find(key(e.first));
            if(it == assigned.end()) {
              if(hasExtrusion(e.first)) ok = false;
              continue;
            }
            for(auto &x : it->second)
              if(!compatible(e.first, x, e.second, t)) ok = false;
            shared++;
          }
          // (the source can be meshed by another sweep)
          if(assigned.count(key(sw.source))) shared++;
          mine = nullptr;
          if(ok) okSweeps.push_back({&sw, shared, t, r, closing});
        }
        int left = okSweeps.size();
        for(auto &o : okSweeps) {
          const sweep &sw = *o.sw;
          auto key = std::make_tuple(sw.wedge, -o.shared, left,
                                     (int)sw.stations.size(), sw.linkLength);
          if(!bestSweep || key < bestKey) {
            best = i;
            bestKey = key;
            bestSweep = &sw;
            bestTies = o.ties;
            bestRoles = o.roles;
            bestClosing = o.closing;
          }
        }
      }
      if(!bestSweep) break;
      done[best] = true;
      for(auto &e : bestRoles) assigned[key(e.first)].push_back(e.second);
      if(!bestClosing) copiedFrom[bestSweep->target] = bestSweep->source;
      chosen.push_back(bestSweep);
      chosenRoles.push_back(bestRoles);
      ties.insert(ties.end(), bestTies.begin(), bestTies.end());
    }
  };
  choose(-1, -1);
  // (no other try if all the volumes that can be swept are)
  std::size_t total = 0, sweepable = 0;
  for(auto &c : cand) {
    total += c.size();
    if(!c.empty()) sweepable++;
  }
  int bestVolume = -1, bestSweep = -1;
  std::size_t bestCount = chosen.size();
  if(total <= 200 && bestCount < sweepable) {
    for(std::size_t i = 0; i < regs.size(); i++)
      for(std::size_t c = 0; c < cand[i].size(); c++) {
        if(bestCount == sweepable) break;
        choose(i, c);
        if(chosen.size() > bestCount) {
          bestCount = chosen.size();
          bestVolume = i;
          bestSweep = c;
        }
      }
    choose(bestVolume, bestSweep);
  }
  for(std::size_t i = 0; i < regs.size(); i++) {
    if(done[i] || cand[i].empty()) continue;
    Msg::Info("Volume %d not swept: its sweeps conflict with those of its "
              "neighbours",
              regs[i]->tag());
    for(auto &sw : cand[i]) {
      std::vector<std::pair<GEntity *, role>> r;
      roles(sw, r);
      std::map<std::pair<int, int>, std::vector<role>> m;
      for(auto &e : r) m[key(e.first)].push_back(e.second);
      mine = &m;
      for(auto &e : r) {
        auto it = assigned.find(key(e.first));
        if(it == assigned.end()) continue;
        tieList t;
        for(auto &x : it->second)
          if(!compatible(e.first, x, e.second, t)) {
            auto name = [](const role &r) {
              std::string n = (r.mode == EXTRUDED_ENTITY) ? "extruded" :
                              (r.mode == COPIED_ENTITY)   ? "copied" :
                                                            "kept";
              return n + " from (" + std::to_string(r.source->dim()) + ", " +
                     std::to_string(r.source->tag()) + ") over [" +
                     std::to_string(r.a) + ", " + std::to_string(r.b) +
                     "] in volume " + std::to_string(r.sw->region->tag());
            };
            Msg::Debug(" - from surface %d to %d: entity (%d, %d) %s, but %s",
                       sw.source->tag(), sw.target->tag(), e.first->dim(),
                       e.first->tag(), name(e.second).c_str(), name(x).c_str());
            break;
          }
      }
      mine = nullptr;
    }
  }
  if(chosen.empty()) {
    Msg::Info("No volume can be meshed by extrusion");
    return {};
  }

  // the number of elements: given, or from the sizes along the links,
  // the same for the sweeps sharing links or tied
  std::map<const sweep *, int> index;
  for(std::size_t i = 0; i < chosen.size(); i++) index[chosen[i]] = i;
  std::vector<int> group(chosen.size());
  for(std::size_t i = 0; i < chosen.size(); i++) group[i] = i;
  std::function<int(int)> find = [&](int i) {
    return group[i] == i ? i : group[i] = find(group[i]);
  };
  std::map<GEdge *, int, GEntityPtrLessThan> linkOwner;
  for(std::size_t i = 0; i < chosen.size(); i++)
    for(auto &l : chosen[i]->links)
      for(auto c : l.second.c.curves) {
        auto it = linkOwner.find(c);
        if(it == linkOwner.end())
          linkOwner[c] = i;
        else
          group[find(i)] = find(it->second);
      }
  for(auto &t : ties) group[find(index[t.first])] = find(index[t.second]);
  std::map<int, int> groupLayers;
  if(numElements.empty()) {
    for(std::size_t i = 0; i < chosen.size(); i++) {
      int &n = groupLayers[find(i)];
      n = std::max(n, numLayers(*chosen[i], size));
    }
    // (the links can bound surfaces meshed with quadrangles only)
    int algo = CTX::instance()->mesh.algoRecombine;
    if(recombine && (algo == 2 || algo == 3))
      for(auto &g : groupLayers) g.second += g.second % 2;
  }

  // the role of each entity in the mesh: its first one, but a lateral face
  // rather than the target of a sweep (whose law then puts the nodes of the
  // copy on its nodes)
  std::vector<std::pair<GEntity *, role>> final;
  std::map<std::pair<int, int>, std::size_t> where;
  for(auto &r : chosenRoles) {
    for(auto &e : r) {
      if(e.second.mode == KEPT) continue;
      auto it = where.find(key(e.first));
      if(it == where.end()) {
        where[key(e.first)] = final.size();
        final.push_back(e);
      }
      else if(final[it->second].second.mode == COPIED_ENTITY &&
              e.second.mode == EXTRUDED_ENTITY)
        final[it->second].second = e.second;
    }
  }

  std::vector<std::shared_ptr<sweepLaw>> laws(chosen.size());
  std::vector<std::vector<int>> nes(chosen.size());
  std::vector<std::vector<double>> hs(chosen.size());
  std::vector<int> tags;
  for(std::size_t i = 0; i < chosen.size(); i++) {
    const sweep &sw = *chosen[i];
    laws[i] = std::make_shared<sweepLaw>(sw);
    auto it = where.find(key(sw.target));
    if(it == where.end() || final[it->second].second.sw != &sw)
      laws[i]->snapToTarget();
    std::vector<int> &ne = nes[i];
    std::vector<double> &h = hs[i];
    ne = numElements;
    h = heights;
    if(ne.empty()) ne.push_back(groupLayers[find(i)]);
    if(h.empty()) {
      for(std::size_t k = 0; k < ne.size(); k++)
        h.push_back((k + 1.) / ne.size());
    }
    int n = std::accumulate(ne.begin(), ne.end(), 0);
    Msg::Info("Volume %d will be meshed by extrusion from surface %d to "
              "surface %d (%d element%s%s)",
              sw.region->tag(), sw.source->tag(), sw.target->tag(), n,
              n > 1 ? "s" : "",
              sw.stations.empty() ? "" : ", through intermediate sections");
    tags.push_back(sw.region->tag());
  }
  for(auto &e : final) {
    if(hasExtrusion(e.first)) continue;
    std::size_t i = index[e.second.sw];
    ExtrudeParams *ep = new ExtrudeParams(e.second.mode);
    ep->fillSweep(laws[i], e.second.a, e.second.b);
    ep->geo.Source = e.second.source->tag();
    ep->geo.chain = e.second.chain;
    ep->mesh.ExtrudeMesh = true;
    restrictLayers(nes[i], hs[i], chosen[i]->stations,
                   e.second.mode == COPIED_ENTITY ? 0. : e.second.a, e.second.b,
                   ep->mesh.NbElmLayer, ep->mesh.hLayer);
    ep->mesh.NbLayer = ep->mesh.hLayer.size();
    ep->mesh.Recombine = recombine;
    if(e.first->dim() == 1)
      static_cast<GEdge *>(e.first)->meshAttributes.extrude = ep;
    else if(e.first->dim() == 2)
      static_cast<GFace *>(e.first)->meshAttributes.extrude = ep;
    else
      static_cast<GRegion *>(e.first)->meshAttributes.extrude = ep;
  }
  Msg::Info("Done setting automatic extrusion constraints");

  return tags;
}
