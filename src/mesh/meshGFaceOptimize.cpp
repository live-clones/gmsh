// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <cstdint>
#include <cstring>
#include <unordered_map>
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <set>
#include <stack>
#include "GmshConfig.h"
#include "meshGFaceOptimize.h"
#include "meshGFaceDelaunay.h"
#include "qualityMeasures.h"
#include "GFace.h"
#include "GEdge.h"
#include "GVertex.h"
#include "GModel.h"
#include "gmshFace.h"
#include "MVertex.h"
#include "MTriangle.h"
#include "MQuadrangle.h"
#include "MLine.h"
#include "BackgroundMeshTools.h"
#include "Numeric.h"
#include "GmshMessage.h"
#include "Context.h"
#include "OS.h"
#include "SVector3.h"
#include "SPoint2.h"
#include "SPoint3.h"
#include "meshRelocateVertex.h"
#include "Field.h"

#if defined(HAVE_BLOSSOM)
extern "C" struct CCdatagroup;
extern "C" int perfect_match(int ncount, CCdatagroup *dat, int ecount,
                             int **elist, int **elen, char *blo_filename,
                             char *mat_filename, int just_fractional,
                             int no_fractional, int use_all_trees,
                             int partialprice, double *totalzeit);
#endif

RecombineTriangle::RecombineTriangle(const MEdge &me, MElement *_t1,
                                     MElement *_t2, Field *cross_field)
  : t1(_t1), t2(_t2)
{
  n1 = me.getVertex(0);
  n2 = me.getVertex(1);
  n3 = 0;
  n4 = 0;

  if(t1->getVertex(0) != n1 && t1->getVertex(0) != n2)
    n3 = t1->getVertex(0);
  else if(t1->getVertex(1) != n1 && t1->getVertex(1) != n2)
    n3 = t1->getVertex(1);
  else if(t1->getVertex(2) != n1 && t1->getVertex(2) != n2)
    n3 = t1->getVertex(2);

  if(t2->getVertex(0) != n1 && t2->getVertex(0) != n2)
    n4 = t2->getVertex(0);
  else if(t2->getVertex(1) != n1 && t2->getVertex(1) != n2)
    n4 = t2->getVertex(1);
  else if(t2->getVertex(2) != n1 && t2->getVertex(2) != n2)
    n4 = t2->getVertex(2);

  if(!n3) {
    Msg::Warning("Invalid quadrangle in recombination");
    n3 = n1;
  }
  if(!n4) {
    Msg::Warning("Invalid quadrangle in recombination");
    n4 = n2;
  }

  MQuadrangle q(n1, n3, n2, n4);
  angle = q.etaShapeMeasure();

  double const a1 = 180 * angle3Vertices(n1, n4, n2) / M_PI;
  double const a2 = 180 * angle3Vertices(n4, n2, n3) / M_PI;
  double const a3 = 180 * angle3Vertices(n2, n3, n1) / M_PI;
  double const a4 = 180 * angle3Vertices(n3, n1, n4) / M_PI;
  quality = std::abs(90. - a1);
  quality = std::max(std::abs(90. - a2), quality);
  quality = std::max(std::abs(90. - a3), quality);
  quality = std::max(std::abs(90. - a4), quality);

  if(cross_field) {
    SVector3 t1;
    SVector3 t2(me.getVertex(1)->x() - me.getVertex(0)->x(),
                me.getVertex(1)->y() - me.getVertex(0)->y(),
                me.getVertex(1)->z() - me.getVertex(0)->z());
    (*cross_field)(0.5 * (me.getVertex(0)->x() + me.getVertex(1)->x()),
                   0.5 * (me.getVertex(0)->y() + me.getVertex(1)->y()),
                   0.5 * (me.getVertex(0)->z() + me.getVertex(1)->z()), t1,
                   NULL);
    t1.normalize();
    t2.normalize();
    SVector3 n = crossprod(t1, t2);
    double ErrDir = std::min(fabs(dot(t1, t2)), n.norm());
    quality /= ErrDir;
    if(n1->onWhat()->dim() < 2 || n2->onWhat()->dim() < 2) quality /= 10;
  }
}

edge_angle::edge_angle(MVertex *_v1, MVertex *_v2, MElement *t1, MElement *t2)
  : v1(_v1), v2(_v2)
{
  if(!t2)
    angle = 0;
  else {
    double c1[3];
    double c2[3];
    double c3[3];
    {
      MVertex *p1 = t1->getVertex(0);
      MVertex *p2 = t1->getVertex(1);
      MVertex *p3 = t1->getVertex(2);
      double a[3] = {p1->x() - p2->x(), p1->y() - p2->y(), p1->z() - p2->z()};
      double b[3] = {p1->x() - p3->x(), p1->y() - p3->y(), p1->z() - p3->z()};
      c1[2] = a[0] * b[1] - a[1] * b[0];
      c1[1] = -a[0] * b[2] + a[2] * b[0];
      c1[0] = a[1] * b[2] - a[2] * b[1];
    }
    {
      MVertex *p1 = t2->getVertex(0);
      MVertex *p2 = t2->getVertex(1);
      MVertex *p3 = t2->getVertex(2);
      double a[3] = {p1->x() - p2->x(), p1->y() - p2->y(), p1->z() - p2->z()};
      double b[3] = {p1->x() - p3->x(), p1->y() - p3->y(), p1->z() - p3->z()};
      c2[2] = a[0] * b[1] - a[1] * b[0];
      c2[1] = -a[0] * b[2] + a[2] * b[0];
      c2[0] = a[1] * b[2] - a[2] * b[1];
    }
    norme(c1);
    norme(c2);
    prodve(c1, c2, c3);
    double const cosa = prosca(c1, c2);
    double const sina = norme(c3);
    angle = std::atan2(sina, cosa);
  }
}

template <class T>
void buildEdgeToElement(std::vector<T *> &elements, e2t_cont &adj)
{
  for(std::size_t i = 0; i < elements.size(); i++) {
    T *t = elements[i];
    for(int j = 0; j < t->getNumEdges(); j++) {
      MEdge e = t->getEdge(j);
      auto it = adj.find(e);
      if(it == adj.end()) {
        std::pair<MElement *, MElement *> one =
          std::make_pair(t, (MElement *)nullptr);
        adj[e] = one;
      }
      else {
        it->second.second = t;
      }
    }
  }
}

void buildEdgeToElement(GFace *gf, e2t_cont &adj)
{
  adj.clear();
  buildEdgeToElement(gf->triangles, adj);
  buildEdgeToElement(gf->quadrangles, adj);
}

void buildEdgeToTriangle(std::vector<MTriangle *> &tris, e2t_cont &adj)
{
  adj.clear();
  buildEdgeToElement(tris, adj);
}

void buildEdgeToElements(std::vector<MElement *> &tris, e2t_cont &adj)
{
  adj.clear();
  buildEdgeToElement(tris, adj);
}

void buildListOfEdgeAngle(const e2t_cont &adj,
                          std::vector<edge_angle> &edges_detected,
                          std::vector<edge_angle> &edges_lonly)
{
  auto it = adj.begin();
  for(; it != adj.end(); ++it) {
    if(it->second.second)
      edges_detected.push_back(edge_angle(it->first.getVertex(0),
                                          it->first.getVertex(1),
                                          it->second.first, it->second.second));
    else
      edges_lonly.push_back(edge_angle(it->first.getVertex(0),
                                       it->first.getVertex(1), it->second.first,
                                       it->second.second));
  }
  std::sort(edges_detected.begin(), edges_detected.end());
}

static void parametricCoordinates(MElement *t, GFace *gf, double u[4],
                                  double v[4], MVertex *close = nullptr)
{
  for(std::size_t j = 0; j < t->getNumVertices(); j++) {
    MVertex *ver = t->getVertex(j);
    SPoint2 param, dummy;
    if(!close)
      reparamMeshVertexOnFace(ver, gf, param);
    else
      reparamMeshEdgeOnFace(ver, close, gf, param, dummy);
    u[j] = param[0];
    v[j] = param[1];
  }
}

double surfaceFaceUV(MElement *t, GFace *gf, bool maximal = true)
{
  const int N = t->getNumVertices();
  if(N > 4) {
    Msg::Warning("surfaceFaceUV only for first order elements");
    return 0;
  }

  double u[4], v[4];
  parametricCoordinates(t, gf, u, v);
  if(N == 3)
    return 0.5 *
           fabs((u[1] - u[0]) * (v[2] - v[0]) - (u[2] - u[0]) * (v[1] - v[0]));
  else {
    const double a1 =
      0.5 *
        fabs((u[1] - u[0]) * (v[2] - v[0]) - (u[2] - u[0]) * (v[1] - v[0])) +
      0.5 * fabs((u[3] - u[2]) * (v[0] - v[2]) - (u[0] - u[2]) * (v[3] - v[2]));
    const double a2 =
      0.5 *
        fabs((u[2] - u[1]) * (v[3] - v[1]) - (u[3] - u[1]) * (v[2] - v[1])) +
      0.5 * fabs((u[0] - u[3]) * (v[1] - v[3]) - (u[1] - u[3]) * (v[0] - v[3]));
    return maximal ? std::max(a2, a1) : std::min(a2, a1);
  }
}

static int _removeTwoQuadsNodes(GFace *gf)
{
  v2t_cont adj;
  buildVertexToElement(gf->triangles, adj);
  buildVertexToElement(gf->quadrangles, adj);
  auto it = adj.begin();
  std::set<MElement *> touched;
  std::set<MVertex *> vtouched;
  while(it != adj.end()) {
    MVertex *v = it->first;
    if(it->second.size() == 2 && v->onWhat() == gf) {
      MElement *q1 = it->second[0];
      MElement *q2 = it->second[1];
      if(q1->getNumVertices() == 4 && q2->getNumVertices() == 4 &&
         touched.find(q1) == touched.end() &&
         touched.find(q2) == touched.end()) {
        int comm = 0;
        for(int i = 0; i < 4; i++) {
          if(q1->getVertex(i) == v) {
            comm = i;
            break;
          }
        }
        MVertex *v1 = q1->getVertex((comm + 1) % 4);
        MVertex *v2 = q1->getVertex((comm + 2) % 4);
        MVertex *v3 = q1->getVertex((comm + 3) % 4);
        MVertex *v4 = nullptr;
        for(int i = 0; i < 4; i++) {
          if(q2->getVertex(i) != v1 && q2->getVertex(i) != v3 &&
             q2->getVertex(i) != v) {
            v4 = q2->getVertex(i);
            break;
          }
        }
        if(!v4) {
          Msg::Error("Bug in removeTwoQuadsNodes %p,%p,%p", v1, v2, v3);
          q1->writePOS(stdout, true, false, false, false, false, false);
          q2->writePOS(stdout, true, false, false, false, false, false);
          return 0;
        }
        MQuadrangle *q = new MQuadrangle(v1, v2, v3, v4);
        touched.insert(q1);
        touched.insert(q2);
        gf->quadrangles.push_back(q);
        vtouched.insert(v);
      }
    }
    it++;
  }
  std::vector<MQuadrangle *> quadrangles2;
  quadrangles2.reserve(gf->quadrangles.size() - touched.size());
  for(std::size_t i = 0; i < gf->quadrangles.size(); i++) {
    if(touched.find(gf->quadrangles[i]) == touched.end()) {
      quadrangles2.push_back(gf->quadrangles[i]);
    }
    else {
      delete gf->quadrangles[i];
    }
  }
  gf->quadrangles = quadrangles2;

  std::vector<MVertex *> mesh_vertices2;
  mesh_vertices2.reserve(gf->mesh_vertices.size() - vtouched.size());
  for(std::size_t i = 0; i < gf->mesh_vertices.size(); i++) {
    if(vtouched.find(gf->mesh_vertices[i]) == vtouched.end()) {
      mesh_vertices2.push_back(gf->mesh_vertices[i]);
    }
    else {
      delete gf->mesh_vertices[i];
    }
  }
  gf->mesh_vertices = mesh_vertices2;

  return vtouched.size();
}

int removeTwoQuadsNodes(GFace *gf)
{
  int nbRemove = 0;
  while(1) {
    int x = _removeTwoQuadsNodes(gf);
    if(!x) break;
    nbRemove += x;
  }
  Msg::Debug("%i two-quadrangles nodes removed", nbRemove);
  return nbRemove;
}

static bool _tryToCollapseThatVertex2(GFace *gf, std::vector<MElement *> &e1,
                                      std::vector<MElement *> &e2, MElement *q,
                                      MVertex *v1, MVertex *v2)
{
  std::vector<MElement *> e = e1;
  e.insert(e.end(), e2.begin(), e2.end());

  double x1 = v1->x();
  double y1 = v1->y();
  double z1 = v1->z();

  double x2 = v2->x();
  double y2 = v2->y();
  double z2 = v2->z();

  // new position of v1 && v2
  double initialGuess[2] = {0, 0};
  GPoint pp = gf->closestPoint(
    SPoint3(0.5 * (x1 + x2), 0.5 * (y1 + y2), 0.5 * (z1 + z2)), initialGuess);

  double worst_quality_old = 1.0;
  double worst_quality_new = 1.0;

  for(std::size_t j = 0; j < e.size(); ++j) {
    if(e[j] != q) {
      worst_quality_old = std::min(worst_quality_old, e[j]->etaShapeMeasure());
      v1->x() = pp.x();
      v1->y() = pp.y();
      v1->z() = pp.z();
      v2->x() = pp.x();
      v2->y() = pp.y();
      v2->z() = pp.z();
      worst_quality_new = std::min(worst_quality_new, e[j]->etaShapeMeasure());
      v1->x() = x1;
      v1->y() = y1;
      v1->z() = z1;
      v2->x() = x2;
      v2->y() = y2;
      v2->z() = z2;
    }
  }

  if(worst_quality_new > worst_quality_old) {
    v1->x() = pp.x();
    v1->y() = pp.y();
    v1->z() = pp.z();
    for(std::size_t j = 0; j < e.size(); ++j) {
      if(e[j] != q) {
        for(int k = 0; k < 4; k++) {
          if(e[j]->getVertex(k) == v2) { e[j]->setVertex(k, v1); }
        }
      }
    }
    return true;
  }
  return false;
}

// collapse v1 & v2 to their middle and replace into e1 & e2
static bool _tryToCollapseThatVertex(GFace *gf, std::vector<MElement *> &e1,
                                     std::vector<MElement *> &e2, MElement *q,
                                     MVertex *v1, MVertex *v2)
{
  std::vector<MElement *> e = e1;
  e.insert(e.end(), e2.begin(), e2.end());

  double uu1, vv1;
  if(!v1->getParameter(0, uu1)) {
    return _tryToCollapseThatVertex2(gf, e1, e2, q, v1, v2);
  }
  v1->getParameter(1, vv1);
  double x1 = v1->x();
  double y1 = v1->y();
  double z1 = v1->z();

  double uu2, vv2;
  v2->getParameter(0, uu2);
  v2->getParameter(1, vv2);
  double x2 = v2->x();
  double y2 = v2->y();
  double z2 = v2->z();

  // new position of v1 && v2
  GPoint pp = gf->point(0.5 * (uu1 + uu2), 0.5 * (vv1 + vv2));
  double worst_quality_old = 1.0;
  double worst_quality_new = 1.0;
  for(std::size_t j = 0; j < e.size(); ++j) {
    if(e[j] != q) {
      worst_quality_old = std::min(worst_quality_old, e[j]->etaShapeMeasure());
      v1->x() = pp.x();
      v1->y() = pp.y();
      v1->z() = pp.z();
      v1->setParameter(0, pp.u());
      v1->setParameter(1, pp.v());
      v2->x() = pp.x();
      v2->y() = pp.y();
      v2->z() = pp.z();
      v2->setParameter(0, pp.u());
      v2->setParameter(1, pp.v());
      worst_quality_new = std::min(worst_quality_new, e[j]->etaShapeMeasure());
      v1->x() = x1;
      v1->y() = y1;
      v1->z() = z1;
      v1->setParameter(0, uu1);
      v1->setParameter(1, vv1);
      v2->x() = x2;
      v2->y() = y2;
      v2->z() = z2;
      v2->setParameter(0, uu2);
      v1->setParameter(1, vv2);
    }
  }

  if(worst_quality_new > worst_quality_old) {
    v1->x() = pp.x();
    v1->y() = pp.y();
    v1->z() = pp.z();
    v1->setParameter(0, pp.u());
    v1->setParameter(1, pp.v());
    for(std::size_t j = 0; j < e.size(); ++j) {
      if(e[j] != q) {
        for(int k = 0; k < 4; k++) {
          if(e[j]->getVertex(k) == v2) { e[j]->setVertex(k, v1); }
        }
      }
    }
    return true;
  }
  return false;
}

// Squared sine and cosine of the smallest corner angle of the (first order)
// triangle (p0, p1, p2) - the angle whose atan2 the eta shape quality of
// qmTriangle would evaluate. The squared sine numerator |a x b|^2 is the
// same at the three corners (twice the triangle area, squared), so it is
// computed once; and since cos(angle) = c / sqrt(c^2 + sin2) increases with
// the dot product c for a fixed sin2, the smallest angle is simply the
// corner with the largest c. No sqrt, no atan2, and a single cross product;
// ties within round-off pick the first of the tied corners, whose angle is
// then equal to the smallest one up to round-off
static void _minCornerSin2Cos(const double *p0, const double *p1,
                              const double *p2, double &sin2min,
                              double &cosmin)
{
  double e01[3] = {p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2]};
  double e12[3] = {p2[0] - p1[0], p2[1] - p1[1], p2[2] - p1[2]};
  double e20[3] = {p0[0] - p2[0], p0[1] - p2[1], p0[2] - p2[2]};

  double cx = e01[1] * e12[2] - e12[1] * e01[2];
  double cy = -(e01[0] * e12[2] - e12[0] * e01[2]);
  double cz = e01[0] * e12[1] - e12[0] * e01[1];
  sin2min = cx * cx + cy * cy + cz * cz;

  // dot products of the vectors of each corner: at p0, (p1-p0).(p2-p0) =
  // e01.(-e20), and similarly at p1 and p2
  double c0 = -(e01[0] * e20[0] + e01[1] * e20[1] + e01[2] * e20[2]);
  double c1 = -(e01[0] * e12[0] + e01[1] * e12[1] + e01[2] * e12[2]);
  double c2 = -(e12[0] * e20[0] + e12[1] * e20[1] + e12[2] * e20[2]);

  cosmin = c0;
  if(c1 > cosmin) cosmin = c1;
  if(c2 > cosmin) cosmin = c2;
}

// Shape quality of an element for the relocation test. For first order
// triangles the squared sine and the cosine of the smallest corner angle
// are kept instead of the eta quality itself, so that qualities can be
// compared without evaluating eta (no atan2, no sqrt): eta increases with
// the smallest angle, whose cosine is always positive (the angle is at
// most 60 degrees), so the comparison of the squared cosines scaled by the
// squared side norms gives the comparison of the qualities, up to
// round-off. Round-off can only change the result when the two scaled
// cosines are almost equal: unless Mesh.FlatRefine2D = 2 (equivalent but not
// identical meshes), such near-ties are decided by the exact eta of
// etaShapeMeasure, which makes the relocation test take the same decisions
// as when comparing exact eta values everywhere. For other element types the
// exact eta values are compared.
struct elementQuality {
  double s2, c; // valid when isSin2Cos
  double val; // exact eta: always valid when !isSin2Cos, else when hasExact
  bool isSin2Cos, hasExact;
  MElement *e;
  // exact eta, computed on demand: the corners of `e` must then be where the
  // quality was evaluated (the relocation test puts the vertex back for
  // that)
  double exact()
  {
    if(isSin2Cos && !hasExact) {
      val = e->etaShapeMeasure();
      hasExact = true;
    }
    return val;
  }
  // can the scaled squared cosines decide the comparison with `o`? Round-off
  // on x and y is a few ulps, so 1e-13 leaves a wide margin
  bool fastComparable(const elementQuality &o, double &x, double &y) const
  {
    if(!(isSin2Cos && o.isSin2Cos && c > 0 && o.c > 0)) return false;
    x = c * c * (o.s2 + o.c * o.c);
    y = o.c * o.c * (s2 + c * c);
    return std::abs(x - y) > 1e-13 * (x + y);
  }
  // is the quality lower than that of `o`? With exactTies, the corners of
  // both elements must be where their qualities were evaluated
  bool lower(elementQuality &o, bool exactTies)
  {
    double x, y;
    if(fastComparable(o, x, y)) return x > y; // larger: smaller angle
    if(!exactTies) {
      if(isSin2Cos && o.isSin2Cos && c > 0 && o.c > 0) return x > y;
      return approx() < o.approx();
    }
    return exact() < o.exact();
  }
  // eta from the squared sine and cosine (same formula as qmTriangle::eta,
  // on other round-off)
  double approx() const
  {
    if(!isSin2Cos || hasExact) return val;
    double amin = 180 * std::atan2(std::sqrt(s2), c) / M_PI;
    return 1. - std::abs(60. - amin) * (1. / 60.);
  }
};

static bool _sameBits(double a, double b)
{
  return std::memcmp(&a, &b, sizeof(double)) == 0;
}

// Everything needed to test the relocation of a vertex inside its star (the
// elements that surround it), fetched once per vertex: the parametric and
// cartesian coordinates of the corners, which corner is the relocated
// vertex, and the element type. evaluate() computes the total parametric
// area (with the formulas of surfaceFaceUV) and the minimum shape quality
// (ordered like the eta of etaShapeMeasure, up to round-off - see
// elementQuality) of the whole star for a candidate position of the vertex.
struct vertexStar {
  // fixed corners B, C of a first order triangle whose third corner moves;
  // e = C - B is the fixed edge opposite the moved corner
  struct triGeometry {
    double B[3];
    double e[3];
    double e2;
  };
  MElement *const *elements;
  std::size_t n;
  std::vector<double> u, v; // parametric coordinates, 4 corners per element
  std::vector<double> p; // cartesian coordinates, 3 per corner
  std::vector<int> nv; // number of corners of each element
  std::vector<int> iver; // corner index of the relocated vertex
  std::vector<char> isTri; // first order triangle?
  std::vector<triGeometry> tri; // fixed geometry of first order triangles
  bool exactTies; // near-ties of the qualities decided exactly?
  void build(GFace *gf, MVertex *ver, MElement *const *lt, std::size_t nlt,
             const std::vector<std::pair<MVertex *, SPoint2> > *neighbors)
  {
    elements = lt;
    n = nlt;
    // grow only: shrinking would reinitialise the slots when the next star
    // is larger
    if(u.size() < 4 * n) u.resize(4 * n);
    if(v.size() < 4 * n) v.resize(4 * n);
    if(p.size() < 12 * n) p.resize(12 * n);
    if(nv.size() < n) nv.resize(n);
    if(iver.size() < n) iver.resize(n);
    if(isTri.size() < n) isTri.resize(n);
    if(tri.size() < n) tri.resize(n);
    exactTies = (CTX::instance()->mesh.flatRefine2D != 2);
    for(std::size_t i = 0; i < n; i++) {
      MElement *e = lt[i];
      iver[i] = -1; // stays -1 when the vertex is a high order node
      auto addCorner = [&](int j, MVertex *w) {
        if(w == ver) {
          iver[i] = j;
          return;
        }
        // only the (up to 4) corners enter the area formula; higher order
        // elements should not get here (laplaceSmoothing rejects them), and
        // if one does, surface() warns and gives it a zero area, like
        // surfaceFaceUV
        if(j >= 4) return;
        // a corner classified on the surface carries its parametric
        // coordinates, which is what reparamMeshVertexOnFace would return
        double uu, vv;
        GEntity *on = w->onWhat();
        bool haveParam = false;
        if(neighbors && on == gf) {
          for(std::size_t k = 0; k < neighbors->size(); k++) {
            if((*neighbors)[k].first == w) {
              uu = (*neighbors)[k].second.x();
              vv = (*neighbors)[k].second.y();
              haveParam = true;
              break;
            }
          }
        }
        if(!haveParam) {
          if(!(on == gf && w->getParameter(0, uu) &&
               w->getParameter(1, vv))) {
            SPoint2 q;
            reparamMeshVertexOnFace(w, gf, q);
            uu = q.x();
            vv = q.y();
          }
        }
        u[4 * i + j] = uu;
        v[4 * i + j] = vv;
        p[12 * i + 3 * j] = w->x();
        p[12 * i + 3 * j + 1] = w->y();
        p[12 * i + 3 * j + 2] = w->z();
      };
      int type = e->getType();
      int m = (int)e->getNumVertices();
      nv[i] = m;
      isTri[i] = 0;
      if(type == TYPE_TRI && m == 3 && e->getPolynomialOrder() == 1) {
        MTriangle *t = static_cast<MTriangle *>(e);
        isTri[i] = 1;
        for(int j = 0; j < 3; j++) addCorner(j, t->getCorner(j));
      }
      else if(type == TYPE_QUA && m == 4) {
        MQuadrangle *q = static_cast<MQuadrangle *>(e);
        for(int j = 0; j < 4; j++) addCorner(j, q->getCorner(j));
      }
      else {
        for(int j = 0; j < m; j++) addCorner(j, e->getVertex(j));
      }
      if(isTri[i] && iver[i] >= 0 && iver[i] < 3) {
        int k = iver[i];
        const double *pt = &p[12 * i];
        const double *pb, *pc;
        if(k == 0) {
          pb = pt + 3;
          pc = pt + 6;
        }
        else if(k == 1) {
          pb = pt;
          pc = pt + 6;
        }
        else {
          pb = pt;
          pc = pt + 3;
        }
        triGeometry &g = tri[i];
        for(int c = 0; c < 3; c++) {
          g.B[c] = pb[c];
          g.e[c] = pc[c] - pb[c];
        }
        g.e2 = g.e[0] * g.e[0] + g.e[1] * g.e[1] + g.e[2] * g.e[2];
      }
    }
  }
  // area formula of surfaceFaceUV(element, gf, false) on the cached corners
  double surface(std::size_t i) const
  {
    if(nv[i] > 4) {
      Msg::Warning("surfaceFaceUV only for first order elements");
      return 0;
    }
    const double *uu = &u[4 * i], *vv = &v[4 * i];
    if(nv[i] == 3)
      return 0.5 * fabs((uu[1] - uu[0]) * (vv[2] - vv[0]) -
                        (uu[2] - uu[0]) * (vv[1] - vv[0]));
    const double a1 =
      0.5 * fabs((uu[1] - uu[0]) * (vv[2] - vv[0]) -
                 (uu[2] - uu[0]) * (vv[1] - vv[0])) +
      0.5 * fabs((uu[3] - uu[2]) * (vv[0] - vv[2]) -
                 (uu[0] - uu[2]) * (vv[3] - vv[2]));
    const double a2 =
      0.5 * fabs((uu[2] - uu[1]) * (vv[3] - vv[1]) -
                 (uu[3] - uu[1]) * (vv[2] - vv[1])) +
      0.5 * fabs((uu[0] - uu[3]) * (vv[1] - vv[3]) -
                 (uu[1] - uu[3]) * (vv[0] - vv[3]));
    return std::min(a2, a1);
  }
  // total area and minimum quality with the relocated vertex at the
  // parametric position `uvVer` and cartesian position `xyzVer`; for the
  // (rare) elements that are not first order triangles the quality is
  // evaluated on the mesh, so the relocated vertex itself must be at
  // `xyzVer` when calling this. With `oldMinq`, return false early once the
  // running minimum is clearly lower than `oldMinq` or the partial area
  // exceeds `surfaceLimit`; near ties stay for the full scan
  bool evaluate(const SPoint2 &uvVer, const double *xyzVer, double &surface_,
                elementQuality &minq,
                const elementQuality *oldMinq = nullptr,
                double surfaceLimit = std::numeric_limits<double>::infinity())
  {
    surface_ = 0;
    elementQuality q;
    for(std::size_t i = 0; i < n; i++) {
      int k = iver[i];
      q.e = elements[i];
      q.hasExact = false;
      const bool fastTri = isTri[i] && k >= 0 && k < 3;
      if(fastTri) {
        const triGeometry &g = tri[i];
        double b0 = g.B[0] - xyzVer[0];
        double b1 = g.B[1] - xyzVer[1];
        double b2 = g.B[2] - xyzVer[2];
        double t = b0 * g.e[0] + b1 * g.e[1] + b2 * g.e[2];
        double nb = b0 * b0 + b1 * b1 + b2 * b2;
        // |b x (b + e)|^2 = |b|^2 |e|^2 - (b.e)^2
        q.s2 = nb * g.e2 - t * t;
        if(q.s2 < 0) q.s2 = 0; // round-off on degenerate triangles
        // dots x at A, y at B, z at C, in p0, p1, p2 order
        double x = nb + t;
        double y = -t;
        double z = t + g.e2;
        if(k == 0) {
          q.c = x;
          if(y > q.c) q.c = y;
          if(z > q.c) q.c = z;
        }
        else if(k == 1) {
          q.c = y;
          if(x > q.c) q.c = x;
          if(z > q.c) q.c = z;
        }
        else {
          q.c = y;
          if(z > q.c) q.c = z;
          if(x > q.c) q.c = x;
        }
        q.isSin2Cos = true;
      }
      else if(isTri[i]) {
        if(k >= 0 && k < 4) {
          double *pk = &p[12 * i + 3 * k];
          pk[0] = xyzVer[0];
          pk[1] = xyzVer[1];
          pk[2] = xyzVer[2];
        }
        _minCornerSin2Cos(&p[12 * i], &p[12 * i + 3], &p[12 * i + 6], q.s2,
                          q.c);
        q.isSin2Cos = true;
      }
      else {
        q.val = elements[i]->etaShapeMeasure();
        q.isSin2Cos = false;
      }
      bool newMin = (i == 0);
      if(i == 0) {
        minq = q;
        // cap the initial minimum at 1; only relevant for element types
        // whose eta may exceed 1 (the eta of a triangle never does)
        if(!q.isSin2Cos) minq.val = std::min(q.val, 1.0);
      }
      else if(q.lower(minq, exactTies)) {
        minq = q;
        newMin = true;
      }
      if(newMin && oldMinq) {
        double x, y;
        if(minq.fastComparable(*oldMinq, x, y) && x > y) return false;
      }
      if(k >= 0 && k < 4) {
        u[4 * i + k] = uvVer.x();
        v[4 * i + k] = uvVer.y();
      }
      surface_ += surface(i);
      if(oldMinq && surfaceLimit < surface_) return false;
    }
    return true;
  }
};

// mean-plane map of a gmshFace plane, with the arithmetic of gmshFace::point
struct planeProjection {
  double VX[3], VY[3];
  double x, y, z;
  void point(const SPoint2 &uv, double xyz[3]) const
  {
    const double u = uv.x(), v = uv.y();
    xyz[0] = x + VX[0] * u + VY[0] * v;
    xyz[1] = y + VX[1] * u + VY[1] * v;
    xyz[2] = z + VX[2] * u + VY[2] * v;
  }
};

// Move v1 from `before` to `after` if this does not increase the parametric
// surface area of its star and does not decrease the minimum shape quality.
// `surface` and `minq` hold the area and quality at `before`; they are
// updated to the values at `after` when the move is accepted. Return true
// (with v1 left at `after`) if the move was accepted.
static bool _isItAGoodIdeaToMoveThatVertex(GFace *gf, vertexStar &star,
                                           MVertex *v1, const SPoint2 &before,
                                           const SPoint2 &after,
                                           double &surface,
                                           elementQuality &minq,
                                           const planeProjection *plane)
{
  double xyz[3];
  if(plane) {
    plane->point(after, xyz);
  }
  else {
    GPoint gp = gf->point(after);
    if(!gp.succeeded()) return false;
    xyz[0] = gp.x();
    xyz[1] = gp.y();
    xyz[2] = gp.z();
  }
  SPoint3 pbefore(v1->x(), v1->y(), v1->z());

  v1->setParameter(0, after.x());
  v1->setParameter(1, after.y());
  v1->setXYZ(xyz[0], xyz[1], xyz[2]);

  double surface_new;
  elementQuality minq_new;
  const double maxSurface = (1. + 1.e-10) * surface;

  // lower minimum quality than at `before`? With exact near-ties, the exact
  // eta of the minimum at `before` is evaluated with v1 put back there
  auto worse = [&]() {
    double x, y;
    if(!star.exactTies || minq_new.fastComparable(minq, x, y))
      return minq_new.lower(minq, star.exactTies);
    double qnew = minq_new.exact();
    if(minq.isSin2Cos && !minq.hasExact) {
      v1->setXYZ(pbefore.x(), pbefore.y(), pbefore.z());
      minq.exact();
      v1->setXYZ(xyz[0], xyz[1], xyz[2]);
    }
    return qnew < minq.exact();
  };

  if(!star.evaluate(after, xyz, surface_new, minq_new, &minq, maxSurface) ||
     maxSurface < surface_new || worse()) {
    v1->setParameter(0, before.x());
    v1->setParameter(1, before.y());
    v1->setXYZ(pbefore.x(), pbefore.y(), pbefore.z());
    return false;
  }
  surface = surface_new;
  minq = minq_new;
  return true;
}

void getAllBoundaryLayerVertices(GFace *gf, std::set<MVertex *> &vs)
{
  vs.clear();
  BoundaryLayerColumns *_columns = gf->getColumns();
  if(!_columns) return;
  for(auto it = _columns->_data.begin(); it != _columns->_data.end(); it++) {
    BoundaryLayerData &data = it->second;
    for(size_t i = 0; i < data._column.size(); i++) vs.insert(data._column[i]);
  }
}

static bool has_none_of(std::set<MVertex *> const &touched, MVertex *const v1,
                        MVertex *const v2, MVertex *const v3, MVertex *const v4)
{
  return touched.find(v1) == touched.end() &&
         touched.find(v2) == touched.end() &&
         touched.find(v3) == touched.end() && touched.find(v4) == touched.end();
}

static bool are_all_on_surface(MVertex *const v1, MVertex *const v2,
                               MVertex *const v3, MVertex *const v4, GFace *gf)
{
  return v1->onWhat() == gf && v2->onWhat() == gf && v3->onWhat() == gf &&
         v4->onWhat() == gf;
}

template <class InputIterator>
bool are_size_three(InputIterator iterator1, InputIterator iterator2)
{
  return iterator1->second.size() == 3 && iterator2->second.size() == 3;
}

static int _removeDiamonds(GFace *const gf)
{
  v2t_cont adj;
  buildVertexToElement(gf->quadrangles, adj);

  std::vector<MElement *> diamonds;
  std::set<MVertex *> touched;
  std::vector<MVertex *> deleted;

  std::vector<MQuadrangle *> quadrangles2;
  quadrangles2.reserve(gf->quadrangles.size());

  for(std::size_t i = 0; i < gf->triangles.size(); i++) {
    touched.insert(gf->triangles[i]->getVertex(0));
    touched.insert(gf->triangles[i]->getVertex(1));
    touched.insert(gf->triangles[i]->getVertex(2));
  }

  std::set<MVertex *> vs;
  getAllBoundaryLayerVertices(gf, vs);
  touched.insert(vs.begin(), vs.end());

  for(std::size_t i = 0; i < gf->quadrangles.size(); i++) {
    MQuadrangle *const q = gf->quadrangles[i];

    MVertex *const v1 = q->getVertex(0);
    MVertex *const v2 = q->getVertex(1);
    MVertex *const v3 = q->getVertex(2);
    MVertex *const v4 = q->getVertex(3);

    if(has_none_of(touched, v1, v2, v3, v4)) {
      auto it1 = adj.find(v1);
      auto it2 = adj.find(v2);
      auto it3 = adj.find(v3);
      auto it4 = adj.find(v4);

      if(are_all_on_surface(v1, v2, v3, v4, gf) && are_size_three(it1, it3) &&
         _tryToCollapseThatVertex(gf, it1->second, it3->second, q, v1, v3)) {
        touched.insert(v1);
        touched.insert(v2);
        touched.insert(v3);
        touched.insert(v4);

        deleted.push_back(v3);

        diamonds.push_back(q);
      }
      else if(are_all_on_surface(v1, v2, v3, v4, gf) &&
              are_size_three(it2, it4) &&
              _tryToCollapseThatVertex(gf, it2->second, it4->second, q, v2,
                                       v4)) {
        touched.insert(v1);
        touched.insert(v2);
        touched.insert(v3);
        touched.insert(v4);

        deleted.push_back(v4);

        diamonds.push_back(q);
      }
      else {
        quadrangles2.push_back(q);
      }
    }
    else {
      quadrangles2.push_back(q);
    }
  }
  std::sort(deleted.begin(), deleted.end());
  deleted.erase(std::unique(deleted.begin(), deleted.end()), deleted.end());

  gf->quadrangles = quadrangles2;

  std::vector<MVertex *> mesh_vertices2;
  mesh_vertices2.reserve(gf->mesh_vertices.size());

  for(std::size_t i = 0; i < gf->mesh_vertices.size(); i++) {
    if(!std::binary_search(deleted.begin(), deleted.end(),
                           gf->mesh_vertices[i])) {
      mesh_vertices2.push_back(gf->mesh_vertices[i]);
    }
    else {
      delete gf->mesh_vertices[i];
    }
  }
  gf->mesh_vertices = mesh_vertices2;

  std::sort(diamonds.begin(), diamonds.end());

  return std::distance(diamonds.begin(),
                       std::unique(diamonds.begin(), diamonds.end()));
}

int removeDiamonds(GFace *gf)
{
  std::size_t nbRemove = 0;
  while(1) {
    int x = _removeDiamonds(gf);
    if(!x) break;
    nbRemove += x;
  }
  Msg::Debug("%i diamond quads removed", nbRemove);
  return nbRemove;
}

struct p1p2p3 {
  MVertex *p1, *p2;
};

static void _relocate(GFace *gf, MVertex *ver, MElement *const *lt,
                      std::size_t nlt,
                      std::vector<std::pair<MVertex *, SPoint2> > &pts,
                      vertexStar &star, const double *planeMetric,
                      const planeProjection *plane)
{
  if(ver->onWhat() != gf) return;
  MFaceVertex *fv = dynamic_cast<MFaceVertex *>(ver);
  if(fv && fv->bl_data) return;

  double initu, initv;
  ver->getParameter(0, initu);
  ver->getParameter(1, initv);

  // compute the vertices connected to that one. A neighbour classified on
  // the surface has a single parametrization, read once (its second
  // occurrence, on the other edge that joins it to the vertex, is skipped);
  // the other neighbours keep the parameters of their last occurrence
  pts.clear();
  auto addNeighbor = [&](MVertex *e0, MVertex *e1, MVertex *nbr) {
    std::pair<MVertex *, SPoint2> *entry = nullptr;
    for(std::size_t k = 0; k < pts.size(); k++) {
      if(pts[k].first == nbr) {
        entry = &pts[k];
        break;
      }
    }
    GEntity *on = nbr->onWhat();
    if(entry && on == gf) return;
    // a neighbour classified on the surface carries its parametric
    // coordinates, which is what reparamMeshEdgeOnFace would return
    SPoint2 pn;
    double uu, vv;
    if(on == gf && nbr->getParameter(0, uu) && nbr->getParameter(1, vv)) {
      pn = SPoint2(uu, vv);
    }
    else {
      SPoint2 param0, param1;
      reparamMeshEdgeOnFace(e0, e1, gf, param0, param1);
      pn = (e0 == ver) ? param1 : param0;
    }
    if(entry)
      entry->second = pn;
    else
      pts.push_back(std::pair<MVertex *, SPoint2>(nbr, pn));
  };
  for(std::size_t i = 0; i < nlt; i++) {
    // for first order triangles and quadrangles (the only elements that
    // reach this point), edge j connects vertices j and j + 1
    MElement *e = lt[i];
    int type = e->getType();
    if(type == TYPE_TRI) {
      MTriangle *t = static_cast<MTriangle *>(e);
      MVertex *c0 = t->getCorner(0), *c1 = t->getCorner(1),
               *c2 = t->getCorner(2);
      if(c0 == ver) {
        addNeighbor(c0, c1, c1);
        addNeighbor(c2, c0, c2);
      }
      else if(c1 == ver) {
        addNeighbor(c0, c1, c0);
        addNeighbor(c1, c2, c2);
      }
      else if(c2 == ver) {
        addNeighbor(c1, c2, c1);
        addNeighbor(c2, c0, c0);
      }
    }
    else if(type == TYPE_QUA) {
      MQuadrangle *q = static_cast<MQuadrangle *>(e);
      MVertex *cv[4] = {q->getCorner(0), q->getCorner(1), q->getCorner(2),
                        q->getCorner(3)};
      int k = 0;
      while(k < 4 && cv[k] != ver) k++;
      if(k == 4) continue;
      if(k == 0) {
        addNeighbor(cv[0], cv[1], cv[1]);
        addNeighbor(cv[3], cv[0], cv[3]);
      }
      else {
        addNeighbor(cv[k - 1], cv[k], cv[k - 1]);
        addNeighbor(cv[k], cv[(k + 1) % 4], cv[(k + 1) % 4]);
      }
    }
    else {
      int ne = e->getNumEdges();
      for(int j = 0; j < ne; j++) {
        MVertex *e0 = e->getVertex(j);
        MVertex *e1 = e->getVertex(j == ne - 1 ? 0 : j + 1);
        if(e0 == ver)
          addNeighbor(e0, e1, e1);
        else if(e1 == ver)
          addNeighbor(e0, e1, e0);
      }
    }
  }
  // accumulate in increasing vertex number order, so that the target does
  // not depend on the order in which the elements list the neighbours
  std::sort(pts.begin(), pts.end(),
            [](const std::pair<MVertex *, SPoint2> &a,
               const std::pair<MVertex *, SPoint2> &b) {
              return a.first->getNum() < b.first->getNum();
            });

  SPoint2 before(initu, initv);
  double sumx = 0., sumy = 0.;
  double COUNT = 0.0;
  for(auto it = pts.begin(); it != pts.end(); ++it) {
    SPoint2 adj = it->second;
    double dx = adj.x() - before.x(), dy = adj.y() - before.y();
    double n = std::sqrt(dx * dx + dy * dy);
    if(n) {
      double inv_n = 1.0 / n;
      dx *= inv_n;
      dy *= inv_n;
    }
    double metric[3];
    const double *m = planeMetric;
    if(!m) {
      buildMetric(gf, adj, metric);
      m = metric;
    }
    const double F = sqrt(m[0] * dx * dx + 2 * m[1] * dx * dy +
                          m[2] * dy * dy);
    sumx += adj.x() * F;
    sumy += adj.y() * F;
    COUNT += F;
  }
  if(!(COUNT > 0.)) return;
  SPoint2 after(sumx * (1.0 / COUNT), sumy * (1.0 / COUNT));
  // the trial positions only depend on `after` and `before`; when all are
  // bitwise the current position and its projection is the vertex's current
  // position, each accepted move would leave the vertex and the star as they
  // are
  const int MAXITER = 5;
  bool stationary = true;
  double FACTOR = 1.0;
  for(int ITER = 0; ITER < MAXITER; ITER++) {
    SPoint2 trial = after * FACTOR + before * (1. - FACTOR);
    if(!_sameBits(trial.x(), before.x()) ||
       !_sameBits(trial.y(), before.y())) {
      stationary = false;
      break;
    }
    FACTOR /= 1.4;
  }
  if(stationary) {
    if(plane) {
      double xyz[3];
      plane->point(before, xyz);
      if(_sameBits(xyz[0], ver->x()) && _sameBits(xyz[1], ver->y()) &&
         _sameBits(xyz[2], ver->z()))
        return;
    }
    else {
      GPoint gp = gf->point(before);
      if(!gp.succeeded() || (_sameBits(gp.x(), ver->x()) &&
                             _sameBits(gp.y(), ver->y()) &&
                             _sameBits(gp.z(), ver->z())))
        return;
    }
  }
  // surface area and minimum quality of the elements around ver at its
  // current position: they only change when a trial move is accepted, in
  // which case _isItAGoodIdeaToMoveThatVertex updates them
  star.build(gf, ver, lt, nlt, &pts);
  double xyz0[3] = {ver->x(), ver->y(), ver->z()};
  double surface;
  elementQuality minq;
  star.evaluate(before, xyz0, surface, minq);
  FACTOR = 1.0;
  SPoint2 actual = before;
  for(int ITER = 0; ITER < MAXITER; ITER++) {
    SPoint2 trial = after * FACTOR + before * (1. - FACTOR);
    if(_isItAGoodIdeaToMoveThatVertex(gf, star, ver, actual, trial, surface,
                                      minq, plane)) {
      actual = trial;
    }
    FACTOR /= 1.4;
  }
}

void VertexToElementCSR::finalize()
{
  _elements.resize(_pairs.size());
  if(_pairs.empty()) {
    _first.push_back(0);
    return;
  }
  const std::size_t minNum = _minNum;
  const std::size_t range = _maxNum - minNum + 1;
  if(range <= 2 * _pairs.size() + 1024) {
    // the vertex numbers span a compact range (the common case for a freshly
    // generated mesh): distribute the elements with a counting sort, in O(N)
    const std::size_t total = _pairs.size();
    _first.resize(range + 1, 0);
    _vertices.resize(range);
    for(std::size_t i = 0; i < total; i++) {
      const std::size_t k = _pairs[i].num - minNum;
      _first[k + 1]++;
      _vertices[k] = _pairs[i].v;
    }
    for(std::size_t k = 0; k < range; k++) _first[k + 1] += _first[k];
    // scatter backwards so _first[k + 1] becomes the start of bucket k, and
    // the elements of a bucket keep their insertion order
    for(std::size_t i = total; i-- > 0;) {
      const std::size_t k = _pairs[i].num - minNum;
      _elements[--_first[k + 1]] = _pairs[i].el;
    }
    std::size_t kept = 0;
    for(std::size_t k = 0; k < range; k++) {
      const std::size_t beg = _first[k + 1];
      const std::size_t end = (k + 1 < range) ? _first[k + 2] : total;
      if(beg != end) {
        _first[kept] = beg;
        _vertices[kept] = _vertices[k];
        kept++;
      }
    }
    _first[kept++] = total;
    _first.resize(kept);
    _vertices.resize(kept - 1);
  }
  else {
    // sparse vertex numbers: a stable sort keeps, for each vertex, the
    // elements in insertion order
    std::stable_sort(_pairs.begin(), _pairs.end(),
                     [](const Adjacency &a, const Adjacency &b) {
                       return a.num < b.num;
                     });
    for(std::size_t i = 0; i < _pairs.size(); i++) {
      if(i == 0 || _pairs[i].num != _pairs[i - 1].num) {
        _vertices.push_back(_pairs[i].v);
        _first.push_back(i);
      }
      _elements[i] = _pairs[i].el;
    }
    _first.push_back(_pairs.size());
  }
  _pairs.clear();
  _pairs.shrink_to_fit();
}

void laplaceSmoothing(GFace *gf, int niter, bool infinity_norm)
{
  if((gf->triangles.size() > 0 && gf->triangles[0]->getPolynomialOrder() > 1) ||
     (gf->quadrangles.size() > 0 &&
      gf->quadrangles[0]->getPolynomialOrder() > 1)) {
    Msg::Error(
      "Surface mesh smoothing only valid for first order mesh (use the high-"
      "order optimization tools for high-order meshes)");
    return;
  }

  if(!niter) return;

  Msg::Debug("laplacian smoothing ...");

  std::set<MVertex *> vs;
  getAllBoundaryLayerVertices(gf, vs);
  VertexToElementCSR adj;
  adj.add(gf->triangles);
  adj.add(gf->quadrangles);
  adj.finalize();
  std::vector<std::pair<MVertex *, SPoint2> > pts;
  vertexStar star;
  // a plane's first derivative is constant, so one metric serves all
  // vertices and sweeps
  const double *planeMetric = nullptr;
  double planeMetricValue[3];
  planeProjection plane;
  const planeProjection *planePtr = nullptr;
  if(gf->geomType() == GEntity::Plane && adj.numVertices() > 0) {
    double uv0[2] = {0., 0.};
    buildMetric(gf, uv0, planeMetricValue);
    planeMetric = planeMetricValue;
    if(dynamic_cast<gmshFace *>(gf)) {
      gf->getMeanPlaneData(plane.VX, plane.VY, plane.x, plane.y, plane.z);
      planePtr = &plane;
    }
  }
  std::vector<char> skip;
  if(!vs.empty()) {
    skip.resize(adj.numVertices(), 0);
    for(std::size_t j = 0; j < adj.numVertices(); j++)
      if(vs.find(adj.vertex(j)) != vs.end()) skip[j] = 1;
  }
  for(int i = 0; i < niter; i++) {
    for(std::size_t j = 0; j < adj.numVertices(); j++) {
      MVertex *v = adj.vertex(j);
      if(skip.empty() || !skip[j]) {
        _relocate(gf, v, adj.elements(j), adj.numElements(j), pts, star,
                  planeMetric, planePtr);
      }
    }
  }
}

#if defined(HAVE_BLOSSOM)
// The perfect matching of Blossom on a graph of ncount nodes and the ecount
// edges (elist[2i], elist[2i+1]) of lengths elen[i], both from malloc (Blossom
// frees them): the matched edges as (node, node, length), false if it failed
static bool perfectMatching(int ncount, int ecount, int *elist, int *elen,
                            std::vector<std::array<int, 3>> &matched,
                            double *time = nullptr)
{
  double matzeit = 0.0;
  char MATCHFILE[256];
  sprintf(MATCHFILE, ".face.match");
  if(perfect_match(ncount, nullptr, ecount, &elist, &elen, nullptr, MATCHFILE,
                   0, 0, 0, 0, &matzeit)) {
    free(elist);
    return false;
  }
  matched.resize(elist[0]);
  for(int k = 0; k < elist[0]; k++)
    matched[k] = {elist[1 + 3 * k], elist[1 + 3 * k + 1], elist[1 + 3 * k + 2]};
  free(elist);
  if(time) *time = matzeit;
  return true;
}

// Greedy pre-matching: the pairs that are the best of both their
// triangles, good enough and clearly better than their second choices
// are matched first. Blossom matches the triangles left, some possibly
// without any partner left: each one has a copy, matching it at the
// cost of leaving it a triangle, the copies being matched together
// where their triangles are (a perfect matching always exists). Around
// the triangles left alone, the pairs matched first are released and
// matched again by Blossom, in wider and wider zones.
// (the quads of hex-dominant meshes: more hexes; quad surface meshes are
// left to Blossom, the cleanup making fewer triangles of its matching).
// partner[t] receives the pair matching triangle t (-1 if none); false if
// a Blossom call failed
static bool prematchedBlossom(GFace *gf,
                              const std::vector<RecombineTriangle> &pairs,
                              const std::vector<int> &cost,
                              std::map<MElement *, int> &t2n,
                              std::vector<int> &partner)
{
  const std::size_t nt = gf->triangles.size();
  const double minimumEta = 0.7;
  const int margin = 30, alone = 100000;
  const int none = std::numeric_limits<int>::max();
  std::vector<std::vector<std::size_t>> pairsOf(nt);
  for(std::size_t i = 0; i < pairs.size(); ++i) {
    pairsOf[t2n[pairs[i].t1]].push_back(i);
    pairsOf[t2n[pairs[i].t2]].push_back(i);
  }
  partner.assign(nt, -1); // the pair matching each triangle
  {
    std::vector<int> best(nt, -1), bestCost(nt, none), secondCost(nt, none);
    for(std::size_t t = 0; t < nt; ++t)
      for(std::size_t i : pairsOf[t]) {
        if(cost[i] < bestCost[t]) {
          secondCost[t] = bestCost[t];
          bestCost[t] = cost[i];
          best[t] = i;
        }
        else if(cost[i] < secondCost[t])
          secondCost[t] = cost[i];
      }
    for(std::size_t i = 0; i < pairs.size(); ++i) {
      const int n1 = t2n[pairs[i].t1], n2 = t2n[pairs[i].t2];
      if(best[n1] != (int)i || best[n2] != (int)i) continue;
      if(!(pairs[i].angle >= minimumEta)) continue;
      if(secondCost[n1] != none && secondCost[n1] - cost[i] < margin) continue;
      if(secondCost[n2] != none && secondCost[n2] - cost[i] < margin) continue;
      partner[n1] = partner[n2] = i;
    }
  }
  std::size_t nbPrematched = 0;
  for(std::size_t t = 0; t < nt; ++t) nbPrematched += partner[t] >= 0;
  nbPrematched /= 2;

  // matches the triangles whose pairs are not fixed (fixed[t] false)
  std::vector<char> fixed(nt);
  for(std::size_t t = 0; t < nt; ++t) fixed[t] = partner[t] >= 0;
  bool failed = false;
  std::size_t nbBlossom = 0;
  auto blossomMatch = [&]() {
    std::vector<int> local(nt, -1), global;
    for(std::size_t t = 0; t < nt; ++t)
      if(!fixed[t]) {
        local[t] = global.size();
        global.push_back(t);
        partner[t] = -1;
      }
    const int n = global.size();
    if(!n) return;
    std::vector<std::size_t> edges;
    std::unordered_map<std::uint64_t, std::size_t> pairOfNodes;
    for(std::size_t i = 0; i < pairs.size(); ++i) {
      const int l1 = local[t2n[pairs[i].t1]], l2 = local[t2n[pairs[i].t2]];
      if(l1 < 0 || l2 < 0) continue;
      edges.push_back(i);
      pairOfNodes[(std::uint64_t)std::min(l1, l2) << 32 | std::max(l1, l2)] = i;
    }
    const int ecount = n + 2 * edges.size();
    // do not use new[] here, blossom will free them with free()
    int *elist = (int *)malloc(sizeof(int) * 2 * ecount);
    int *elen = (int *)malloc(sizeof(int) * ecount);
    std::size_t CC = 0;
    for(std::size_t i : edges) {
      elist[2 * CC] = local[t2n[pairs[i].t1]];
      elist[2 * CC + 1] = local[t2n[pairs[i].t2]];
      elen[CC++] = cost[i];
    }
    for(std::size_t i : edges) {
      elist[2 * CC] = n + local[t2n[pairs[i].t1]];
      elist[2 * CC + 1] = n + local[t2n[pairs[i].t2]];
      elen[CC++] = 0;
    }
    for(int i = 0; i < n; i++) {
      elist[2 * CC] = i;
      elist[2 * CC + 1] = n + i;
      elen[CC++] = alone;
    }
    ++nbBlossom;
    std::vector<std::array<int, 3>> matched;
    if(!perfectMatching(2 * n, ecount, elist, elen, matched)) {
      failed = true;
      return;
    }
    for(const auto &m : matched) {
      const int i1 = m[0], i2 = m[1];
      if(i1 >= n || i2 >= n) continue;
      auto it = pairOfNodes.find((std::uint64_t)std::min(i1, i2) << 32 |
                                 std::max(i1, i2));
      if(it == pairOfNodes.end()) continue;
      partner[global[i1]] = partner[global[i2]] = it->second;
    }
  };

  blossomMatch();
  auto nbLeftAlone = [&]() {
    std::size_t nb = 0;
    for(std::size_t t = 0; t < nt; ++t)
      nb += partner[t] < 0 && !pairsOf[t].empty();
    return nb;
  };
  std::size_t nbAloneBefore = nbLeftAlone();
  for(int round = 0; round < 3 && !failed && nbAloneBefore; ++round) {
    // the triangles left alone, and the zone around them
    for(std::size_t t = 0; t < nt; ++t) fixed[t] = partner[t] >= 0;
    std::vector<int> depth(nt, -1);
    std::vector<std::size_t> front;
    for(std::size_t t = 0; t < nt; ++t)
      if(partner[t] < 0 && !pairsOf[t].empty()) {
        depth[t] = 0;
        front.push_back(t);
      }
    if(front.empty()) break;
    const int radius = 2 << round;
    for(std::size_t k = 0; k < front.size(); ++k) {
      const std::size_t t = front[k];
      if(depth[t] >= radius) continue;
      for(std::size_t i : pairsOf[t]) {
        const std::size_t u =
          t2n[pairs[i].t1] == (int)t ? t2n[pairs[i].t2] : t2n[pairs[i].t1];
        if(depth[u] >= 0) continue;
        depth[u] = depth[t] + 1;
        front.push_back(u);
      }
    }
    // and the partners of its triangles
    for(std::size_t t : front) {
      fixed[t] = 0;
      if(partner[t] >= 0) {
        fixed[t2n[pairs[partner[t]].t1]] = 0;
        fixed[t2n[pairs[partner[t]].t2]] = 0;
      }
    }
    blossomMatch();
    // (no better in a wider zone either, mostly)
    const std::size_t nbAlone = nbLeftAlone();
    if(nbAlone >= nbAloneBefore) break;
    nbAloneBefore = nbAlone;
  }

  if(failed) return false;
  std::size_t nbAlone = 0;
  for(std::size_t t = 0; t < nt; ++t) nbAlone += partner[t] < 0;
  Msg::Debug("Blossom: %zu of %zu pairs matched first, %zu Blossom "
             "run%s, %zu triangle%s left",
             nbPrematched, nt / 2, nbBlossom, nbBlossom == 1 ? "" : "s",
             nbAlone, nbAlone == 1 ? "" : "s");
  return true;
}
#endif

static void _recombineIntoQuads(GFace *gf, bool blossom, bool cubicGraph = true)
{
  if(gf->triangles.empty()) return;
  if(gf->compound.size()) return;

  std::set<MEdge, MEdgeLessThan> bndedges;
  std::set<MEdge, MEdgeLessThan> embedges;
  {
    std::vector<GEdge *> emb_edges = gf->getEmbeddedEdges();
    for(auto ee : emb_edges)
      for(auto l : ee->lines)
        embedges.insert(MEdge(l->getVertex(0), l->getVertex(1)));

    std::vector<GEdge *> edges = gf->edges();
    for(auto ee : edges)
      for(auto l : ee->lines)
        bndedges.insert(MEdge(l->getVertex(0), l->getVertex(1)));
  }

  e2t_cont adj;
  buildEdgeToElement(gf->triangles, adj);

  FieldManager *fields = gf->model()->getFields();
  Field *cross_field = fields->getDirectionField();
  SVector3 t1;

  std::vector<RecombineTriangle> pairs;

  // (by node number, not by address: the order of these edges in the graph
  // of Blossom decides between matchings of the same cost)
  std::map<MVertex *, std::pair<MElement *, MElement *>, MVertexPtrLessThan>
    makeGraphPeriodic;

  for(auto it = adj.begin(); it != adj.end(); ++it) {
    MEdge ed(it->first.getVertex(0), it->first.getVertex(1));
    if(bndedges.find(ed) == bndedges.end() &&
       embedges.find(ed) == embedges.end() &&
       it->second.second && it->second.first->getNumVertices() == 3 &&
       it->second.second->getNumVertices() == 3) {
      pairs.push_back(RecombineTriangle(it->first, it->second.first,
                                        it->second.second, cross_field));
    }
    else if(embedges.find(ed) == embedges.end() &&
            !it->second.second && it->second.first->getNumVertices() == 3) {
      for(int i = 0; i < 2; i++) {
        MVertex *const v = it->first.getVertex(i);
        auto itv = makeGraphPeriodic.find(v);
        if(itv == makeGraphPeriodic.end()) {
          makeGraphPeriodic[v] =
            std::make_pair(it->second.first, static_cast<MElement *>(nullptr));
        }
        else {
          if(itv->second.first != it->second.first)
            itv->second.second = it->second.first;
          else
            makeGraphPeriodic.erase(itv);
        }
      }
    }
  }

  std::sort(pairs.begin(), pairs.end());
  std::set<MElement *> touched;

  if(blossom) {
#if defined(HAVE_BLOSSOM)
    // the cost of each pair: lower for better quadrangles, higher for those
    // with more than 2 nodes on the boundary
    std::vector<int> cost(pairs.size());
    for(std::size_t i = 0; i < pairs.size(); ++i) {
      cost[i] = (int)1000 * std::exp(-pairs[i].angle);
      int NB = 0;
      if(pairs[i].n1->onWhat()->dim() < 2) NB++;
      if(pairs[i].n2->onWhat()->dim() < 2) NB++;
      if(pairs[i].n3->onWhat()->dim() < 2) NB++;
      if(pairs[i].n4->onWhat()->dim() < 2) NB++;
      if(cost[i] > static_cast<int>(1000 * std::exp(0.1)) && NB > 2) {
        cost[i] = 5000;
      }
      else if(cost[i] >= 1000 && NB > 2) {
        cost[i] = 10000;
      }
    }

    std::map<MElement *, int> t2n;
    for(std::size_t i = 0; i < gf->triangles.size(); ++i)
      t2n[gf->triangles[i]] = i;

    std::size_t rejectedInvertedPairs = 0;
    double minimumRejectedEta = std::numeric_limits<double>::infinity();
    double maximumRejectedEta = -std::numeric_limits<double>::infinity();
    // the quadrangle of two matched triangles (or two other triangles if the
    // other diagonal is an embedded edge)
    auto addMatchedPair = [&](MElement *t1, MElement *t2) {
      MVertex *other = nullptr;
      for(int i = 0; i < 3; i++) {
        if(t1->getVertex(0) != t2->getVertex(i) &&
           t1->getVertex(1) != t2->getVertex(i) &&
           t1->getVertex(2) != t2->getVertex(i)) {
          other = t2->getVertex(i);
          break;
        }
      }
      // two triangles with the same nodes cannot make a quadrangle
      if(!other) return;
      int start = 0;
      for(int i = 0; i < 3; i++) {
        if(t2->getVertex(0) != t1->getVertex(i) &&
           t2->getVertex(1) != t1->getVertex(i) &&
           t2->getVertex(2) != t1->getVertex(i)) {
          start = i;
          break;
        }
      }
      MVertex *vs[4] = {t1->getVertex(start), t1->getVertex((start + 1) % 3),
                        other, t1->getVertex((start + 2) % 3)};
      MEdge e1(vs[0], vs[2]);
      MEdge e2(vs[1], vs[3]);
      if(embedges.find(e1) != embedges.end()) {
        touched.insert(t1);
        touched.insert(t2);
        gf->triangles.push_back(new MTriangle(vs[0], vs[1], vs[2]));
        gf->triangles.push_back(new MTriangle(vs[2], vs[3], vs[0]));
      }
      else if(embedges.find(e2) != embedges.end()) {
        touched.insert(t1);
        touched.insert(t2);
        gf->triangles.push_back(new MTriangle(vs[1], vs[2], vs[3]));
        gf->triangles.push_back(new MTriangle(vs[3], vs[0], vs[1]));
      }
      else {
        // Blossom solves a purely combinatorial perfect matching. On a
        // sharply folded discrete surface it can consequently pair two
        // individually valid triangles into a physically inverted bilinear
        // quadrangle. Keep the original pair in that case.
        MQuadrangle *q = new MQuadrangle(vs[0], vs[1], vs[2], vs[3]);
        const double eta = q->etaShapeMeasure();
        const bool invalid = !std::isfinite(eta) || !(eta > 0.);
        if(invalid) {
          ++rejectedInvertedPairs;
          minimumRejectedEta = std::min(minimumRejectedEta, eta);
          maximumRejectedEta = std::max(maximumRejectedEta, eta);
          delete q;
          return;
        }
        touched.insert(t1);
        touched.insert(t2);
        gf->quadrangles.push_back(q);
      }
    };
    auto reportMatching = [&]() {
      if(rejectedInvertedPairs)
        Msg::Debug("Blossom: kept %zu inverted matched triangle pair%s "
                   "unrecombined (eta range [%g,%g])",
                   rejectedInvertedPairs, rejectedInvertedPairs == 1 ? "" : "s",
                   minimumRejectedEta, maximumRejectedEta);
    };

    if(gf->getMeshingAlgo() == ALGO_2D_PACK_PRLGRMS &&
       CTX::instance()->mesh.hexDominant()) {
      std::vector<int> partner;
      if(!prematchedBlossom(gf, pairs, cost, t2n, partner)) {
        Msg::Warning(
          "Perfect Match failed in quadrangulation, try something else");
        pairs.clear();
        _recombineIntoQuads(gf, false, cubicGraph);
      }
      else {
        for(std::size_t t = 0; t < partner.size(); ++t) {
          const int i = partner[t];
          if(i >= 0 && t2n[pairs[i].t1] == (int)t)
            addMatchedPair(pairs[i].t1, pairs[i].t2);
        }
        reportMatching();
        pairs.clear();
      }
    }
    else {
      int ncount = gf->triangles.size();
      if(ncount % 2 != 0) {
        Msg::Warning("Cannot apply Blossom: odd number of triangles (%d) in "
                     "surface %d",
                     ncount, gf->tag());
      }
      else {
        int ecount = cubicGraph ? (pairs.size() + makeGraphPeriodic.size()) :
                                  pairs.size();
        Msg::Debug("Blossom: %d internal %d closed", (int)pairs.size(),
                   (int)makeGraphPeriodic.size());
        Msg::Debug("Perfect Match Starts %d edges %d nodes", ecount, ncount);
        // do not use new[] here, blossom will free it with free() and not
        // with delete
        int *elist = (int *)malloc(sizeof(int) * 2 * ecount);
        int *elen = (int *)malloc(sizeof(int) * ecount);
        for(std::size_t i = 0; i < pairs.size(); ++i) {
          elist[2 * i] = t2n[pairs[i].t1];
          elist[2 * i + 1] = t2n[pairs[i].t2];
          elen[i] = cost[i];
        }
        if(cubicGraph) {
          auto itv = makeGraphPeriodic.begin();
          std::size_t CC = pairs.size();
          for(; itv != makeGraphPeriodic.end(); ++itv) {
            elist[2 * CC] = t2n[itv->second.first];
            elist[2 * CC + 1] = t2n[itv->second.second];
            elen[CC++] = 100000;
          }
        }
        std::vector<MElement *> n2t(gf->triangles.begin(), gf->triangles.end());

        std::vector<std::array<int, 3>> matched;
        double matzeit = 0.0;
        if(!perfectMatching(ncount, ecount, elist, elen, matched, &matzeit)) {
          Msg::Warning(
            "Perfect Match failed in quadrangulation, try something else");
          pairs.clear();
          _recombineIntoQuads(gf, false, cubicGraph);
        }
        else {
          for(const auto &m : matched) {
            // FIXME: the edges closing the periodic graph (length 100000)
            // match two triangles that stay triangles
            if(m[2] != 100000) addMatchedPair(n2t[m[0]], n2t[m[1]]);
          }
          reportMatching();
          pairs.clear();
          Msg::Debug("Perfect Match Succeeded in Quadrangulation (%g sec)",
                     matzeit);
        }
      }
    }
#else
    Msg::Warning("Gmsh should be compiled with the Blossom IV code and "
                 " CONCORDE in order to allow the Blossom optimization");
#endif
  }

  // simple greedy recombination
  auto itp = pairs.begin();
  while(itp != pairs.end()) {
    if(itp->angle < gf->meshAttributes.recombineAngle) {
      MElement *t1 = itp->t1;
      MElement *t2 = itp->t2;
      if(touched.find(t1) == touched.end() &&
         touched.find(t2) == touched.end()) {
        int orientation = 0;
        for(int i = 0; i < 3; i++) {
          if(t1->getVertex(i) == itp->n1) {
            if(t1->getVertex((i + 1) % 3) == itp->n2)
              orientation = 1;
            else
              orientation = -1;
            break;
          }
        }
        MQuadrangle *quadrangle = new MQuadrangle(
          itp->n1, orientation < 0 ? itp->n3 : itp->n4, itp->n2,
          orientation < 0 ? itp->n4 : itp->n3);
        const double eta = quadrangle->etaShapeMeasure();
        if(std::isfinite(eta) && eta > 0.) {
          touched.insert(t1);
          touched.insert(t2);
          gf->quadrangles.push_back(quadrangle);
        }
        else {
          delete quadrangle;
        }
      }
    }
    ++itp;
  }

  std::vector<MTriangle *> triangles2;
  triangles2.reserve(gf->triangles.size());
  for(std::size_t i = 0; i < gf->triangles.size(); i++) {
    if(touched.find(gf->triangles[i]) == touched.end()) {
      triangles2.push_back(gf->triangles[i]);
    }
    else {
      delete gf->triangles[i];
    }
  }
  gf->triangles = triangles2;
}

static double printStats(GFace *gf, const char *message)
{
  int nbBad = 0;
  int nbInv = 0;
  double Qav = 0;
  double Qmin = 1;
  for(std::size_t i = 0; i < gf->quadrangles.size(); i++) {
    double Q = gf->quadrangles[i]->etaShapeMeasure();
    if(Q <= 0.0) nbInv++;
    if(Q <= 0.1) nbBad++;
    Qav += Q;
    Qmin = std::min(Q, Qmin);
  }
  Msg::Info(
    "%s: %d quads, %d triangles, %d invalid quads, %d quads with Q < 0.1, "
    "avg Q = %g, min Q = %g",
    message, gf->quadrangles.size(), gf->triangles.size(), nbInv, nbBad,
    Qav / std::max((int)gf->quadrangles.size(), 1), Qmin);
  return Qmin;
}

// The topological optimization routines remove nodes of gf, which assumes a
// complete mesh topology: in multi-surface STL files read without
// CreateTopology or ReclassifySurfaces, elements of a surface can have nodes
// owned by an adjacent surface, and removing them leaves an invalid mesh (and
// crashes). The elements of gf must thus only use nodes of gf or of curves and
// points, and the other surfaces must not use nodes of gf - which can only be
// looked at when no other thread is meshing them (parallel Mesh2D), where gf
// was just remeshed and its nodes are new to the other surfaces anyway
static bool _isFaceOkForTopologicalOpti(GFace *gf)
{
  for(std::size_t j = 0; j < gf->getNumMeshElements(); j++) {
    MElement *e = gf->getMeshElement(j);
    for(std::size_t k = 0; k < e->getNumVertices(); k++) {
      GEntity *ge = e->getVertex(k)->onWhat();
      if(!ge) return false;
      if(ge->dim() == 2 && ge != gf) return false;
    }
  }
  return true;
}

static bool _isModelOkForTopologicalOpti(GFace *gf)
{
  if(!_isFaceOkForTopologicalOpti(gf)) return false;
  if(Msg::GetNumThreads() > 1) return true;
  GModel *m = gf->model();
  for(auto it = m->firstFace(); it != m->lastFace(); it++)
    if(*it != gf && !_isFaceOkForTopologicalOpti(*it)) return false;
  return true;
}

void recombineIntoQuads(GFace *gf, bool blossom, int topologicalOptiPasses,
                        bool nodeRepositioning, double minqual)
{
  double t1 = Cpu(), w1 = TimeOfDay();

  bool haveParam = (gf->geomType() != GEntity::DiscreteSurface);
  bool debug = (Msg::GetVerbosity() == 99);
  // (the debug files hold the whole model, which the other threads are
  // meshing when surfaces are meshed in parallel)
  if(debug && Msg::GetNumThreads() > 1) {
    Msg::Debug("Recombination debug files of surface %d not written while "
               "surfaces are meshed in parallel (Mesh.MaxNumThreads2D 1 "
               "writes them)", gf->tag());
    debug = false;
  }

  if(debug) gf->model()->writeMSH("recombine_0before.msh");

  _recombineIntoQuads(gf, blossom, true);

  if(debug) gf->model()->writeMSH("recombine_1raw.msh");

  if(haveParam && nodeRepositioning) {
    RelocateVertices(gf, CTX::instance()->mesh.nbSmoothing);
    if(debug) gf->model()->writeMSH("recombine_2smoothed.msh");
  }

// FIXME: not thread-safe
#pragma omp critical(recombineIntoQuads)
  {
    if(topologicalOptiPasses > 0) {
      if(!_isModelOkForTopologicalOpti(gf)) {
        Msg::Info(
          "Skipping topological optimization - mesh topology is not complete");
      }
      else {
        int iter = 0, nbTwoQuadNodes = 1, nbDiamonds = 1;
        while(nbTwoQuadNodes || nbDiamonds) {
          Msg::Debug("Topological optimization of quad mesh: pass %d", iter);
          nbTwoQuadNodes = removeTwoQuadsNodes(gf);
          // removeDiamonds uses the parametrization or searches for closest
          // point
          nbDiamonds = haveParam ? removeDiamonds(gf) : 0;
          if(haveParam && nodeRepositioning)
            RelocateVertices(gf, CTX::instance()->mesh.nbSmoothing);
          iter++;
          if(iter > topologicalOptiPasses) break;
        }
        if(debug) gf->model()->writeMSH("recombine_3topo.msh");
      }
    }
  }

  // re-split bad quads into triangles
  if(minqual > 0) quadsToTriangles(gf, minqual);

  if(debug) gf->model()->writeMSH("recombine_4quality.msh");

  if(haveParam && nodeRepositioning)
    RelocateVertices(gf, CTX::instance()->mesh.nbSmoothing);

  double t2 = Cpu(), w2 = TimeOfDay();

  char name[256];
  sprintf(name, "%s recombination completed (Wall %gs, CPU %gs)",
          blossom ? "Blossom" : "Simple", w2 - w1, t2 - t1);
  printStats(gf, name);
  if(debug) gf->model()->writeMSH("recombine_5final.msh");
}

void quadsToTriangles(GFace *gf, double minqual)
{
  std::vector<MQuadrangle *> qds;
  std::map<MElement *, std::pair<MElement *, MElement *>> change;
  for(std::size_t i = 0; i < gf->quadrangles.size(); i++) {
    MQuadrangle *q = gf->quadrangles[i];
    if(q->etaShapeMeasure() < minqual + 1e-12) {
      MTriangle *t11 =
        new MTriangle(q->getVertex(0), q->getVertex(1), q->getVertex(2));
      MTriangle *t12 =
        new MTriangle(q->getVertex(2), q->getVertex(3), q->getVertex(0));
      MTriangle *t21 =
        new MTriangle(q->getVertex(1), q->getVertex(2), q->getVertex(3));
      MTriangle *t22 =
        new MTriangle(q->getVertex(3), q->getVertex(0), q->getVertex(1));
      double qual1 =
        std::min(t11->gammaShapeMeasure(), t12->gammaShapeMeasure());
      double qual2 =
        std::min(t21->gammaShapeMeasure(), t22->gammaShapeMeasure());
      double ori2 = dot(t21->getFace(0).normal(), t22->getFace(0).normal());
      // choose (t11, t12) if it leads to the best quality OR if choosing (t21,
      // t22) would revert the orientation (which can happen if q is not convex)
      if(qual1 > qual2 || ori2 < 0) {
        gf->triangles.push_back(t11);
        gf->triangles.push_back(t12);
        change[q] = std::make_pair(t11, t12);
        delete t21;
        delete t22;
      }
      else {
        gf->triangles.push_back(t21);
        gf->triangles.push_back(t22);
        change[q] = std::make_pair(t21, t22);
        delete t11;
        delete t12;
      }
      delete q;
    }
    else {
      qds.push_back(q);
    }
  }
  gf->quadrangles = qds;

  BoundaryLayerColumns *_columns = gf->getColumns();
  if(!_columns) return;

  // Update the data struture for boundary layers
  // WARNING: First quad element is replaced by one of the two triangles,
  // without taking care of if it is the truly the first one or not.

  blElemColumns newElemColumns;

  for(auto it = _columns->_elemColumns.begin();
      it != _columns->_elemColumns.end(); it++) {
    MElement *firstEl = it->first;
    auto it2 = change.find(firstEl);
    if(it2 != change.end()) firstEl = it2->second.first;
    // it2->second.first may be the one that touch boundary or not...

    std::vector<MElement *> &newColumn = newElemColumns[firstEl];
    std::vector<MElement *> &oldColumn = it->second;

    for(std::size_t i = 0; i < oldColumn.size(); i++) {
      MElement *oldEl = oldColumn[i];
      it2 = change.find(oldEl);
      if(it2 == change.end()) {
        newColumn.push_back(oldEl);
        _columns->_toFirst[oldEl] = firstEl;
      }
      else {
        newColumn.push_back(it2->second.first);
        newColumn.push_back(it2->second.second);
        _columns->_toFirst.erase(oldEl);
        _columns->_toFirst[it2->second.first] = firstEl;
        _columns->_toFirst[it2->second.second] = firstEl;
      }
    }
  }
  _columns->_elemColumns = newElemColumns;
}

void splitElementsInBoundaryLayerIfNeeded(GFace *gf)
{
  if(!CTX::instance()->mesh.recombineAll && !gf->meshAttributes.recombine) {
    int numSplit = 0;
    int numNoSplit = 0;
    FieldManager *fields = gf->model()->getFields();
    int n = fields->getNumBoundaryLayerFields();
    for(int i = 0; i < n; ++i) {
      Field *bl_field = fields->get(fields->getBoundaryLayerField(i));
      if(!bl_field) continue;
      BoundaryLayerField *blf = dynamic_cast<BoundaryLayerField *>(bl_field);
      if(!blf) continue;
      if(blf->iRecombine)
        ++numNoSplit;
      else
        ++numSplit;
    }

    if(numSplit > 0 && numNoSplit > 0)
      Msg::Warning("Cannot generate simplicial and non-simplicial boundary "
                   "layers together. Keeping them non-simplicial...");
    if(numNoSplit == 0 && numSplit > 0) quadsToTriangles(gf, 10000);
  }
}

void computeElementShapes(GFace *gf, double &worst, double &avg,
                                 double &best, int &nT, int &greaterThan)
{
  worst = 1.e22;
  avg = 0.0;
  best = 0.0;
  nT = 0;
  greaterThan = 0;
  for(std::size_t i = 0; i < gf->triangles.size(); i++) {
    MTriangle *t = gf->triangles[i];
    const MVertex *v0 = t->getCorner(0), *v1 = t->getCorner(1),
                  *v2 = t->getCorner(2);
    // Same quantity as qmTriangle::gamma (2 * inradius / circumradius), in
    // the algebraically equivalent form 4 |u x v|^2 / (a b c (a + b + c)):
    // one cross product and three square roots instead of three vector
    // normalizations plus three cross-product norms. Values agree to
    // roundoff (max observed difference ~1e-14).
    const double x0 = v0->x(), y0 = v0->y(), z0 = v0->z();
    const double x1 = v1->x(), y1 = v1->y(), z1 = v1->z();
    const double x2 = v2->x(), y2 = v2->y(), z2 = v2->z();
    const double u1x = x1 - x0, u1y = y1 - y0, u1z = z1 - z0;
    const double u2x = x2 - x0, u2y = y2 - y0, u2z = z2 - z0;
    const double u3x = x2 - x1, u3y = y2 - y1, u3z = z2 - z1;
    const double cx = u1y * u2z - u1z * u2y, cy = u1z * u2x - u1x * u2z,
                 cz = u1x * u2y - u1y * u2x;
    const double c2 = cx * cx + cy * cy + cz * cz;
    const double la = std::sqrt(u1x * u1x + u1y * u1y + u1z * u1z);
    const double lb = std::sqrt(u2x * u2x + u2y * u2y + u2z * u2z);
    const double lc = std::sqrt(u3x * u3x + u3y * u3y + u3z * u3z);
    const double den = la * lb * lc * (la + lb + lc);
    const double q = (den > 0.) ? 4. * c2 / den : 0.;
    if(q > .9) greaterThan++;
    avg += q;
    worst = std::min(worst, q);
    best = std::max(best, q);
    nT++;
  }
  if(nT) avg /= nT;
}
