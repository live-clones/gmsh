// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <algorithm>
#include <vector>
#include "GmshConfig.h"
#include "GmshMessage.h"
#include "discreteEdge.h"
#include "discreteFace.h"
#include "SVector3.h"
#include "MLine.h"
#include "MEdge.h"
#include "GModelIO_GEO.h"
#include "Geo.h"
#include "Context.h"

#if defined(HAVE_MESH)
#include "meshGEdge.h"
#include "GmshDefines.h"
#endif

discreteEdge::discreteEdge(GModel *model, int num, GVertex *_v0, GVertex *_v1,
                           bool geo)
  : GEdge(model, num, _v0, _v1)
{
  if(!geo) return;
  bool ok;
  Curve *c = CreateCurve(num, MSH_SEGM_DISCRETE, 0, nullptr, nullptr, -1, -1,
                         0., 1., ok);
  Tree_Add(model->getGEOInternals()->Curves, &c);
  CreateReversedCurve(c);
}

discreteEdge::discreteEdge(GModel *model, int num, bool geo)
  : GEdge(model, num)
{
  if(!geo) return;
  bool ok;
  Curve *c = CreateCurve(num, MSH_SEGM_DISCRETE, 0, nullptr, nullptr, -1, -1,
                         0., 1., ok);
  Tree_Add(model->getGEOInternals()->Curves, &c);
  CreateReversedCurve(c);
}

discreteEdge::discreteEdge(GModel *model) : GEdge(model, 0)
{
  // used for temporary discrete edges, that should not lead to the creation of
  // the corresponding entity in GEO internals
}

bool discreteEdge::_getLocalParameter(const double &t, int &iLine,
                                      double &tLoc) const
{
  for(iLine = 0; iLine < (int)_discretization.size() - 1; iLine++) {
    double tmin = _pars[iLine];
    double tmax = _pars[iLine + 1];
    if(t >= tmin && t <= tmax) {
      tLoc = (t - tmin) / (tmax - tmin);
      return true;
    }
  }
  return false;
}

bool discreteEdge::_onExactCurve(int i, double tLoc, SPoint3 &x,
                                 SVector3 *der, SVector3 *der2,
                                 double *curvature) const
{
  if(!_exact) return false;
  const SPoint3 &a = _discretization[i], &b = _discretization[i + 1];
  const SVector3 chord(a, b);
  const double l = chord.norm();
  if(!(l > 0.)) return false;
  const SVector3 t = chord * (1. / l);
  SVector3 tangent, k;
  if(!_exact(a + (b - a) * tLoc, t, x, tangent, k)) return false;
  // (x' = lambda tangent, the plane moving by l along t: x' . t = l; and
  // tangent' = lambda k)
  const double c = dot(tangent, t);
  if(!(c > 0.)) return false;
  const double lambda = l / c;
  if(der) *der = tangent * lambda;
  if(der2) *der2 = (k - tangent * (dot(k, t) / c)) * (lambda * lambda);
  if(curvature) *curvature = k.norm();
  return true;
}

GPoint discreteEdge::point(double par) const
{
  double tLoc;
  int iEdge;

  if(!_getLocalParameter(par, iEdge, tLoc)) return GPoint();

  SPoint3 x;
  if(_onExactCurve(iEdge, tLoc, x))
    return GPoint(x.x(), x.y(), x.z(), this, par);

  SPoint3 vB = _discretization[iEdge];
  SPoint3 vE = _discretization[iEdge + 1];

  // linear Lagrange mesh
  SPoint3 v = vB + (vE - vB) * tLoc;
  return GPoint(v.x(), v.y(), v.z(), this, par);
}

SVector3 discreteEdge::firstDer(double par) const
{
  double tLoc;
  int iEdge;

  if(!_getLocalParameter(par, iEdge, tLoc)) return SVector3();

  SPoint3 x;
  SVector3 exact;
  if(_onExactCurve(iEdge, tLoc, x, &exact)) return exact;

  SPoint3 vB = _discretization[iEdge];
  SPoint3 vE = _discretization[iEdge + 1];

  double dx, dy, dz;
  dx = (vE.x() - vB.x());
  dy = (vE.y() - vB.y());
  dz = (vE.z() - vB.z());

  SVector3 der(dx, dy, dz);
  return der;
}

SVector3 discreteEdge::secondDer(double par) const
{
  double tLoc;
  int iEdge;
  SPoint3 x;
  SVector3 der2;
  if(_getLocalParameter(par, iEdge, tLoc) &&
     _onExactCurve(iEdge, tLoc, x, nullptr, &der2))
    return der2;
  return GEdge::secondDer(par);
}

void discreteEdge::setReparamOnFace(const GFace *face,
                                    const std::vector<SPoint2> &uv,
                                    const std::vector<SPoint2> &otherSide)
{
  if(uv.size() != _discretization.size() ||
     (!otherSide.empty() && otherSide.size() != _discretization.size())) {
    Msg::Error("Wrong number of parameters of curve %d on surface %d", tag(),
               face->tag());
    return;
  }
  _onFace[0][face] = uv;
  if(otherSide.empty())
    _onFace[1].erase(face);
  else
    _onFace[1][face] = otherSide;
}

SPoint2 discreteEdge::reparamOnFace(const GFace *face, double epar,
                                    int dir) const
{
  // as OpenCASCADE: dir 1 for one side of a seam, any other for the other
  const int side = (dir != 1 && isSeam(face)) ? 1 : 0;
  auto it = _onFace[side].find(face);
  if(it != _onFace[side].end()) {
    const std::vector<SPoint2> &uv = it->second;
    double tLoc;
    int i;
    if(!_getLocalParameter(epar, i, tLoc))
      return epar <= 0. ? uv.front() : uv.back();
    const SPoint2 p = uv[i] + (uv[i + 1] - uv[i]) * tLoc;
    // (those of the point of the exact curve on the exact surface)
    const discreteFace *df = dynamic_cast<const discreteFace *>(face);
    SPoint3 x;
    SPoint2 exact;
    if(df && _onExactCurve(i, tLoc, x) && df->exactParameters(x, p, exact))
      return exact;
    return p;
  }
  GPoint p = point(epar);
  double guess[2];
  GPoint ps = face->closestPoint(SPoint3(p.x(), p.y(), p.z()), guess);
  return SPoint2(ps.u(), ps.v());
}

int discreteEdge::minimumMeshSegments() const
{
  // a straight discretization: as a line
  bool straight = _discretization.size() >= 2;
  if(straight) {
    const SPoint3 &a = _discretization.front(), &b = _discretization.back();
    const SVector3 ab(a, b);
    const double l = ab.norm();
    for(std::size_t i = 1; i + 1 < _discretization.size() && straight; i++) {
      const SVector3 ap(a, _discretization[i]);
      if(l == 0. || crossprod(ab, ap).norm() > 1.e-10 * l * l) straight = false;
    }
  }
  if(straight)
    return std::max(CTX::instance()->mesh.minLineNodes - 1,
                    meshAttributes.minimumMeshSegments);
  return std::max(CTX::instance()->mesh.minCurveNodes,
                  meshAttributes.minimumMeshSegments);
}

double discreteEdge::curvature(double par) const
{
  double tLoc;
  int iEdge;
  SPoint3 x;
  double exact;
  if(_getLocalParameter(par, iEdge, tLoc) &&
     _onExactCurve(iEdge, tLoc, x, nullptr, nullptr, &exact))
    return exact;

  if(_discretization.size() <= 3)
    return 0.0; // no clue on how to compute curvature with so few data...

  if(!_getLocalParameter(par, iEdge, tLoc)) return 0.0;

  // Take 3 points x y z : radius of curvature is equal to  |x-y| |x-z| |z-y| /
  // area (x,y,z)

  int iEdgePlus = iEdge + 1, iEdgeMinus = iEdge - 1;

  if(iEdge == 0) {
    iEdge++;
    iEdgePlus++;
    iEdgeMinus++;
    if(periodic(0)) { iEdgeMinus = _discretization.size() - 2; }
  }
  else if(iEdge == (int)(_discretization.size() - 2)) {
    iEdge--;
    iEdgePlus--;
    iEdgeMinus--;
    if(periodic(0)) { iEdgePlus = 0; }
  }

  SPoint3 a =
    (_discretization[iEdgeMinus] + _discretization[iEdgeMinus + 1]) * .5;
  SPoint3 b = (_discretization[iEdge] + _discretization[iEdge + 1]) * .5;
  SPoint3 c =
    (_discretization[iEdgePlus] + _discretization[iEdgePlus + 1]) * .5;

  double A = b.distance(c);
  double B = c.distance(a);
  double C = a.distance(b);

  // radius of the circumcircle ...
  // Heron's formula for the area of a triangle
  double R =
    A * B * C / sqrt((A + B + C) * (-A + B + C) * (A - B + C) * (A + B - C));

  return R = 0.0 ? 1.E22 : 1. / R;
}

SBoundingBox3d discreteEdge::bounds(bool fast)
{
  if(_discretization.empty()) return GEdge::bounds(fast);
  SBoundingBox3d bbox;
  for(auto &p : _discretization) bbox += p;
  return bbox;
}

Range<double> discreteEdge::parBounds(int i) const
{
  return Range<double>(0, (double)(_discretization.size() - 1));
}

int discreteEdge::createGeometry()
{
  CTX::instance()->geomChanged();
  if(lines.empty()) return 0;
  // (its lines are now the input of its geometry, not a mesh of it: they are
  // meshed again, see GModel::getMeshStatus)
  meshStatistics.status = GEdge::PENDING;

  if(!_discretization.empty()) return 0;

  bool sorted = true;

  std::vector<MVertex *> vertices;
  vertices.push_back(lines[0]->getVertex(0));
  for(std::size_t i = 0; i < lines.size(); i++) {
    if(lines[i]->getVertex(0) == vertices.back()) {
      vertices.push_back(lines[i]->getVertex(1));
    }
    else {
      sorted = false;
      break;
    }
  }

  if(!sorted) {
    Msg::Debug("Sorting nodes in discrete curve %d", tag());
    std::vector<MEdge> allEdges;
    for(std::size_t i = 0; i < lines.size(); i++) {
      allEdges.push_back(MEdge(lines[i]->getVertex(0), lines[i]->getVertex(1)));
    }
    std::vector<std::vector<MVertex *>> vs;
    SortEdgeConsecutive(allEdges, vs);
    if(vs.size() == 1) { vertices = vs[0]; }
    else {
      Msg::Error("Discrete curve %d has wrong topology", tag());
      return 1;
    }
  }

  GVertex *g0 = dynamic_cast<GVertex *>(vertices.front()->onWhat());
  GVertex *g1 = dynamic_cast<GVertex *>(vertices.back()->onWhat());

  if(g0) { setBeginVertex(g0); }
  else if(g1 && g1->xyz().distance(vertices.front()->point()) < 1e-14) {
    setBeginVertex(g1);
  }

  if(g1) { setEndVertex(g1); }
  else if(g0 && g0->xyz().distance(vertices.back()->point()) < 1e-14) {
    setEndVertex(g0);
  }

  if(!getBeginVertex() || !getEndVertex()) {
    Msg::Warning("Discrete curve %d has no begin or end point", tag());
    return 1;
  }

  for(std::size_t i = 0; i < vertices.size(); i++) {
    _discretization.push_back(
      SPoint3(vertices[i]->x(), vertices[i]->y(), vertices[i]->z()));
    _pars.push_back((double)i);
  }

  return 0;
}

void discreteEdge::mesh(bool verbose)
{
#if defined(HAVE_MESH)
  if(_discretization.empty()) return;
  GEdge::mesh(verbose);
#endif
}

bool discreteEdge::writeParametrization(FILE *fp, bool binary)
{
  std::size_t N = _discretization.size();
  if(N != _pars.size()) {
    Msg::Error("Wrong number of parameters in STL mesh of curve %d", tag());
    return false;
  }
  if(binary) {
    fwrite(&N, sizeof(std::size_t), 1, fp);
    std::vector<double> d(4 * N);
    for(std::size_t i = 0; i < N; i++) {
      d[4 * i + 0] = _discretization[i].x();
      d[4 * i + 1] = _discretization[i].y();
      d[4 * i + 2] = _discretization[i].z();
      d[4 * i + 3] = _pars[i];
    }
    fwrite(&d[0], sizeof(double), 4 * N, fp);
  }
  else {
    fprintf(fp, "%zu\n", N);
    for(std::size_t i = 0; i < N; i++) {
      fprintf(fp, "%.16g %.16g %.16g %.16g\n", _discretization[i].x(),
              _discretization[i].y(), _discretization[i].z(), _pars[i]);
    }
  }
  return true;
}

bool discreteEdge::readParametrization(FILE *fp, bool binary)
{
  std::size_t N;
  if(binary) {
    if(fread(&N, sizeof(std::size_t), 1, fp) != 1) { return false; }
  }
  else {
    if(fscanf(fp, "%zu", &N) != 1) { return false; }
  }
  _pars.resize(N);
  _discretization.resize(N);

  std::vector<double> d(4 * N);
  if(binary) {
    if(fread(&d[0], sizeof(double), 4 * N, fp) != 4 * N) { return false; }
  }
  else {
    for(std::size_t i = 0; i < N; i++) {
      if(fscanf(fp, "%lf %lf %lf %lf", &d[4 * i + 0], &d[4 * i + 1],
                &d[4 * i + 2], &d[4 * i + 3]) != 4) {
        return false;
      }
    }
  }

  for(std::size_t i = 0; i < N; i++) {
    _discretization[i] = SPoint3(d[4 * i + 0], d[4 * i + 1], d[4 * i + 2]);
    _pars[i] = d[4 * i + 3];
  }
  return true;
}
