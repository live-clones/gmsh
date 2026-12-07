// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef DISCRETE_FACE_H
#define DISCRETE_FACE_H

#include <algorithm>
#include <functional>
#include <memory>
#include "GModel.h"
#include "GFace.h"
#include "MTriangle.h"
#include "SBoundingBox3d.h"
#include "rtree.h"

class MElementOctree;

class discreteFace : public GFace {
private:
  class param {
  public:
    MElementOctree *oct;
    mutable RTree<std::pair<MTriangle *, MTriangle *> *, double, 3> rtree3d;
    std::vector<std::pair<MTriangle *, MTriangle *> *> rtree3dData;
    std::vector<MVertex> v2d;
    std::vector<MVertex> v3d;
    std::vector<MTriangle> t2d;
    std::vector<MTriangle> t3d;
    std::vector<SVector3> CURV;
    double umin, umax, vmin, vmax;
    SBoundingBox3d bbox;
    param() : oct(nullptr), umin(-1), umax(1), vmin(-1), vmax(1) {}
    ~param();
    bool empty() const { return t2d.empty(); }
    void clear();
    bool checkPlanar();
  };
  param _param;
  // the triangulation alone (setTriangulation, no parametrization): the
  // search tree of its triangles (their indices), for the closest point
  // (built at the first query)
  mutable std::unique_ptr<RTree<std::size_t, double, 3> > _triangleTree;
  void _buildTriangulationSearch() const;
  ModelType _nativeType = UnknownModel;
  // the exact geometry of an analytic surface, if given: its point at the
  // parameters (u, v), the derivatives d of the point (d[0] = dx/du,
  // d[1] = dx/dv, d[2] = d2x/du2, d[3] = d2x/dv2, d[4] = d2x/dudv), and the
  // parameters of its point nearest to a point (near the parameters guess, if
  // not null)
  std::function<SPoint3(double, double)> _exactPoint;
  std::function<void(double, double, SVector3[5])> _exactDerivatives;
  std::function<SPoint2(const SPoint3 &, const double *)> _exactParameters;
  GPoint _intersectionWithCircle(const SVector3 &n1, const SVector3 &n2,
                                 const SVector3 &p, const double &R,
                                 double uv[2]);
  GPoint _intersectionWithCircleSpatial(const SVector3 &n1, const SVector3 &n2,
                                        const SVector3 &p, const double &R,
                                        double uv[2]);
  // the intersection with a circle found on the chart moved onto the exact
  // surface
  GPoint _exactIntersectionWithCircle(GPoint gp, const SVector3 &n1,
                                      const SVector3 &n2, const SVector3 &p,
                                      const double &R, double uv[2]);
  // (planar: the parametrization of a planar surface replaced by the
  // coordinates in its mean plane)
  void _createGeometryFromSTL(bool planar = true);
  GPoint _closestPoint(const SPoint3 &p, const double guess[2],
                       SVector3 *normal = nullptr) const;
  // the chart triangle containing (u, v), and the barycentric coordinates of
  // (u, v) in it if bary is given; -1 if none
  int _locate(double u, double v, double bary[2] = nullptr) const;
  SVector3 _normal(int position) const;
  void _computeSTLNormals();
  void _debugParametrization(bool uv);

public:
  // (geo: also create the surface in the GEO internals, so that scripts can
  // refer to it)
  discreteFace(GModel *model, int num, bool geo = true);
  discreteFace(GModel *model);
  virtual ~discreteFace() {}
  using GFace::point;
  GPoint point(double par1, double par2) const;
  SPoint2 parFromPoint(const SPoint3 &p, bool onSurface = true,
                       bool convTestXYZ = false) const;
  Range<double> parBounds(int i) const;
  bool containsParam(const SPoint2 &pt);
  SBoundingBox3d bounds(bool fast = false);
  GPoint closestPoint(const SPoint3 &queryPoint,
                      const double initialGuess[2]) const;
  // also returns the normal of the triangle on which the point lies; on a
  // triangulation without parametrization (setTriangulation), the nearest
  // point of its triangles and their normal, the parameters of the point
  // meaningless (0, 0), where the other one fails
  GPoint closestPoint(const SPoint3 &queryPoint, const double initialGuess[2],
                      SVector3 *normal) const;
  SVector3 normal(const SPoint2 &param) const;
  // the normal, if the point is in the chart
  bool normalIfContainsParam(const SPoint2 &param, SVector3 &normal) const;
  // the bounds of the components of the normals of the chart triangles that
  // can overlap the given triangle of the chart
  bool normalBoundsForParametricTriangle(const SPoint2 &p0, const SPoint2 &p1,
                                         const SPoint2 &p2, SVector3 &nmin,
                                         SVector3 &nmax) const;
  double curvatureMax(const SPoint2 &param) const;
  double curvatures(const SPoint2 &param, SVector3 &dirMax, SVector3 &dirMin,
                    double &curvMax, double &curvMin) const;
  GEntity::GeomType geomType() const { return DiscreteSurface; }
  virtual std::pair<SVector3, SVector3> firstDer(const SPoint2 &param) const;
  virtual void secondDer(const SPoint2 &param, SVector3 &dudu, SVector3 &dvdv,
                         SVector3 &dudv) const;
  int createGeometry();
  // the geometry and parametrization from a triangulation (3 node indices per
  // triangle) whose nodes have the coordinates xyz and the parameters uv,
  // instead of those computed from the mesh by createGeometry()
  void setParametrization(const std::vector<SPoint2> &uv,
                          const std::vector<SPoint3> &xyz,
                          const std::vector<int> &triangles);
  // the geometry as a triangulation only, without parametrization (meshed by
  // the Frontal-Delaunay algorithm on the triangulation, Mesh.Algorithm = 12)
  void setTriangulation(const std::vector<SPoint3> &xyz,
                        const std::vector<int> &triangles);
  virtual bool haveParametrization() { return !_param.empty(); }
  // the exact geometry of the surface, if it is analytic (see _exactPoint):
  // its points, derivatives, normals and curvatures are then computed from
  // it, the parametrization only giving the domain of the parameters
  void setExactGeometry(
    const std::function<SPoint3(double, double)> &point,
    const std::function<void(double, double, SVector3[5])> &derivatives,
    const std::function<SPoint2(const SPoint3 &, const double *)> &parameters)
  {
    _exactPoint = point;
    _exactDerivatives = derivatives;
    _exactParameters = parameters;
  }
  bool haveExactGeometry() const { return (bool)_exactPoint; }
  // the parameters of the point of the exact surface nearest to p, near the
  // parameters guess, even outside the domain (false without exact geometry)
  bool exactParameters(const SPoint3 &p, const SPoint2 &guess,
                       SPoint2 &uv) const
  {
    if(!_exactParameters) return false;
    const double g[2] = {guess.x(), guess.y()};
    uv = _exactParameters(p, g);
    return true;
  }
  virtual void mesh(bool verbose);
  int trianglePosition(double par1, double par2, double &u, double &v) const;
  GPoint intersectionWithCircle(const SVector3 &n1, const SVector3 &n2,
                                const SVector3 &p, const double &R,
                                double uv[2]);
  // Spatially accelerated variant used by the optimized frontal mesher. The
  // original implementation is intentionally kept for reproducible A/B
  // comparisons with algorithm 6.
  GPoint intersectionWithCircleSpatial(const SVector3 &n1,
                                       const SVector3 &n2,
                                       const SVector3 &p, const double &R,
                                       double uv[2]);
  bool writeParametrization(FILE *fp, bool binary);
  bool readParametrization(FILE *fp, bool binary);
  virtual void resetMeshAttributes();
  // UnknownModel, or the modeler that created the entity (the discrete CAD
  // modeler); a GEO synchronize removes the discrete entities of unknown
  // origin that the GEO internals do not hold
  void setNativeType(ModelType type) { _nativeType = type; }
  virtual ModelType getNativeType() const { return _nativeType; }
};

#endif
