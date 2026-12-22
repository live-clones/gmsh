// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <cmath>
#include <map>
#include "GModel.h"
#include "MElement.h"
#include "MPolygon.h"
#include "MPolyhedron.h"
#include "MElementBoxTree.h"
#include "BoxTree.h"
#include "Context.h"
#include "fullMatrix.h"
#include "bezierBasis.h"
#include "BasisFactory.h"
#include "SBoundingBox3d.h"

// The Bezier control points of a curved element, which bound it, as a linear
// combination of its nodes: the same for all the elements of a type, so
// computed once per type rather than by evaluating each element at the
// sampling points of its Bezier basis and converting them (MElement::
// getBezierVerticesCoord), which took 11 us per element, i.e. most of the 28 s
// the box tree of 2.5 million second-order tetrahedra took to build. Kept per
// thread, as box trees can be built concurrently.
static const fullMatrix<double> *lagrangeToBezier(MElement *e)
{
  thread_local std::map<int, fullMatrix<double>> cache;
  int type = e->getTypeForMSH();
  auto it = cache.find(type);
  if(it != cache.end()) return &it->second;
  const bezierBasis *basis =
    BasisFactory::getBezierBasis(e->getType(), e->getPolynomialOrder());
  const fullMatrix<double> &uvw =
    basis->getSamplingPointsToComputeBezierCoeff();
  int n = e->getNumShapeFunctions();
  fullMatrix<double> sf(uvw.size1(), n);
  double f[1256];
  for(int i = 0; i < uvw.size1(); i++) {
    double p[3] = {0., 0., 0.};
    for(int j = 0; j < uvw.size2(); j++) p[j] = uvw(i, j);
    e->getShapeFunctions(p[0], p[1], p[2], f);
    for(int j = 0; j < n; j++) sf(i, j) = f[j];
  }
  // the conversion to Bezier coefficients is linear, column by column
  bezierCoeff b(e->getFuncSpaceData(e->getPolynomialOrder(), false), sf);
  fullMatrix<double> &m = cache[type];
  m.resize(b.getNumCoeff(), b.getNumColumns());
  for(int i = 0; i < m.size1(); i++)
    for(int j = 0; j < m.size2(); j++) m(i, j) = b(i, j);
  return &m;
}

void MElementBB(void *a, double *min, double *max)
{
  MElement *e = static_cast<MElement *>(a);

  const fullMatrix<double> *m = nullptr;
  int n = e->getNumShapeFunctions();
  if(e->getPolynomialOrder() > 1 && n <= 1256) {
    m = lagrangeToBezier(e);
    if(m->size2() != n || !m->size1()) m = nullptr;
  }

  if(m) {
    double x[3 * 1256];
    for(int j = 0; j < n; j++) {
      const MVertex *v = e->getShapeFunctionNode(j);
      x[3 * j] = v->x();
      x[3 * j + 1] = v->y();
      x[3 * j + 2] = v->z();
    }
    for(int i = 0; i < m->size1(); i++) {
      double p[3] = {0., 0., 0.};
      for(int j = 0; j < n; j++) {
        double c = (*m)(i, j);
        p[0] += c * x[3 * j];
        p[1] += c * x[3 * j + 1];
        p[2] += c * x[3 * j + 2];
      }
      for(int k = 0; k < 3; k++) {
        if(!i || p[k] < min[k]) min[k] = p[k];
        if(!i || p[k] > max[k]) max[k] = p[k];
      }
    }
  }
  else if(e->getPolynomialOrder() == 1) {
    MVertex *v = e->getVertex(0);
    min[0] = max[0] = v->x();
    min[1] = max[1] = v->y();
    min[2] = max[2] = v->z();
    for(std::size_t i = 1; i < e->getNumVertices(); i++) {
      v = e->getVertex(i);
      min[0] = std::min(min[0], v->x());
      max[0] = std::max(max[0], v->x());
      min[1] = std::min(min[1], v->y());
      max[1] = std::max(max[1], v->y());
      min[2] = std::min(min[2], v->z());
      max[2] = std::max(max[2], v->z());
    }
  }
  else {
    bezierCoeff &bezNodes = *e->getBezierVerticesCoord();

    min[0] = max[0] = bezNodes(0, 0);
    min[1] = max[1] = bezNodes(0, 1);
    min[2] = max[2] = bezNodes(0, 2);
    for(int i = 1; i < bezNodes.getNumCoeff(); i++) {
      min[0] = std::min(min[0], bezNodes(i, 0));
      max[0] = std::max(max[0], bezNodes(i, 0));
      min[1] = std::min(min[1], bezNodes(i, 1));
      max[1] = std::max(max[1], bezNodes(i, 1));
      min[2] = std::min(min[2], bezNodes(i, 2));
      max[2] = std::max(max[2], bezNodes(i, 2));
    }

    delete &bezNodes;
  }

  SBoundingBox3d bb(min[0], min[1], min[2], max[0], max[1], max[2]);
  bb.thicken(0.01); // make 1% thicker
  max[0] = bb.max().x();
  max[1] = bb.max().y();
  max[2] = bb.max().z();
  min[0] = bb.min().x();
  min[1] = bb.min().y();
  min[2] = bb.min().z();
}

// How far the point is off the element, or -1 if it is not in it: in its
// reference element enlarged by tol, for a curve or a surface in space once
// projected onto it (the coordinates across it are ignored: a tolerance of the
// reference element cannot bound them), and then 0 for a volume.
static double offElement(MElement *e, const double *P, double tol)
{
  double uvw[3];
  // (the Newton iterations of a curved element do not converge for some points
  // off it, and can stop at coordinates inside it)
  if(!e->xyz2uvw(const_cast<double *>(P), uvw)) return -1.;
  int dim = e->getDim();
  // (the coordinates of a polygon are those of space: it looks itself at how
  // far off its plane the point is)
  if(e->getType() != TYPE_POLYG)
    for(int k = dim; k < 3; k++) uvw[k] = 0.;
  if(!e->isInside(uvw[0], uvw[1], uvw[2], tol)) return -1.;
  if(dim == 3) return 0.;
  SPoint3 q;
  e->pnt(uvw[0], uvw[1], uvw[2], q);
  return std::sqrt((q.x() - P[0]) * (q.x() - P[0]) +
                   (q.y() - P[1]) * (q.y() - P[1]) +
                   (q.z() - P[2]) * (q.z() - P[2]));
}

void MElementBoxTree::_insert(MElement *e)
{
  int dim = e->getDim();
  if(dim < 0 || dim > 3) return;
  BoxTree_Insert(e, _boxTree[dim]);
  // subdivide the polytopes now: the searches, which can run in several
  // threads, locate the points in their sub-simplices
  if(e->getType() == TYPE_POLYG)
    static_cast<MPolygon *>(e)->getNumTriangles();
  else if(e->getType() == TYPE_POLYH)
    static_cast<MPolyhedron *>(e)->getNumTetrahedra();
  _maxOrder = std::max(_maxOrder, e->getPolynomialOrder());
}

MElementBoxTree::MElementBoxTree(GModel *m) : _maxOrder(1), _maxTol(1.)
{
  for(int d = 0; d < 4; d++) _boxTree[d] = BoxTree_Create(MElementBB);
  std::vector<GEntity *> entities;
  m->getEntities(entities);
  // do not add Gvertex non-associated to any GEdge
  for(std::size_t i = 0; i < entities.size(); i++) {
    for(std::size_t j = 0; j < entities[i]->getNumMeshElements(); j++) {
      if(entities[i]->dim() == 0) {
        GVertex *gv = dynamic_cast<GVertex *>(entities[i]);
        if(gv && gv->edges().size() > 0) {
          _insert(entities[i]->getMeshElement(j));
        }
      }
      else
        _insert(entities[i]->getMeshElement(j));
    }
  }
  for(int d = 0; d < 4; d++) BoxTree_Arrange(_boxTree[d]);
}

MElementBoxTree::MElementBoxTree(const std::vector<MElement *> &v)
  : _maxOrder(1), _maxTol(0.1)
{
  for(int d = 0; d < 4; d++) _boxTree[d] = BoxTree_Create(MElementBB);
  for(std::size_t i = 0; i < v.size(); i++) _insert(v[i]);
  for(int d = 0; d < 4; d++) BoxTree_Arrange(_boxTree[d]);
}

MElementBoxTree::~MElementBoxTree()
{
  for(int d = 0; d < 4; d++) BoxTree_Delete(_boxTree[d]);
}

// Get the elements of dimension dim (all if dim == -1) containing the point:
// in the reference element enlarged by tol, and for a curve or a surface in
// space no farther off it than tol times its size (the enlarged reference
// element is about that much larger). All of them, by increasing dimension, or
// only one, trying the highest dimension first: the closest, and among those
// as close (all the volumes holding the point) the first one inserted.
void MElementBoxTree::_find(double *P, int dim, double tol, bool onlyFirst,
                            std::vector<MElement *> &e) const
{
  e.clear();
  int dmin = (dim < 0) ? 0 : dim, dmax = (dim < 0) ? 3 : dim;
  for(int i = dmin; i <= dmax; i++) {
    int d = onlyFirst ? dmax + dmin - i : i;
    // a point inside the reference element enlarged by tol lies within about
    // 4 tol times the element size of its bounding box (the enlarged reference
    // tetrahedron is the original one scaled by 1 + 4 tol); more for curved
    // elements
    thread_local std::vector<void *> v; // (reused: no allocation per call)
    v.clear();
    BoxTree_SearchAllNear(P, _boxTree[d], 4. * _maxOrder * tol, 0., &v);
    MElement *best = nullptr;
    double bestOff = 0.;
    for(auto it = v.begin(); it != v.end(); ++it) {
      MElement *el = (MElement *)*it;
      double off = offElement(el, P, tol);
      if(off < 0. || (d < 3 && off > 0. && off > tol * el->maxEdge())) continue;
      if(!onlyFirst)
        e.push_back(el);
      else if(off == 0.) { // (a volume, or right on a curve or a surface)
        e.push_back(el);
        return;
      }
      else if(!best || off < bestOff) {
        best = el;
        bestOff = off;
      }
    }
    if(best) {
      e.push_back(best);
      return;
    }
  }
}

// Search with the tolerance tol (Mesh.ToleranceReferenceElement if negative),
// then, if nothing is found and not strict, with the tolerance multiplied by
// 10 until something is found or it reaches _maxTol.
void MElementBoxTree::_find(double *P, int dim, double tol, bool strict,
                            bool onlyFirst, std::vector<MElement *> &e) const
{
  e.clear();
  if(dim > 3) return;
  if(tol < 0) tol = CTX::instance()->mesh.toleranceReferenceElement;
  _find(P, dim, tol, onlyFirst, e);
  if(strict) return;
  while(e.empty() && tol < _maxTol) {
    tol *= 10.;
    _find(P, dim, tol, onlyFirst, e);
  }
}

std::vector<MElement *> MElementBoxTree::findAll(double x, double y, double z,
                                                 int dim, bool strict,
                                                 double tol) const
{
  double P[3] = {x, y, z};
  std::vector<MElement *> e;
  _find(P, dim, tol, strict, false, e);
  return e;
}

MElement *MElementBoxTree::findClosest(double x, double y, double z, int dim,
                                       double distance) const
{
  if(dim < 0 || dim > 3 || distance < 0.) return nullptr;
  double P[3] = {x, y, z};
  std::vector<void *> v;
  BoxTree_SearchAllNear(P, _boxTree[dim], 0., distance, &v);
  MElement *best = nullptr;
  double bestOff = distance;
  for(auto it = v.begin(); it != v.end(); ++it) {
    MElement *e = (MElement *)*it;
    double off = offElement(e, P, 1e-3);
    if(off >= 0. && off <= bestOff && (!best || off < bestOff)) {
      best = e;
      bestOff = off;
    }
  }
  return best;
}

MElement *MElementBoxTree::find(double x, double y, double z, int dim,
                                bool strict, double tol) const
{
  double P[3] = {x, y, z};
  thread_local std::vector<MElement *> e; // (reused: no allocation per call)
  _find(P, dim, tol, strict, true, e);
  return e.empty() ? nullptr : e[0];
}
