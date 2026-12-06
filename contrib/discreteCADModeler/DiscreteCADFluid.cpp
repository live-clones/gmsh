// Gmsh Discrete CAD Modeler - Copyright (C) 2026 C. Geuzaine and J.-F. Remacle
//
// This program is free software: you can redistribute it and/or modify it under
// the terms of the GNU Affero General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option) any
// later version.
//
// This program is distributed in the hope that it will be useful, but WITHOUT
// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
// FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more
// details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>
#include <random>
#include <set>
#include "DiscreteCADFluid.h"

namespace {

  const double pi = 3.14159265358979323846;

  // a tree of boxes of triangles, for rays: whether a ray meets one
  class RayTree {
  public:
    RayTree(const std::vector<std::array<double, 3> > &x,
            const std::vector<std::array<int, 3> > &t)
      : _x(x), _t(t)
    {
      _order.resize(t.size());
      for(std::size_t i = 0; i < t.size(); i++) _order[i] = (int)i;
      if(!t.empty()) _build(0, (int)t.size());
    }
    // whether the ray from o along d meets a triangle (but skip)
    bool hits(const double o[3], const double d[3], int skip) const
    {
      if(_nodes.empty()) return false;
      double inv[3];
      for(int k = 0; k < 3; k++)
        inv[k] = d[k] != 0. ? 1. / d[k] : (d[k] >= 0. ? 1e300 : -1e300);
      int stack[128], n = 0;
      stack[n++] = 0;
      while(n) {
        const Node &N = _nodes[stack[--n]];
        double t0 = 0., t1 = 1e300;
        bool miss = false;
        for(int k = 0; k < 3 && !miss; k++) {
          double a = (N.lo[k] - o[k]) * inv[k], b = (N.hi[k] - o[k]) * inv[k];
          if(a > b) std::swap(a, b);
          t0 = std::max(t0, a);
          t1 = std::min(t1, b);
          if(t0 > t1) miss = true;
        }
        if(miss) continue;
        if(N.left < 0) {
          for(int i = N.first; i < N.first + N.count; i++)
            if(_order[i] != skip && _meets(_order[i], o, d)) return true;
        }
        else if(n < 126) {
          stack[n++] = N.left;
          stack[n++] = N.right;
        }
      }
      return false;
    }

  private:
    struct Node {
      double lo[3], hi[3];
      int left, right, first, count;
    };
    const std::vector<std::array<double, 3> > &_x;
    const std::vector<std::array<int, 3> > &_t;
    std::vector<Node> _nodes;
    std::vector<int> _order;
    int _build(int first, int count)
    {
      const int id = (int)_nodes.size();
      _nodes.push_back(Node());
      Node N;
      double clo[3] = {1e300, 1e300, 1e300}, chi[3] = {-1e300, -1e300, -1e300};
      for(int k = 0; k < 3; k++) {
        N.lo[k] = 1e300;
        N.hi[k] = -1e300;
      }
      for(int i = first; i < first + count; i++)
        for(int k = 0; k < 3; k++) {
          double c = 0.;
          for(int l = 0; l < 3; l++) {
            const double v = _x[_t[_order[i]][l]][k];
            N.lo[k] = std::min(N.lo[k], v);
            N.hi[k] = std::max(N.hi[k], v);
            c += v / 3.;
          }
          clo[k] = std::min(clo[k], c);
          chi[k] = std::max(chi[k], c);
        }
      N.first = first;
      N.count = count;
      N.left = N.right = -1;
      if(count > 4) {
        int a = 0;
        for(int k = 1; k < 3; k++)
          if(chi[k] - clo[k] > chi[a] - clo[a]) a = k;
        if(chi[a] > clo[a]) {
          const int half = count / 2;
          auto center = [&](int t) {
            return _x[_t[t][0]][a] + _x[_t[t][1]][a] + _x[_t[t][2]][a];
          };
          std::nth_element(
            _order.begin() + first, _order.begin() + first + half,
            _order.begin() + first + count,
            [&](int p, int q) { return center(p) < center(q); });
          N.left = _build(first, half);
          N.right = _build(first + half, count - half);
        }
      }
      _nodes[id] = N;
      return id;
    }
    // Moller and Trumbore (1997)
    bool _meets(int t, const double o[3], const double d[3]) const
    {
      const double *v0 = _x[_t[t][0]].data(), *v1 = _x[_t[t][1]].data(),
                   *v2 = _x[_t[t][2]].data();
      const double e1[3] = {v1[0] - v0[0], v1[1] - v0[1], v1[2] - v0[2]};
      const double e2[3] = {v2[0] - v0[0], v2[1] - v0[1], v2[2] - v0[2]};
      const double p[3] = {d[1] * e2[2] - d[2] * e2[1],
                           d[2] * e2[0] - d[0] * e2[2],
                           d[0] * e2[1] - d[1] * e2[0]};
      const double det = e1[0] * p[0] + e1[1] * p[1] + e1[2] * p[2];
      if(!(std::fabs(det) > 0.)) return false;
      const double inv = 1. / det;
      const double s[3] = {o[0] - v0[0], o[1] - v0[1], o[2] - v0[2]};
      const double u = (s[0] * p[0] + s[1] * p[1] + s[2] * p[2]) * inv;
      if(u < 0. || u > 1.) return false;
      const double q[3] = {s[1] * e1[2] - s[2] * e1[1],
                           s[2] * e1[0] - s[0] * e1[2],
                           s[0] * e1[1] - s[1] * e1[0]};
      const double v = (d[0] * q[0] + d[1] * q[1] + d[2] * q[2]) * inv;
      if(v < 0. || u + v > 1.) return false;
      return (e2[0] * q[0] + e2[1] * q[1] + e2[2] * q[2]) * inv > 0.;
    }
  };

  // a tree of the boxes of triangles: whether one meets a box (their boxes
  // overlapping it)
  class BoxesTree {
  public:
    BoxesTree(const std::vector<std::array<double, 6> > &boxes) : _b(boxes)
    {
      _order.resize(boxes.size());
      for(std::size_t i = 0; i < boxes.size(); i++) _order[i] = (int)i;
      if(!boxes.empty()) _build(0, (int)boxes.size());
    }
    bool meets(const double lo[3], const double hi[3]) const
    {
      if(_nodes.empty()) return false;
      std::vector<int> stack(1, 0);
      while(!stack.empty()) {
        const Node &N = _nodes[stack.back()];
        stack.pop_back();
        bool out = false;
        for(int k = 0; k < 3 && !out; k++)
          if(N.b[k] > hi[k] || N.b[3 + k] < lo[k]) out = true;
        if(out) continue;
        if(N.left < 0) {
          for(int i = N.first; i < N.first + N.count; i++) {
            const std::array<double, 6> &b = _b[_order[i]];
            bool o = false;
            for(int k = 0; k < 3 && !o; k++)
              if(b[k] > hi[k] || b[3 + k] < lo[k]) o = true;
            if(!o) return true;
          }
        }
        else {
          stack.push_back(N.left);
          stack.push_back(N.right);
        }
      }
      return false;
    }

  private:
    struct Node {
      double b[6];
      int left, right, first, count;
    };
    const std::vector<std::array<double, 6> > &_b;
    std::vector<Node> _nodes;
    std::vector<int> _order;
    int _build(int first, int count)
    {
      const int id = (int)_nodes.size();
      _nodes.push_back(Node());
      Node N;
      for(int k = 0; k < 3; k++) {
        N.b[k] = 1e300;
        N.b[3 + k] = -1e300;
      }
      for(int i = first; i < first + count; i++)
        for(int k = 0; k < 3; k++) {
          N.b[k] = std::min(N.b[k], _b[_order[i]][k]);
          N.b[3 + k] = std::max(N.b[3 + k], _b[_order[i]][3 + k]);
        }
      N.first = first;
      N.count = count;
      N.left = N.right = -1;
      if(count > 8) {
        int a = 0;
        for(int k = 1; k < 3; k++)
          if(N.b[3 + k] - N.b[k] > N.b[3 + a] - N.b[a]) a = k;
        const int half = count / 2;
        std::nth_element(_order.begin() + first, _order.begin() + first + half,
                         _order.begin() + first + count, [&](int p, int q) {
                           return _b[p][a] + _b[p][3 + a] <
                                  _b[q][a] + _b[q][3 + a];
                         });
        N.left = _build(first, half);
        N.right = _build(first + half, count - half);
      }
      _nodes[id] = N;
      return id;
    }
  };

} // namespace

void visibleSides(const std::vector<std::array<double, 3> > &x,
                  const std::vector<std::array<int, 3> > &triangles,
                  const std::vector<int> &piece, int pieces,
                  std::vector<char> &kind, const std::vector<int> *part)
{
  kind.assign(pieces, 'h');
  if(triangles.empty()) return;
  RayTree tree(x, triangles);
  // (the size of the soup, for the offset of the rays)
  double lo[3] = {1e300, 1e300, 1e300}, hi[3] = {-1e300, -1e300, -1e300};
  for(auto &p : x)
    for(int k = 0; k < 3; k++) {
      lo[k] = std::min(lo[k], p[k]);
      hi[k] = std::max(hi[k], p[k]);
    }
  const double diag = std::sqrt((hi[0] - lo[0]) * (hi[0] - lo[0]) +
                                (hi[1] - lo[1]) * (hi[1] - lo[1]) +
                                (hi[2] - lo[2]) * (hi[2] - lo[2]));
  // the triangles of each piece (by part), their cumulated areas, where each
  // part starts
  std::vector<std::vector<int> > of(pieces);
  std::vector<std::vector<double> > cumul(pieces);
  std::vector<std::vector<std::size_t> > partStart(pieces);
  std::vector<int> order(triangles.size());
  for(std::size_t t = 0; t < triangles.size(); t++) order[t] = (int)t;
  if(part)
    std::stable_sort(order.begin(), order.end(),
                     [&](int a, int b) { return (*part)[a] < (*part)[b]; });
  for(int t : order) {
    const int p = piece[t];
    if(p < 0 || p >= pieces) continue;
    if(of[p].empty() || (part && (*part)[t] != (*part)[of[p].back()]))
      partStart[p].push_back(of[p].size());
    const double *a = x[triangles[t][0]].data(), *b = x[triangles[t][1]].data(),
                 *c = x[triangles[t][2]].data();
    const double e1[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]};
    const double e2[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
    const double n[3] = {e1[1] * e2[2] - e1[2] * e2[1],
                         e1[2] * e2[0] - e1[0] * e2[2],
                         e1[0] * e2[1] - e1[1] * e2[0]};
    const double area = 0.5 * std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
    of[p].push_back((int)t);
    cumul[p].push_back((cumul[p].empty() ? 0. : cumul[p].back()) + area);
  }
  const int samples = 32, least = 4, most = 1024, rays = 16;
#pragma omp parallel for schedule(dynamic)
  for(int p = 0; p < pieces; p++) {
    if(of[p].empty() || !(cumul[p].back() > 0.)) continue;
    std::mt19937 rng(12345u + (unsigned)p);
    std::uniform_real_distribution<double> U(0., 1.);
    // (the area each point stands for, seen from the front, from the back;
    // whether any ray leaves at all)
    double seen[2] = {0., 0.};
    bool any = false;
    // (the points of each part: least at least, samples over the piece by
    // their areas, most in all)
    std::vector<std::pair<double, double> > ranges; // of cumulated areas
    std::vector<int> counts;
    const std::size_t np = partStart[p].size();
    for(std::size_t j = 0; j < np; j++) {
      const std::size_t a = partStart[p][j],
                        b = j + 1 < np ? partStart[p][j + 1] : of[p].size();
      const double lo = a ? cumul[p][a - 1] : 0., hi = cumul[p][b - 1];
      if(!(hi > lo)) continue;
      ranges.push_back({lo, hi});
      counts.push_back(std::max(
        least, (int)std::lround(samples * (hi - lo) / cumul[p].back())));
    }
    int total = 0;
    for(int c : counts) total += c;
    if(total > most)
      for(int &c : counts) c = std::max(1, c * most / total);
    std::vector<double> at, weight; // (the cumulated areas of the points)
    for(std::size_t j = 0; j < ranges.size(); j++)
      for(int k = 0; k < counts[j]; k++) {
        at.push_back(ranges[j].first +
                     U(rng) * (ranges[j].second - ranges[j].first));
        weight.push_back((ranges[j].second - ranges[j].first) / counts[j]);
      }
    for(std::size_t ip = 0; ip < at.size(); ip++) {
      const double r = at[ip];
      // a triangle by its area, a point in it
      const std::size_t i =
        std::upper_bound(cumul[p].begin(), cumul[p].end(), r) - cumul[p].begin();
      const int t = of[p][std::min(i, of[p].size() - 1)];
      const double *a = x[triangles[t][0]].data(),
                   *b = x[triangles[t][1]].data(),
                   *c = x[triangles[t][2]].data();
      double u1 = U(rng), u2 = U(rng);
      if(u1 + u2 > 1.) {
        u1 = 1. - u1;
        u2 = 1. - u2;
      }
      double o[3], n[3], t1[3], t2[3];
      for(int k = 0; k < 3; k++)
        o[k] = a[k] + u1 * (b[k] - a[k]) + u2 * (c[k] - a[k]);
      const double e1[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]};
      const double e2[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
      n[0] = e1[1] * e2[2] - e1[2] * e2[1];
      n[1] = e1[2] * e2[0] - e1[0] * e2[2];
      n[2] = e1[0] * e2[1] - e1[1] * e2[0];
      const double ln = std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
      if(!(ln > 0.)) continue;
      for(int k = 0; k < 3; k++) n[k] /= ln;
      // (a frame around the normal)
      const int m = std::fabs(n[0]) < 0.9 ? 0 : 1;
      double e[3] = {0., 0., 0.};
      e[m] = 1.;
      t1[0] = n[1] * e[2] - n[2] * e[1];
      t1[1] = n[2] * e[0] - n[0] * e[2];
      t1[2] = n[0] * e[1] - n[1] * e[0];
      const double l1 = std::sqrt(t1[0] * t1[0] + t1[1] * t1[1] + t1[2] * t1[2]);
      for(int k = 0; k < 3; k++) t1[k] /= l1;
      t2[0] = n[1] * t1[2] - n[2] * t1[1];
      t2[1] = n[2] * t1[0] - n[0] * t1[2];
      t2[2] = n[0] * t1[1] - n[1] * t1[0];
      for(int side = 0; side < 2; side++) {
        const double sign = side ? -1. : 1.;
        double from[3];
        for(int k = 0; k < 3; k++) from[k] = o[k] + sign * 1e-9 * diag * n[k];
        for(int j = 0; j < rays; j++) {
          // (directions about the normal, as cos(theta) more often)
          const double phi = 2. * pi * U(rng), r2 = U(rng);
          const double ct = std::sqrt(1. - r2), st = std::sqrt(r2);
          double d[3];
          for(int k = 0; k < 3; k++)
            d[k] = st * std::cos(phi) * t1[k] + st * std::sin(phi) * t2[k] +
                   sign * ct * n[k];
          if(!tree.hits(from, d, t)) {
            seen[side] += weight[ip];
            any = true;
          }
        }
      }
    }
    const double most = std::max(seen[0], seen[1]),
                 least = std::min(seen[0], seen[1]);
    if(!any)
      kind[p] = 'h';
    else if(3. * least >= most)
      kind[p] = 's';
    else
      kind[p] = seen[0] >= seen[1] ? 'f' : 't';
  }
}

void seenTriangles(const std::vector<std::array<double, 3> > &x,
                   const std::vector<std::array<int, 3> > &triangles,
                   std::vector<char> &seen, int rays, int more)
{
  seen.assign(triangles.size(), 0);
  if(triangles.empty()) return;
  RayTree tree(x, triangles);
  double lo[3] = {1e300, 1e300, 1e300}, hi[3] = {-1e300, -1e300, -1e300};
  for(auto &p : x)
    for(int k = 0; k < 3; k++) {
      lo[k] = std::min(lo[k], p[k]);
      hi[k] = std::max(hi[k], p[k]);
    }
  const double diag = std::sqrt((hi[0] - lo[0]) * (hi[0] - lo[0]) +
                                (hi[1] - lo[1]) * (hi[1] - lo[1]) +
                                (hi[2] - lo[2]) * (hi[2] - lo[2]));
  const long n = (long)triangles.size();
#pragma omp parallel for schedule(dynamic, 1024)
  for(long t = 0; t < n; t++) {
    const double *a = x[triangles[t][0]].data(), *b = x[triangles[t][1]].data(),
                 *c = x[triangles[t][2]].data();
    const double e1[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]};
    const double e2[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
    double nn[3] = {e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2],
                    e1[0] * e2[1] - e1[1] * e2[0]};
    const double ln = std::sqrt(nn[0] * nn[0] + nn[1] * nn[1] + nn[2] * nn[2]);
    if(!(ln > 0.)) continue;
    for(int k = 0; k < 3; k++) nn[k] /= ln;
    // (a frame around the normal)
    const int m = std::fabs(nn[0]) < 0.9 ? 0 : 1;
    double e[3] = {0., 0., 0.}, t1[3], t2[3];
    e[m] = 1.;
    t1[0] = nn[1] * e[2] - nn[2] * e[1];
    t1[1] = nn[2] * e[0] - nn[0] * e[2];
    t1[2] = nn[0] * e[1] - nn[1] * e[0];
    const double l1 = std::sqrt(t1[0] * t1[0] + t1[1] * t1[1] + t1[2] * t1[2]);
    for(int k = 0; k < 3; k++) t1[k] /= l1;
    t2[0] = nn[1] * t1[2] - nn[2] * t1[1];
    t2[1] = nn[2] * t1[0] - nn[0] * t1[2];
    t2[2] = nn[0] * t1[1] - nn[1] * t1[0];
    // (a small generator of its own: xorshift64*)
    std::uint64_t s = 0x9e3779b97f4a7c15ull * (std::uint64_t)(t + 1);
    auto U = [&s]() {
      s ^= s >> 12;
      s ^= s << 25;
      s ^= s >> 27;
      return ((s * 0x2545f4914f6cdd1dull) >> 11) * (1. / 9007199254740992.);
    };
    char bits = 0;
    for(int round = 0; round < 2 && !bits; round++) {
      const int count = round ? more : rays;
      for(int side = 0; side < 2; side++) {
        const double sign = side ? -1. : 1.;
        for(int j = 0; j < count && !(bits & (1 << side)); j++) {
          double u1 = U(), u2 = U();
          if(u1 + u2 > 1.) {
            u1 = 1. - u1;
            u2 = 1. - u2;
          }
          double from[3], d[3];
          for(int k = 0; k < 3; k++)
            from[k] = a[k] + u1 * e1[k] + u2 * e2[k] + sign * 1e-9 * diag * nn[k];
          const double phi = 2. * pi * U(), r2 = U();
          const double ct = std::sqrt(1. - r2), st = std::sqrt(r2);
          for(int k = 0; k < 3; k++)
            d[k] = st * std::cos(phi) * t1[k] + st * std::sin(phi) * t2[k] +
                   sign * ct * nn[k];
          if(!tree.hits(from, d, (int)t)) bits |= (char)(1 << side);
        }
      }
    }
    seen[t] = bits;
  }
}

void octreeCuts(const double axes[3][3], const double lo[3],
                const double hi[3], double h,
                const std::vector<std::array<double, 3> > &points,
                const std::vector<std::array<double, 3> > &x,
                const std::vector<std::array<int, 3> > &triangles,
                double inside, const WindingOfPoints &windingAt,
                std::vector<std::array<double, 3> > &xyz,
                std::vector<std::array<int, 3> > &tri)
{
  xyz.clear();
  tri.clear();
  // the cells on a lattice of 2^30 units along each axis, so that the same
  // faces are at the same place exactly
  const int64_t full = (int64_t)1 << 30;
  struct Cell {
    int64_t a[3], b[3];
    std::vector<int> points;
    int depth;
  };
  auto coord = [&](int k, int64_t i) {
    return lo[k] + (hi[k] - lo[k]) * ((double)i / (double)full);
  };
  auto extent = [&](const Cell &c, int k) {
    return (hi[k] - lo[k]) * ((double)(c.b[k] - c.a[k]) / (double)full);
  };
  auto world = [&](const double s[3], std::array<double, 3> &p) {
    for(int k = 0; k < 3; k++)
      p[k] = axes[0][k] * s[0] + axes[1][k] * s[1] + axes[2][k] * s[2];
  };
  // (the points in the frame of the box)
  std::vector<std::array<double, 3> > local(points.size());
  for(std::size_t i = 0; i < points.size(); i++)
    for(int a = 0; a < 3; a++)
      local[i][a] = axes[a][0] * points[i][0] + axes[a][1] * points[i][1] +
                    axes[a][2] * points[i][2];
  std::vector<std::array<double, 6> > boxes(triangles.size());
  for(std::size_t t = 0; t < triangles.size(); t++) {
    for(int k = 0; k < 3; k++) {
      boxes[t][k] = 1e300;
      boxes[t][3 + k] = -1e300;
    }
    for(int v : triangles[t])
      for(int a = 0; a < 3; a++) {
        const double s = axes[a][0] * x[v][0] + axes[a][1] * x[v][1] +
                         axes[a][2] * x[v][2];
        boxes[t][a] = std::min(boxes[t][a], s);
        boxes[t][3 + a] = std::max(boxes[t][3 + a], s);
      }
  }
  const BoxesTree objects(boxes);
  // (the winding numbers at the corners of the cells, on the lattice)
  std::map<std::array<int64_t, 3>, double> atCorner;
  std::vector<Cell> level(1), leaves;
  for(int k = 0; k < 3; k++) {
    level[0].a[k] = 0;
    level[0].b[k] = full;
  }
  level[0].depth = 0;
  for(std::size_t i = 0; i < points.size(); i++) {
    bool in = true;
    for(int k = 0; k < 3; k++)
      if(local[i][k] < lo[k] || local[i][k] > hi[k]) in = false;
    if(in) level[0].points.push_back((int)i);
  }
  const std::size_t maxLeaves = 2000000;
  while(!level.empty()) {
    // (the winding number at the corners of the cells without points, larger
    // than h)
    auto big = [&](const Cell &c) {
      double size = 0.;
      for(int k = 0; k < 3; k++) size = std::max(size, extent(c, k));
      return size;
    };
    std::vector<std::array<int64_t, 3> > keys;
    for(const Cell &c : level) {
      if(!(big(c) > h) || !c.points.empty()) continue;
      for(int j = 0; j < 8; j++) {
        const std::array<int64_t, 3> I = {j & 1 ? c.b[0] : c.a[0],
                                          j & 2 ? c.b[1] : c.a[1],
                                          j & 4 ? c.b[2] : c.a[2]};
        if(atCorner.insert({I, 0.}).second) keys.push_back(I);
      }
    }
    if(!keys.empty()) {
      std::vector<std::array<double, 3> > q(keys.size());
      for(std::size_t j = 0; j < keys.size(); j++) {
        double s[3];
        for(int k = 0; k < 3; k++) s[k] = coord(k, keys[j][k]);
        world(s, q[j]);
      }
      std::vector<double> w(q.size(), 0.);
      windingAt(q, w);
      for(std::size_t j = 0; j < keys.size(); j++) atCorner[keys[j]] = w[j];
    }
    std::vector<char> ambiguous(level.size(), 0);
    for(std::size_t i = 0; i < level.size(); i++) {
      const Cell &c = level[i];
      const double size = big(c);
      if(!(size > h) || !c.points.empty()) continue;
      double wmin = 1e300, wmax = -1e300;
      for(int j = 0; j < 8; j++) {
        const double w = atCorner[{j & 1 ? c.b[0] : c.a[0],
                                   j & 2 ? c.b[1] : c.a[1],
                                   j & 4 ? c.b[2] : c.a[2]}];
        wmin = std::min(wmin, w);
        wmax = std::max(wmax, w);
      }
      if(!(wmin < inside && wmax > inside)) continue;
      if(size < 8. * h) {
        double l[3], u[3];
        for(int k = 0; k < 3; k++) {
          l[k] = coord(k, c.a[k]);
          u[k] = coord(k, c.b[k]);
        }
        if(objects.meets(l, u)) continue;
      }
      ambiguous[i] = 1;
    }
    std::vector<Cell> next;
    for(std::size_t i = 0; i < level.size(); i++) {
      Cell &c = level[i];
      double size = 0.;
      for(int k = 0; k < 3; k++) size = std::max(size, extent(c, k));
      const bool divide = size > h && (!c.points.empty() || ambiguous[i]) &&
                          leaves.size() + next.size() < maxLeaves;
      if(!divide) {
        leaves.push_back(std::move(c));
        continue;
      }
      // (along the sides longer than half the longest one)
      bool split[3];
      for(int k = 0; k < 3; k++)
        split[k] = extent(c, k) >= 0.5 * size && c.b[k] - c.a[k] > 1;
      std::vector<Cell> kids(1);
      kids[0] = c;
      kids[0].points.clear();
      kids[0].depth = c.depth + 1;
      for(int k = 0; k < 3; k++) {
        if(!split[k]) continue;
        const int64_t m = (c.a[k] + c.b[k]) / 2;
        const std::size_t n = kids.size();
        for(std::size_t j = 0; j < n; j++) {
          Cell other = kids[j];
          kids[j].b[k] = m;
          other.a[k] = m;
          kids.push_back(other);
        }
      }
      for(int i0 : c.points)
        for(auto &kid : kids) {
          bool in = true;
          for(int k = 0; k < 3 && in; k++)
            if(local[i0][k] < coord(k, kid.a[k]) ||
               local[i0][k] > coord(k, kid.b[k]))
              in = false;
          if(in) {
            kid.points.push_back(i0);
            break;
          }
        }
      for(auto &kid : kids) next.push_back(std::move(kid));
    }
    level.swap(next);
  }
  // the faces of the leaves inside the box, each one once
  std::set<std::array<int64_t, 6> > faces; // axis, coordinate, ranges
  for(const Cell &c : leaves) {
    if(!c.depth) continue;
    for(int k = 0; k < 3; k++)
      for(int64_t i : {c.a[k], c.b[k]}) {
        if(i == 0 || i == full) continue;
        const int k1 = (k + 1) % 3, k2 = (k + 2) % 3;
        faces.insert({k, i, c.a[k1], c.b[k1], c.a[k2], c.b[k2]});
      }
  }
  std::map<std::array<int64_t, 3>, int> index;
  auto vertex = [&](const std::array<int64_t, 3> &I) {
    auto it = index.find(I);
    if(it != index.end()) return it->second;
    double s[3];
    for(int k = 0; k < 3; k++) s[k] = coord(k, I[k]);
    std::array<double, 3> p;
    world(s, p);
    const int n = (int)xyz.size();
    xyz.push_back(p);
    index[I] = n;
    return n;
  };
  for(auto &f : faces) {
    const int k = (int)f[0], k1 = (k + 1) % 3, k2 = (k + 2) % 3;
    std::array<int, 4> v;
    const int64_t c1[4] = {f[2], f[3], f[3], f[2]},
                  c2[4] = {f[4], f[4], f[5], f[5]};
    for(int j = 0; j < 4; j++) {
      std::array<int64_t, 3> I;
      I[k] = f[1];
      I[k1] = c1[j];
      I[k2] = c2[j];
      v[j] = vertex(I);
    }
    tri.push_back({v[0], v[1], v[2]});
    tri.push_back({v[0], v[2], v[3]});
  }
}
