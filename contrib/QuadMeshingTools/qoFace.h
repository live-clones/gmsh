// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.

#pragma once

#include "qoHalfEdge.h"
#include "SVector3.h"
#include <algorithm>
#include <cmath>
#include <memory>
#include <set>
#include <vector>

class GFace;
class MVertex;

namespace QuadOpt {

  using Cell = HalfEdgeMesh::Cell;
  using Points = std::vector<SVector3>;

  // The corners of a cell (at most four), without heap allocation.
  struct Corners {
    SVector3 p[4];
    int n = 0;
    const SVector3 *data() const { return p; }
    const SVector3 &operator[](int i) const { return p[i]; }
    SVector3 &operator[](int i) { return p[i]; }
    int size() const { return n; }
    SVector3 *begin() { return p; }
    SVector3 *end() { return p + n; }
  };

  // Area-weighted normal of a polygon, and its unit version (zero if null).
  inline SVector3 areaNormal(const SVector3 *p, int n)
  {
    SVector3 normal(0., 0., 0.);
    for(int i = 1; i + 1 < n; ++i)
      normal += crossprod(p[i] - p[0], p[i + 1] - p[0]);
    return normal;
  }

  inline SVector3 meanNormal(const SVector3 *p, int n)
  {
    SVector3 normal = areaNormal(p, n);
    if(normal.norm() > 0.) normal.normalize();
    return normal;
  }

  // Angle between two vectors in degrees (90 if one is null).
  inline double degrees(const SVector3 &a, const SVector3 &b)
  {
    const double la = a.norm(), lb = b.norm();
    if(!(la > 0.) || !(lb > 0.)) return 90.;
    return std::acos(std::max(-1., std::min(1., dot(a, b) / (la * lb)))) * 180. /
           M_PI;
  }

  inline double cornerAngle(const SVector3 *p, int n, int i)
  {
    return degrees(p[(i + n - 1) % n] - p[i], p[(i + 1) % n] - p[i]);
  }

  // Largest angle between the normals of the two triangles of a quad, over both
  // diagonals.
  inline double warping(const SVector3 *p)
  {
    double worst = 0.;
    for(int d = 0; d < 2; ++d) {
      const SVector3 t1[3] = {p[d], p[(d + 1) % 4], p[(d + 2) % 4]};
      const SVector3 t2[3] = {p[d], p[(d + 2) % 4], p[(d + 3) % 4]};
      const SVector3 a = areaNormal(t1, 3), b = areaNormal(t2, 3);
      if(!(a.norm() > 0.) || !(b.norm() > 0.)) return 180.;
      worst = std::max(worst, degrees(a, b));
    }
    return worst;
  }

  // True if warping(p) <= limit (degrees), without the arc cosines.
  inline bool warpingWithin(const SVector3 *p, double limit)
  {
    const double c = std::cos(limit * M_PI / 180.);
    for(int d = 0; d < 2; ++d) {
      const SVector3 t1[3] = {p[d], p[(d + 1) % 4], p[(d + 2) % 4]};
      const SVector3 t2[3] = {p[d], p[(d + 2) % 4], p[(d + 3) % 4]};
      const SVector3 a = areaNormal(t1, 3), b = areaNormal(t2, 3);
      const double na = a.norm(), nb = b.norm();
      if(!(na > 0.) || !(nb > 0.) || dot(a, b) < c * na * nb) return false;
    }
    return true;
  }

  // Smallest signed corner sine, measured in the cell's own mean plane, times an
  // aspect factor; at most 1. Negative or tiny means invalid: reflex corner,
  // degenerate edge, or normal opposed to the reference normal.
  inline double quality(const SVector3 *p, int n, const SVector3 &nref)
  {
    SVector3 normal = areaNormal(p, n);
    const double area = normal.norm();
    if(!(area > 0.)) return -1.;
    normal *= 1. / area;
    if(dot(normal, nref) <= 0.) return -1.;
    double lmin = 1.e300, lmax = 0., sine = 1.e300;
    for(int i = 0; i < n; ++i) {
      const SVector3 a = p[i] - p[(i + n - 1) % n], b = p[(i + 1) % n] - p[i];
      const double la = a.norm(), lb = b.norm();
      if(!(la > 0.) || !(lb > 0.)) return -1.;
      lmin = std::min(lmin, lb);
      lmax = std::max(lmax, lb);
      sine = std::min(sine, dot(crossprod(a, b), normal) / (la * lb));
    }
    if(n == 3) sine /= 0.8660254037844386; // equilateral corner
    return std::min(sine, 1.) * std::min(1., 1.5 * lmin / lmax);
  }

  // What the corners of a quad other than its worst one add to its cost: the
  // sum over them of (1 - sine)^2, in the cell's own mean plane. A sheared quad,
  // with four corners off, then costs four times what a quad with one such
  // corner does: like a Winslow energy, and like the skew of an element
  // specification (the sum of the deviations of the angles from 90 degrees).
  inline double shear(const SVector3 *p)
  {
    const SVector3 normal = meanNormal(p, 4);
    double sum = 0., worst = 0.;
    for(int i = 0; i < 4; ++i) {
      const SVector3 a = p[i] - p[(i + 3) % 4], b = p[(i + 1) % 4] - p[i];
      const double l = a.norm() * b.norm();
      const double sine = l > 0. ? dot(crossprod(a, b), normal) / l : 0.;
      const double d = 1. - std::max(0., std::min(1., sine));
      sum += d * d;
      worst = std::max(worst, d * d);
    }
    return sum - worst;
  }

  // Alignment of a cell with the CAD: cosine between its normal and the mean of
  // the CAD normals at its vertices; -1 if these diverge too much (a cell too
  // large for the curvature).
  inline double alignment(const SVector3 *p, const SVector3 *nv, int n)
  {
    SVector3 mean(0., 0., 0.);
    for(int i = 0; i < n; ++i) mean += nv[i] * (1. / n);
    if(mean.norm() < 0.7) return -1.;
    mean.normalize();
    return dot(meanNormal(p, n), mean);
  }

  // One surface mesh as an oriented half-edge complex, imported from a GFace and
  // written back to it. What the optimizer (qoOptimizer.cpp) works on:
  // topology, CAD geometry, protected edges. Vertices on the CAD boundary are
  // fixed; the others may move and be removed.
  class FaceMesh {
  public:
    explicit FaceMesh(GFace *gf) : _gf(gf) {}
    bool build(); // false (face untouched) if it cannot be handled
    void sync(); // write the result back to the face
    // the geometry of a discrete surface without parametrization (see
    // _surface)
    struct Triangulation;

  protected:
    struct Vert {
      SVector3 p;
      double uv[2] = {0., 0.};
      bool hasUV = false;
      SVector3 n; // CAD normal, valid if hasN
      bool hasN = false;
      bool fixed = true; // on the CAD boundary: never moves, never removed
      MVertex *mv = nullptr; // null until a new vertex is synchronized
    };

    GFace *_gf;
    // A discrete surface without parametrization (the model of a mid-surface,
    // DiscreteCADModeler): its triangulation is its geometry, the closest
    // points and the normals are taken on it, and the parameters of a point
    // are the number of its triangle (null with a parametrization)
    std::shared_ptr<Triangulation> _surface;
    bool useTriangulation();
    // the normal of the surface at the parameters of a point
    SVector3 surfaceNormal(const double uv[2]) const;
    HalfEdgeMesh _he;
    std::vector<Vert> _v;
    std::set<std::uint64_t> _protected; // edges of CAD and embedded curves

    static std::uint64_t edgeKey(int a, int b)
    {
      return HalfEdgeMesh::key(std::min(a, b), std::max(a, b));
    }
    bool skip(const char *why) const;
    bool orient(std::vector<Cell> &cells);
    // the cells cut open along their edges of more than two cells (see build)
    void cutOpen(std::vector<Cell> &cells);

    Corners pointsOf(const Cell &c) const
    {
      Corners p;
      p.n = c.n;
      for(int i = 0; i < c.n; ++i) p.p[i] = _v[c.v[i]].p;
      return p;
    }
    int addVertex(const SVector3 &p, const double *uv); // new movable vertex
    bool ensureUV(int id);
    bool project(const SVector3 &x, const double *guess, SVector3 &out,
                 double *uv) const;
    SVector3 normalOf(int w, const SVector3 &fallback); // cached CAD normal
    double align(const Cell &c);
    double fit(const Cell &c); // quality against the CAD normal
    double selfQuality(const Cell &c) const;
    double deviation(const Cell &c);
    double maxDeviation(const std::vector<Cell> &cells);
  };

} // namespace QuadOpt
