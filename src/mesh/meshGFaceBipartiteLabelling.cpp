// Gmsh - Copyright (C) 1997-2027 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.
//
// Original idea of Christos Georgiadis -- 2021
//
// Recombination of a triangulation into quadrangles only, by giving each node
// one of two labels. If no triangle has 3 times the same label, each one has
// exactly one edge between nodes with the same label: removing these edges
// pairs all the triangles into quadrangles.
//
// 1) the edges that must stay (on the curves of the surface, and of the
//    quadrangles already there) get alternating labels, which is possible when
//    they form loops with an even number of edges
// 2) the labels are propagated inside, alternating along the edges closest to
//    the directions of the boundary
// 3) labels are flipped and edges swapped as long as this improves the
//    quadrangles to come
// 4) the remaining triangles with 3 times the same label are split

#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <queue>
#include <set>
#include <unordered_map>
#include <vector>
#include "GmshMessage.h"
#include "GFace.h"
#include "GEdge.h"
#include "MEdge.h"
#include "MLine.h"
#include "MTriangle.h"
#include "MQuadrangle.h"
#include "Numeric.h"
#include "SVector3.h"
#include "meshGFaceBipartiteLabelling.h"

namespace {
  // The mesh edges on the curves of a surface: its boundary, its seams and the
  // curves embedded in it
  std::set<MEdge, MEdgeLessThan> curveEdges(GFace *gf)
  {
    std::set<MEdge, MEdgeLessThan> edges;
    std::vector<GEdge *> curves = gf->edges(), emb = gf->getEmbeddedEdges();
    curves.insert(curves.end(), emb.begin(), emb.end());
    for(GEdge *ge : curves)
      for(MLine *l : ge->lines) edges.insert(l->getEdge(0));
    return edges;
  }

  // The angle at p between the directions of a and b
  double angleAt(const SPoint3 &p, const SPoint3 &a, const SPoint3 &b)
  {
    SVector3 t1(p, a), t2(p, b);
    return std::atan2(crossprod(t1, t2).norm(), dot(t1, t2));
  }

  // A new node on the surface near point p, close to the edge (v0, v1)
  MVertex *newNode(GFace *gf, const SPoint3 &p, MVertex *v0, MVertex *v1)
  {
    SPoint2 p0, p1;
    reparamMeshEdgeOnFace(v0, v1, gf, p0, p1);
    double uv[2] = {0.5 * (p0.x() + p1.x()), 0.5 * (p0.y() + p1.y())};
    GPoint gp = gf->closestPoint(p, uv);
    MVertex *v = gp.succeeded() ?
      new MFaceVertex(gp.x(), gp.y(), gp.z(), gf, gp.u(), gp.v()) :
      new MFaceVertex(p.x(), p.y(), p.z(), gf, uv[0], uv[1]);
    gf->mesh_vertices.push_back(v);
    return v;
  }

  class bipartiteLabelling {
  private:
    typedef std::pair<int, int> edge;
    // the (at most two) triangles of an edge, and whether it must stay
    struct edgeData {
      int t[2] = {-1, -1};
      bool fixed = false;
    };
    GFace *_gf;
    std::vector<MVertex *> _nodes;
    std::vector<std::array<int, 3>> _triangles;
    std::map<edge, edgeData> _edges;
    // for each node: its label (0, 1, or -1 if not set yet), its neighbours,
    // its triangles, the number of edges to nodes with the other label needed
    // for well-shaped quadrangles, and whether its label must not change
    std::vector<int> _label;
    std::vector<std::vector<int>> _neighbours, _star;
    std::vector<int> _needed;
    std::vector<bool> _fixed;
    // whether a node is on the boundary of the triangles
    std::vector<bool> _open;

    static edge _key(int a, int b)
    {
      return std::make_pair(std::min(a, b), std::max(a, b));
    }
    SVector3 _vector(int a, int b) const
    {
      return SVector3(_nodes[a]->point(), _nodes[b]->point());
    }
    // whether the 3 nodes of a triangle have the same label
    bool _uniform(int t) const
    {
      const std::array<int, 3> &n = _triangles[t];
      return _label[n[0]] == _label[n[1]] && _label[n[0]] == _label[n[2]];
    }

    void _addTriangle(int t)
    {
      for(int j = 0; j < 3; j++) {
        edgeData &e =
          _edges[_key(_triangles[t][j], _triangles[t][(j + 1) % 3])];
        e.t[e.t[0] < 0 ? 0 : 1] = t;
      }
    }

    void _removeTriangle(int t)
    {
      for(int j = 0; j < 3; j++) {
        edgeData &e =
          _edges[_key(_triangles[t][j], _triangles[t][(j + 1) % 3])];
        if(e.t[0] == t) e.t[0] = e.t[1];
        e.t[1] = -1;
      }
    }

    // The labels of the edges that must stay; returns the number of edges
    // whose nodes could not get different labels
    int _labelFixedEdges()
    {
      std::vector<std::vector<int>> next(_nodes.size());
      for(auto &e : _edges) {
        if(!e.second.fixed) continue;
        next[e.first.first].push_back(e.first.second);
        next[e.first.second].push_back(e.first.first);
      }
      for(std::size_t i = 0; i < _nodes.size(); i++) {
        if(next[i].empty() || _label[i] >= 0) continue;
        _label[i] = 1;
        std::vector<int> todo(1, i);
        while(!todo.empty()) {
          int v = todo.back();
          todo.pop_back();
          _fixed[v] = true;
          for(int w : next[v]) {
            if(_label[w] >= 0) continue;
            _label[w] = 1 - _label[v];
            todo.push_back(w);
          }
        }
      }
      int numBad = 0;
      for(auto &e : _edges)
        if(e.second.fixed && _label[e.first.first] == _label[e.first.second])
          numBad++;
      return numBad;
    }

    // One of the directions of the quadrangles at a node with fixed edges: the
    // one of the fixed edges, or their bisector if they are aligned
    SVector3 _fixedDirection(int v) const
    {
      std::vector<SVector3> t;
      for(int w : _neighbours[v]) {
        if(!_edges.at(_key(v, w)).fixed) continue;
        t.push_back(_vector(v, w));
        t.back().normalize();
      }
      if(t.empty()) return SVector3(1., 0., 0.);
      if(t.size() == 2) {
        double c = dot(t[0], t[1]);
        if(std::abs(c) > 0.5) {
          SVector3 d = (c < 0) ? t[0] - t[1] : t[0] + t[1];
          d.normalize();
          return d;
        }
      }
      return t[0];
    }

    void _propagateLabels()
    {
      std::vector<SVector3> direction(_nodes.size());
      std::queue<int> todo;
      for(std::size_t i = 0; i < _nodes.size(); i++) {
        if(!_fixed[i]) continue;
        direction[i] = _fixedDirection(i);
        todo.push(i);
      }
      // (the loop is there for the parts not reached, e.g. if there is no
      // boundary)
      for(std::size_t i = 0; i < _nodes.size(); i++) {
        if(todo.empty() && _label[i] < 0) {
          _label[i] = 1;
          direction[i] = _vector(i, _neighbours[i][0]);
          direction[i].normalize();
          todo.push(i);
        }
        while(!todo.empty()) {
          int v = todo.front();
          todo.pop();
          SVector3 n(0., 0., 0.);
          for(int t : _star[v])
            n += crossprod(_vector(_triangles[t][0], _triangles[t][1]),
                           _vector(_triangles[t][0], _triangles[t][2]));
          n.normalize();
          SVector3 t1 = direction[v], t2 = crossprod(n, t1);
          std::vector<std::pair<double, int>> best;
          for(int w : _neighbours[v]) {
            SVector3 d = _vector(v, w);
            d.normalize();
            best.push_back(std::make_pair(
              -std::max(std::abs(dot(t1, d)), std::abs(dot(t2, d))), w));
          }
          std::sort(best.begin(), best.end());
          for(std::size_t j = 0; j < std::min(best.size(), (size_t)4); j++) {
            int w = best[j].second;
            if(_label[w] >= 0 || (_fixed[v] && best[j].first > -0.9)) continue;
            _label[w] = 1 - _label[v];
            direction[w] = _vector(v, w);
            direction[w].normalize();
            todo.push(w);
          }
        }
      }
      for(auto &l : _label)
        if(l < 0) l = 1;
    }

    // How many edges are missing at a node (an edge stays if its nodes have
    // different labels, or if it is fixed)
    int _missing(int v) const
    {
      int n = 0;
      for(int w : _neighbours[v])
        if(_label[w] != _label[v] || (_fixed[v] && _fixed[w] &&
                                      _edges.at(_key(v, w)).fixed))
          n++;
      return std::max(0, _needed[v] - n);
    }

    int _cost(int v) const
    {
      int numUniform = 0, numMissing = _missing(v);
      for(int t : _star[v])
        if(_uniform(t)) numUniform++;
      for(int w : _neighbours[v]) numMissing += _missing(w);
      // a triangle can be split, a node without enough edges is worse
      return numUniform + 3 * numMissing;
    }

    // Replace the edge (a, b) shared by the triangles t and u, whose other
    // nodes are c and d, by the edge (c, d)
    void _swapEdge(int a, int b, int c, int d, int t, int u)
    {
      auto remove = [](std::vector<int> &v, int i) {
        v.erase(std::find(v.begin(), v.end(), i));
      };
      _removeTriangle(t);
      _removeTriangle(u);
      std::replace(_triangles[t].begin(), _triangles[t].end(), a, d);
      std::replace(_triangles[u].begin(), _triangles[u].end(), b, c);
      _addTriangle(t);
      _addTriangle(u);
      _edges.erase(_key(a, b));
      remove(_neighbours[a], b);
      remove(_neighbours[b], a);
      _neighbours[c].push_back(d);
      _neighbours[d].push_back(c);
      remove(_star[a], t);
      remove(_star[b], u);
      _star[c].push_back(u);
      _star[d].push_back(t);
    }

    // Try to give a missing edge to node c, by swapping the edge facing it in
    // one of its triangles
    bool _improveBySwap(int c)
    {
      const std::vector<int> star = _star[c];
      for(int t : star) {
        int j = 0;
        while(_triangles[t][j] != c) j++;
        int a = _triangles[t][(j + 1) % 3], b = _triangles[t][(j + 2) % 3];
        const edgeData e = _edges[_key(a, b)];
        if(e.fixed || e.t[1] < 0) continue;
        int u = (e.t[0] == t) ? e.t[1] : e.t[0], d = -1;
        for(int k : _triangles[u])
          if(k != a && k != b) d = k;
        if(_label[d] == _label[c] || _edges.count(_key(c, d))) continue;
        // both new triangles must be well oriented
        SVector3 n1 = crossprod(_vector(c, a), _vector(c, d));
        SVector3 n2 = crossprod(_vector(c, d), _vector(c, b));
        SVector3 n = n1 + n2;
        if(std::min(dot(n1, n), dot(n2, n)) < 0.1 * dot(n, n)) continue;
        auto cost = [&]() {
          return (int)_uniform(t) + (int)_uniform(u) +
                 3 * (_missing(a) + _missing(b) + _missing(c) + _missing(d));
        };
        int before = cost();
        _swapEdge(a, b, c, d, t, u);
        if(cost() < before) return true;
        _swapEdge(d, c, b, a, t, u);
      }
      return false;
    }

    void _improveLabels()
    {
      // (the total cost, an integer, decreases with each change)
      bool changed = true;
      while(changed) {
        changed = false;
        for(std::size_t v = 0; v < _nodes.size(); v++) {
          if(_missing(v) && _improveBySwap(v)) changed = true;
          if(_fixed[v]) continue;
          int before = _cost(v);
          if(!before) continue;
          _label[v] = 1 - _label[v];
          if(_cost(v) < before)
            changed = true;
          else
            _label[v] = 1 - _label[v];
        }
      }
    }

    // Split the edge (a, b) shared by two triangles with a node at point p
    void _splitEdge(int a, int b, const SPoint3 &p)
    {
      const edgeData e = _edges[_key(a, b)];
      int m = _nodes.size();
      _nodes.push_back(newNode(_gf, p, _nodes[a], _nodes[b]));
      _label.push_back(1 - _label[a]);
      for(int i = 0; i < 2; i++) {
        int t = e.t[i];
        _removeTriangle(t);
        std::array<int, 3> n = _triangles[t];
        std::replace(_triangles[t].begin(), _triangles[t].end(), a, m);
        std::replace(n.begin(), n.end(), b, m);
        _addTriangle(t);
        _triangles.push_back(n);
        _addTriangle(_triangles.size() - 1);
      }
    }

    void _splitUniformTriangles()
    {
      // first the edges between two of them, then the others
      for(int pass = 0; pass < 2; pass++) {
        const std::size_t numTriangles = _triangles.size();
        for(std::size_t t = 0; t < numTriangles; t++) {
          if(!_uniform(t)) continue;
          const std::array<int, 3> n = _triangles[t];
          int best = -1;
          double length = 0.;
          for(int j = 0; j < 3; j++) {
            const edgeData &e = _edges[_key(n[j], n[(j + 1) % 3])];
            if(e.fixed || e.t[1] < 0) continue;
            int other = (e.t[0] == (int)t) ? e.t[1] : e.t[0];
            if(pass == 0 && !_uniform(other)) continue;
            double l = _vector(n[j], n[(j + 1) % 3]).norm();
            if(l > length) {
              length = l;
              best = j;
            }
          }
          if(best < 0) continue;
          int a = n[best], b = n[(best + 1) % 3];
          SPoint3 p = (_nodes[a]->point() + _nodes[b]->point()) * 0.5;
          // the other triangle will give a quadrangle with 3 nodes on the
          // split edge: with the new node inside this triangle, it is convex
          if(pass)
            p = (_nodes[n[0]]->point() + _nodes[n[1]]->point() +
                 _nodes[n[2]]->point()) * (1. / 3.);
          _splitEdge(a, b, p);
        }
      }
    }

  public:
    bipartiteLabelling(GFace *gf) : _gf(gf)
    {
      std::unordered_map<MVertex *, int> index;
      auto add = [&](MVertex *v) {
        auto it = index.insert(std::make_pair(v, (int)_nodes.size()));
        if(it.second) _nodes.push_back(v);
        return it.first->second;
      };
      for(MTriangle *t : gf->triangles) {
        std::array<int, 3> n = {
          {add(t->getVertex(0)), add(t->getVertex(1)), add(t->getVertex(2))}};
        _triangles.push_back(n);
        _addTriangle(_triangles.size() - 1);
      }
      auto fix = [&](MVertex *v0, MVertex *v1) {
        auto i0 = index.find(v0), i1 = index.find(v1);
        if(i0 == index.end() || i1 == index.end()) return;
        auto it = _edges.find(_key(i0->second, i1->second));
        if(it != _edges.end()) it->second.fixed = true;
      };
      for(const MEdge &e : curveEdges(gf)) fix(e.getVertex(0), e.getVertex(1));
      for(MQuadrangle *q : gf->quadrangles)
        for(int j = 0; j < 4; j++)
          fix(q->getVertex(j), q->getVertex((j + 1) % 4));
      for(auto &e : _edges)
        if(e.second.t[1] < 0) e.second.fixed = true;

      _label.resize(_nodes.size(), -1);
      _fixed.resize(_nodes.size(), false);
      _neighbours.resize(_nodes.size());
      _star.resize(_nodes.size());
      for(auto &e : _edges) {
        _neighbours[e.first.first].push_back(e.first.second);
        _neighbours[e.first.second].push_back(e.first.first);
      }
      std::vector<double> angle(_nodes.size(), 0.);
      std::vector<bool> onCurve(_nodes.size(), false);
      _open.resize(_nodes.size(), false);
      for(auto &e : _edges)
        if(e.second.fixed)
          onCurve[e.first.first] = onCurve[e.first.second] = true;
      for(auto &e : _edges)
        if(e.second.t[1] < 0)
          _open[e.first.first] = _open[e.first.second] = true;
      for(std::size_t t = 0; t < _triangles.size(); t++) {
        for(int j = 0; j < 3; j++) {
          int v = _triangles[t][j];
          _star[v].push_back(t);
          angle[v] += angleAt(_nodes[v]->point(),
                              _nodes[_triangles[t][(j + 1) % 3]]->point(),
                              _nodes[_triangles[t][(j + 2) % 3]]->point());
        }
      }
      // no quadrangle should have an angle close to 180 degrees
      for(std::size_t v = 0; v < _nodes.size(); v++)
        _needed.push_back(_open[v] ?
                            2 + (int)(angle[v] / (150. * M_PI / 180.)) :
                            (onCurve[v] ? 4 : 3));
    }

    void recombine()
    {
      const std::size_t numNodes = _nodes.size();
      int numBad = _labelFixedEdges();
      if(numBad)
        Msg::Warning("Surface %d cannot be recombined into quadrangles only: "
                     "some of its boundary loops have an odd number of "
                     "elements", _gf->tag());
      _propagateLabels();
      _improveLabels();
      _splitUniformTriangles();
      Msg::Debug("Bipartite labelling of surface %d: %lu nodes added",
                 _gf->tag(), _nodes.size() - numNodes);

      for(MTriangle *t : _gf->triangles) delete t;
      _gf->triangles.clear();
      for(std::size_t t = 0; t < _triangles.size(); t++) {
        const std::array<int, 3> &n = _triangles[t];
        bool paired = false;
        for(int j = 0; j < 3 && !paired; j++) {
          int a = n[j], b = n[(j + 1) % 3], c = n[(j + 2) % 3];
          const edgeData &e = _edges[_key(a, b)];
          if(e.fixed || e.t[1] < 0 || _label[a] != _label[b]) continue;
          std::size_t other = (e.t[0] == (int)t) ? e.t[1] : e.t[0];
          if(_uniform(t) || _uniform(other)) continue;
          paired = true;
          if(other < t) continue;
          int d = -1;
          for(int k : _triangles[other])
            if(k != a && k != b) d = k;
          _gf->quadrangles.push_back(
            new MQuadrangle(_nodes[a], _nodes[d], _nodes[b], _nodes[c]));
        }
        if(!paired)
          _gf->triangles.push_back(
            new MTriangle(_nodes[n[0]], _nodes[n[1]], _nodes[n[2]]));
      }
    }
  };
} // namespace

void recombineWithBipartiteLabelling(GFace *gf)
{
  if(gf->triangles.empty() || gf->compound.size()) return;
  bipartiteLabelling b(gf);
  b.recombine();
}

void surroundFlatBoundaryQuadrangles(GFace *gf)
{
  const std::set<MEdge, MEdgeLessThan> edges = curveEdges(gf);
  const std::size_t numQuadrangles = gf->quadrangles.size();
  for(std::size_t k = 0; k < numQuadrangles; k++) {
    MQuadrangle *q = gf->quadrangles[k];
    MVertex *out[4], *in[4];
    for(int i = 0; i < 4; i++) out[i] = q->getVertex(i);
    int flat = -1;
    for(int i = 0; i < 4; i++) {
      if(!edges.count(MEdge(out[i], out[(i + 1) % 4])) ||
         !edges.count(MEdge(out[i], out[(i + 3) % 4])))
        continue;
      // (the angle in the surface, not in space)
      const SPoint3 p = out[i]->point(), c = out[(i + 2) % 4]->point();
      if(angleAt(p, out[(i + 1) % 4]->point(), c) +
           angleAt(p, c, out[(i + 3) % 4]->point()) >
         160. * M_PI / 180.)
        flat = i;
    }
    if(flat < 0) continue;
    // the center of the 3 other nodes is inside
    SPoint3 c(0., 0., 0.);
    for(int i = 0; i < 4; i++)
      if(i != flat) c += out[i]->point() * (1. / 3.);
    for(int i = 0; i < 4; i++) {
      double t = (i == flat) ? 0.3 : 0.5;
      in[i] = newNode(gf, out[i]->point() * (1. - t) + c * t, out[i],
                      out[(i + 1) % 4]);
    }
    for(int i = 0; i < 4; i++) {
      int j = (i + 1) % 4;
      gf->quadrangles.push_back(new MQuadrangle(out[i], out[j], in[j], in[i]));
      q->setVertex(i, in[i]);
    }
  }
}
