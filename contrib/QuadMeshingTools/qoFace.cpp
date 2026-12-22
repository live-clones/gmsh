// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.

#include "qoFace.h"
#include "GModel.h"
#include "GFace.h"
#include "GEdge.h"
#include "GPoint.h"
#include "GmshMessage.h"
#include "MLine.h"
#include "MQuadrangle.h"
#include "MTriangle.h"
#include "MVertex.h"
#include "SPoint2.h"
#include "SPoint3.h"
#include "boundaryLayersData.h"
#include "meshGFace.h"
#include "rtree.h"
#include <algorithm>
#include <functional>
#include <limits>
#include <map>
#include <unordered_map>

namespace QuadOpt {

  bool FaceMesh::skip(const char *why) const
  {
    Msg::Warning("QuadOpt: face %d left unchanged: %s", _gf->tag(), why);
    return false;
  }

  // The triangulation of a discrete surface, its normals and a box tree.
  struct FaceMesh::Triangulation {
    std::vector<SVector3> x, normal;
    std::vector<int> t;
    RTree<int, double, 3> tree;
    // the closest point of triangle k to p, and its squared distance
    double closest(int k, const SVector3 &p, SVector3 &q) const
    {
      const SVector3 &a = x[t[3 * k]], &b = x[t[3 * k + 1]], &c = x[t[3 * k + 2]];
      // (Ericson, Real-Time Collision Detection, 5.1.5)
      const SVector3 ab = b - a, ac = c - a, ap = p - a;
      const double d1 = dot(ab, ap), d2 = dot(ac, ap);
      if(d1 <= 0. && d2 <= 0.) q = a;
      else {
        const SVector3 bp = p - b;
        const double d3 = dot(ab, bp), d4 = dot(ac, bp);
        const SVector3 cp = p - c;
        const double d5 = dot(ab, cp), d6 = dot(ac, cp);
        const double vc = d1 * d4 - d3 * d2, vb = d5 * d2 - d1 * d6,
                     va = d3 * d6 - d5 * d4;
        if(d3 >= 0. && d4 <= d3) q = b;
        else if(d6 >= 0. && d5 <= d6) q = c;
        else if(vc <= 0. && d1 >= 0. && d3 <= 0. && d1 - d3 > 0.)
          q = a + ab * (d1 / (d1 - d3));
        else if(vb <= 0. && d2 >= 0. && d6 <= 0. && d2 - d6 > 0.)
          q = a + ac * (d2 / (d2 - d6));
        else if(va <= 0. && d4 - d3 >= 0. && d5 - d6 >= 0. &&
                d4 - d3 + d5 - d6 > 0.)
          q = b + (c - b) * ((d4 - d3) / (d4 - d3 + d5 - d6));
        else if(va + vb + vc > 0.) {
          const double den = va + vb + vc;
          q = a + ab * (vb / den) + ac * (vc / den);
        }
        else { // (a flat triangle: the closest of its corners)
          q = a;
          if((p - b).normSq() < (p - q).normSq()) q = b;
          if((p - c).normSq() < (p - q).normSq()) q = c;
        }
      }
      return (p - q).normSq();
    }
  };

  namespace {
    struct NearestSearch {
      const FaceMesh::Triangulation *surface;
      SVector3 p, q;
      double d2 = std::numeric_limits<double>::max();
      int best = -1;
    };
    void nearestCallback(int k, void *context)
    {
      NearestSearch *s = static_cast<NearestSearch *>(context);
      SVector3 q;
      const double d2 = s->surface->closest(k, s->p, q);
      if(d2 < s->d2 || (d2 == s->d2 && k < s->best)) {
        s->d2 = d2;
        s->best = k;
        s->q = q;
      }
    }
  } // namespace

  // the triangulation of a discrete surface without parametrization
  bool FaceMesh::useTriangulation()
  {
    if(_gf->geomType() != GEntity::DiscreteSurface || _gf->stl_triangles.empty() ||
       _gf->stl_vertices_xyz.empty())
      return false;
    auto s = std::make_shared<Triangulation>();
    for(const SPoint3 &p : _gf->stl_vertices_xyz) s->x.push_back(SVector3(p.x(), p.y(), p.z()));
    s->t = _gf->stl_triangles;
    const int n = int(s->t.size() / 3);
    for(int k = 0; k < n; ++k) {
      const SVector3 &a = s->x[s->t[3 * k]], &b = s->x[s->t[3 * k + 1]], &c = s->x[s->t[3 * k + 2]];
      SVector3 normal = crossprod(b - a, c - a);
      if(normal.norm() > 0.) normal.normalize();
      s->normal.push_back(normal);
      double lo[3], hi[3];
      for(int i = 0; i < 3; ++i) {
        lo[i] = std::min(a[i], std::min(b[i], c[i]));
        hi[i] = std::max(a[i], std::max(b[i], c[i]));
      }
      s->tree.Insert(lo, hi, k);
    }
    _surface = s;
    return true;
  }

  SVector3 FaceMesh::surfaceNormal(const double uv[2]) const
  {
    if(_surface) {
      const int k = int(uv[0]);
      return k >= 0 && k < int(_surface->normal.size()) ? _surface->normal[k] : SVector3();
    }
    return _gf->normal(SPoint2(uv[0], uv[1]));
  }

  bool FaceMesh::build()
  {
    // the moves, the normals and the deviation from the CAD need it (or the
    // triangulation of a discrete surface)
    if(!_gf->haveParametrization() && !useTriangulation())
      return skip("no parametrization");
    std::vector<MElement *> elements(_gf->triangles.begin(),
                                     _gf->triangles.end());
    elements.insert(elements.end(), _gf->quadrangles.begin(),
                    _gf->quadrangles.end());
    std::unordered_map<MVertex *, int> id;
    std::vector<Cell> cells;
    for(MElement *e : elements) {
      if(e->getPolynomialOrder() != 1) return skip("high-order elements");
      Cell cell;
      cell.n = e->getNumVertices();
      for(int i = 0; i < cell.n; ++i) {
        MVertex *mv = e->getVertex(i);
        auto it = id.find(mv);
        if(it == id.end()) {
          it = id.emplace(mv, _he.addVertex()).first;
          Vert vert;
          vert.mv = mv;
          vert.p = SVector3(mv->x(), mv->y(), mv->z());
          vert.fixed = mv->onWhat() != _gf;
          // (on a triangulation the parameters of the mesh are not those of
          // the optimizer: found again)
          vert.hasUV = !_surface && !vert.fixed && mv->getParameter(0, vert.uv[0]) &&
                       mv->getParameter(1, vert.uv[1]);
          _v.push_back(vert);
        }
        cell.v[i] = it->second;
      }
      cells.push_back(cell);
    }
    cutOpen(cells);
    if(!orient(cells)) return skip("not orientable or non-manifold");
    for(const Cell &c : cells)
      if(_he.add(c) < 0) return skip("overlapping cells");
    // Every curve of the face is kept, also a seam with a triangle on each side.
    std::set<GEdge *> curves(_gf->edges().begin(), _gf->edges().end());
    curves.insert(_gf->embeddedEdges().begin(), _gf->embeddedEdges().end());
    for(GEdge *ge : curves)
      for(MLine *l : ge->lines) {
        auto a = id.find(l->getVertex(0)), b = id.find(l->getVertex(1));
        if(a != id.end() && b != id.end())
          _protected.insert(edgeKey(a->second, b->second));
      }
    return true;
  }

  // A mesh with edges of more than two cells (sheets of a mid-surface meeting
  // along a curve embedded in their face, knots of its triangulation) cut open
  // along them: each of their vertices copied once for each fan of its cells
  // (those connected around it across edges of two cells), the copies the same
  // node, fixed, the edges between them protected; the rest of the face
  // optimized. (The main surface of the mid-surface of an industrial part was
  // left as it was for six such edges in the knots of its junctions, 15
  // December 2026.)
  void FaceMesh::cutOpen(std::vector<Cell> &cells)
  {
    const int count = int(cells.size());
    std::unordered_map<std::uint64_t, std::vector<int> > byEdge;
    for(int k = 0; k < count; ++k)
      for(int i = 0; i < cells[k].n; ++i)
        byEdge[edgeKey(cells[k].v[i], cells[k].v[(i + 1) % cells[k].n])].push_back(k);
    // the cells at each vertex of such an edge
    std::map<int, std::vector<int> > at;
    for(const auto &e : byEdge)
      if(e.second.size() > 2) {
        at[int(e.first >> 32)];
        at[int(e.first & 0xffffffffu)];
      }
    if(at.empty()) return;
    for(int k = 0; k < count; ++k)
      for(int i = 0; i < cells[k].n; ++i) {
        auto it = at.find(cells[k].v[i]);
        if(it != at.end()) it->second.push_back(k);
      }
    std::map<int, int> original; // copy -> vertex copied
    for(auto &entry : at) {
      const int v = entry.first;
      const std::vector<int> &ks = entry.second;
      // the fans: the cells joined across their edges at v of two cells
      std::map<int, int> up;
      for(int k : ks) up[k] = k;
      std::function<int(int)> root = [&](int k) {
        while(up[k] != k) k = up[k] = up[up[k]];
        return k;
      };
      for(int k : ks) {
        const Cell &c = cells[k];
        for(int i = 0; i < c.n; ++i) {
          const int a = c.v[i], b = c.v[(i + 1) % c.n];
          if(a != v && b != v) continue;
          const std::vector<int> &two = byEdge[edgeKey(a, b)];
          if(two.size() == 2) up[root(two[0])] = root(two[1]);
        }
      }
      std::map<int, int> copyOf; // fan -> its vertex
      for(int k : ks) {
        const int r = root(k);
        auto it = copyOf.find(r);
        if(it == copyOf.end()) {
          int w = v;
          if(!copyOf.empty()) {
            w = _he.addVertex();
            const Vert copy = _v[v];
            _v.push_back(copy);
            original[w] = v;
          }
          it = copyOf.emplace(r, w).first;
        }
        for(int i = 0; i < cells[k].n; ++i)
          if(cells[k].v[i] == v) cells[k].v[i] = it->second;
      }
      _v[v].fixed = true;
      _v[v].hasUV = false;
    }
    for(const auto &o : original) {
      _v[o.first].fixed = true;
      _v[o.first].hasUV = false;
    }
    // the edges of the cut, protected
    auto from = [&](int w) {
      auto it = original.find(w);
      return it == original.end() ? w : it->second;
    };
    for(const Cell &c : cells)
      for(int i = 0; i < c.n; ++i) {
        const int a = c.v[i], b = c.v[(i + 1) % c.n];
        auto e = byEdge.find(edgeKey(from(a), from(b)));
        if(e != byEdge.end() && e->second.size() > 2) _protected.insert(edgeKey(a, b));
      }
    Msg::Info("QuadOpt: face %d cut open along %d edges of more than two "
              "cells (%d vertices copied)",
              _gf->tag(), int(std::count_if(byEdge.begin(), byEdge.end(),
                                            [](const std::pair<const std::uint64_t, std::vector<int> > &e) {
                                              return e.second.size() > 2;
                                            })),
              int(original.size()));
  }

  // Orient every connected component coherently (neighbors traverse their
  // shared edge in opposite directions), then along the CAD normal. False if the
  // face is not orientable or has a non-manifold edge.
  bool FaceMesh::orient(std::vector<Cell> &cells)
  {
    const int count = int(cells.size());
    std::unordered_map<std::uint64_t, std::vector<int> > byEdge;
    for(int k = 0; k < count; ++k)
      for(int i = 0; i < cells[k].n; ++i)
        byEdge[edgeKey(cells[k].v[i], cells[k].v[(i + 1) % cells[k].n])]
          .push_back(k);
    for(const auto &entry : byEdge)
      if(entry.second.size() > 2) return false;
    auto traverses = [&](int k, int a, int b) { // input orientation: a -> b ?
      const Cell &c = cells[k];
      for(int i = 0; i < c.n; ++i)
        if(c.v[i] == a && c.v[(i + 1) % c.n] == b) return true;
      return false;
    };

    std::vector<char> flipped(count, 0), seen(count, 0);
    for(int root = 0; root < count; ++root) {
      if(seen[root]) continue;
      std::vector<int> component = {root};
      seen[root] = 1;
      for(std::size_t h = 0; h < component.size(); ++h) {
        const int k = component[h];
        for(int i = 0; i < cells[k].n; ++i) {
          const int a = cells[k].v[i], b = cells[k].v[(i + 1) % cells[k].n];
          for(int j : byEdge[edgeKey(a, b)]) {
            if(j == k) continue;
            const bool wanted = traverses(j, a, b) == !flipped[k];
            if(!seen[j]) {
              seen[j] = 1;
              flipped[j] = wanted;
              component.push_back(j);
            }
            else if(bool(flipped[j]) != wanted)
              return false; // not orientable
          }
        }
      }
      // Along the CAD normal, on a sample of the component.
      double vote = 0.; // each cell weighs by how sure it is
      const std::size_t stride = std::max<std::size_t>(1, component.size() / 200);
      for(std::size_t h = 0; h < component.size(); h += stride) {
        const Cell &c = cells[component[h]];
        if(!ensureUV(c.v[0])) continue;
        Corners p = pointsOf(c);
        // The CAD normal at the middle of the cell: at a vertex it can be the one
        // of another side of a fold or of a seam.
        SVector3 centroid(0., 0., 0.), projected;
        for(int i = 0; i < c.n; ++i) centroid += p[i] * (1. / c.n);
        double uv[2];
        if(!project(centroid, _v[c.v[0]].uv, projected, uv)) continue;
        if(flipped[component[h]]) std::reverse(p.begin(), p.end());
        const double d = dot(meanNormal(p.data(), c.n), surfaceNormal(uv));
        vote += d;
      }
      if(vote < 0)
        for(int k : component) flipped[k] = !flipped[k];
    }
    for(int k = 0; k < count; ++k)
      if(flipped[k])
        std::reverse(cells[k].v.begin(), cells[k].v.begin() + cells[k].n);
    return true;
  }

  // Write the complex back to the face.
  void FaceMesh::sync()
  {
    for(Vert &v : _v) {
      if(v.fixed) continue;
      if(!v.mv) {
        v.mv = new MFaceVertex(v.p.x(), v.p.y(), v.p.z(), _gf, v.uv[0], v.uv[1]);
        _gf->mesh_vertices.push_back(v.mv);
      }
      else {
        v.mv->setXYZ(v.p.x(), v.p.y(), v.p.z());
        if(!_surface) {
          v.mv->setParameter(0, v.uv[0]);
          v.mv->setParameter(1, v.uv[1]);
        }
      }
    }
    for(MTriangle *t : _gf->triangles) delete t;
    for(MQuadrangle *q : _gf->quadrangles) delete q;
    _gf->triangles.clear();
    _gf->quadrangles.clear();
    // Gmsh orients a face from its first element only (orientMeshGFace): list
    // the best-shaped triangle and quad first, so that a nearly flat first
    // element cannot reverse the whole face.
    // Gmsh compares that element with the CAD normals at its vertices: take one
    // that follows them, so that it keeps the orientation chosen here.
    int best[5] = {-1, -1, -1, -1, -1};
    double bestQuality[5] = {-9., -9., -9., -9., -9.};
    for(int c = 0; c < int(_he.cells.size()); ++c)
      if(_he.cells[c].alive) {
        const int n = _he.cells[c].n;
        const double a = align(_he.cells[c]);
        const double q = a > 0.7 ? selfQuality(_he.cells[c]) : -2. + a;
        if(q > bestQuality[n]) bestQuality[n] = q, best[n] = c;
      }
    auto emit = [&](int c) {
      const Cell &cell = _he.cells[c];
      MVertex *w[4];
      for(int i = 0; i < cell.n; ++i) w[i] = _v[cell.v[i]].mv;
      if(cell.n == 3)
        _gf->triangles.push_back(new MTriangle(w[0], w[1], w[2]));
      else
        _gf->quadrangles.push_back(new MQuadrangle(w[0], w[1], w[2], w[3]));
    };
    for(int n : {3, 4})
      if(best[n] >= 0) emit(best[n]);
    for(int c = 0; c < int(_he.cells.size()); ++c)
      if(_he.cells[c].alive && c != best[3] && c != best[4]) emit(c);

    std::set<MVertex *> removed; // movable vertices no cell uses anymore
    for(std::size_t w = 0; w < _v.size(); ++w)
      if(!_v[w].fixed && _he.star[w].empty()) removed.insert(_v[w].mv);
    auto &owned = _gf->mesh_vertices;
    owned.erase(std::remove_if(owned.begin(), owned.end(),
                               [&](MVertex *v) { return removed.count(v); }),
                owned.end());
    for(MVertex *v : removed) delete v;
    // (nothing model-wide here: faces are optimized in parallel)
    orientMeshGFace()(_gf);
    _gf->deleteVertexArrays();
  }

  int FaceMesh::addVertex(const SVector3 &p, const double *uv)
  {
    Vert vert;
    vert.p = p;
    vert.uv[0] = uv[0], vert.uv[1] = uv[1];
    vert.hasUV = true;
    vert.fixed = false;
    _v.push_back(vert);
    return _he.addVertex();
  }

  bool FaceMesh::ensureUV(int id)
  {
    Vert &v = _v[id];
    if(v.hasUV) return true;
    if(_surface) {
      SVector3 on;
      if(!project(v.p, nullptr, on, v.uv)) return false;
      v.hasUV = true;
      return true;
    }
    SPoint2 uv;
    if(_gf->geomType() == GEntity::DiscreteSurface)
      uv = _gf->parFromPoint(SPoint3(v.p.x(), v.p.y(), v.p.z()), true, true);
    else if(!v.mv || !reparamMeshVertexOnFace(v.mv, _gf, uv, true, false))
      return false;
    if(!std::isfinite(uv.x()) || !std::isfinite(uv.y())) return false;
    v.uv[0] = uv.x();
    v.uv[1] = uv.y();
    v.hasUV = true;
    return true;
  }

  // Closest point on the CAD surface and its parameters.
  bool FaceMesh::project(const SVector3 &x, const double *guess, SVector3 &out,
                         double *uv) const
  {
    if(_surface) {
      NearestSearch s;
      s.surface = _surface.get();
      s.p = x;
      // (the triangle of the guess bounds the search)
      if(guess && guess[0] >= 0. && guess[0] < double(_surface->normal.size()))
        nearestCallback(int(guess[0]), &s);
      const double point[3] = {x.x(), x.y(), x.z()};
      _surface->tree.SearchNearest(point, &s.d2, nearestCallback, &s);
      if(s.best < 0) return false;
      out = s.q;
      uv[0] = s.best;
      uv[1] = 0.;
      return std::isfinite(out.norm());
    }
    const GPoint gp = _gf->closestPoint(SPoint3(x.x(), x.y(), x.z()), guess);
    if(!gp.succeeded()) return false;
    out = SVector3(gp.x(), gp.y(), gp.z());
    uv[0] = gp.u();
    uv[1] = gp.v();
    return std::isfinite(out.norm());
  }

  // CAD normal at a vertex (cached); the fallback if it cannot be evaluated.
  SVector3 FaceMesh::normalOf(int w, const SVector3 &fallback)
  {
    Vert &v = _v[w];
    if(!v.hasN && ensureUV(w)) {
      v.n = surfaceNormal(v.uv);
      if(v.n.norm() > 0.) v.n.normalize(), v.hasN = true;
    }
    return v.hasN ? v.n : fallback;
  }

  double FaceMesh::align(const Cell &c)
  {
    const Corners p = pointsOf(c);
    const SVector3 fallback = meanNormal(p.data(), c.n);
    SVector3 nv[4];
    for(int i = 0; i < c.n; ++i) nv[i] = normalOf(c.v[i], fallback);
    return alignment(p.data(), nv, c.n);
  }

  double FaceMesh::fit(const Cell &c)
  {
    const Corners p = pointsOf(c);
    const SVector3 own = meanNormal(p.data(), c.n);
    SVector3 mean(0., 0., 0.);
    for(int i = 0; i < c.n; ++i) mean += normalOf(c.v[i], own);
    return quality(p.data(), c.n, mean);
  }

  double FaceMesh::selfQuality(const Cell &c) const
  {
    const Corners p = pointsOf(c);
    return quality(p.data(), c.n, meanNormal(p.data(), c.n));
  }

  // How far the cell cuts through the CAD: distance of its centroid to the
  // tangent plane at each of its vertices, relative to the mean edge length (the
  // sagitta to second order, with no projection on the CAD).
  double FaceMesh::deviation(const Cell &c)
  {
    const Corners p = pointsOf(c);
    const SVector3 own = meanNormal(p.data(), c.n);
    SVector3 centroid(0., 0., 0.);
    double h = 0.;
    for(int i = 0; i < c.n; ++i) {
      centroid += p[i] * (1. / c.n);
      h += (p[(i + 1) % c.n] - p[i]).norm() / c.n;
    }
    if(!(h > 0.)) return 1.e9;
    double worst = 0.;
    for(int i = 0; i < c.n; ++i)
      worst = std::max(
        worst, std::abs(dot(centroid - p[i], normalOf(c.v[i], own))));
    return worst / h;
  }

  double FaceMesh::maxDeviation(const std::vector<Cell> &cells)
  {
    double result = 0.;
    for(const Cell &c : cells) result = std::max(result, deviation(c));
    return result;
  }

} // namespace QuadOpt
