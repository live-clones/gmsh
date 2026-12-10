// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include "MTHexahedron.h"
#include "BasisFactory.h"
#include "GaussIntegration.h"
#include "ElementType.h"
#include "GmshMessage.h"

MTHexahedron::MTHexahedron(const std::vector<MVertex *> &v, int type,
                           std::size_t num, int part)
  : MHexahedron(v, num, part), _class(THex::getClass(type))
{
  if(!_class) {
    Msg::Error("MTHexahedron: type %d is not a THex", type);
    _class = THex::getClass(MSH_THEX_F1_1);
  }
}

MHexahedron MTHexahedron::getHexahedron() const
{
  return MHexahedron(_v[0], _v[1], _v[2], _v[3], _v[4], _v[5], _v[6], _v[7],
                     getNum(), getPartition());
}

void MTHexahedron::getEdgeRep(bool curved, int num, double *x, double *y,
                              double *z, SVector3 *n)
{
  if(num < 12)
    MHexahedron::getEdgeRep(curved, num, x, y, z, n);
  else
    _getEdgeRep(_v[_class->edges[num][0]], _v[_class->edges[num][1]], x, y, z,
                n);
}

MFace MTHexahedron::getFace(int num) const
{
  const int *f = _class->faces[num];
  return MFace(_v[f[0]], _v[f[1]], _v[f[2]], f[3] < 0 ? nullptr : _v[f[3]]);
}

int MTHexahedron::getFaceCorners(int num, MVertex *v[4]) const
{
  const int *f = _class->faces[num];
  const int n = (f[3] < 0) ? 3 : 4;
  for(int i = 0; i < n; i++) v[i] = _v[f[i]];
  return n;
}

bool MTHexahedron::getFaceInfo(const MFace &face, int &ithFace, int &sign,
                               int &rot) const
{
  for(ithFace = 0; ithFace < _class->numFaces; ithFace++) {
    if(_getFaceInfo(getFace(ithFace), face, sign, rot)) return true;
  }
  Msg::Error("Could not get face information for THex %zu", getNum());
  return false;
}

MFaceN MTHexahedron::getHighOrderFace(int num, int sign, int rot)
{
  // first order: the corners of the face, in the order of the face given to
  // getFaceInfo()
  MVertex *c[4];
  const int n = getFaceCorners(num, c);
  std::vector<MVertex *> v(n);
  for(int i = 0; i < n; i++)
    v[i] = c[(sign == 1) ? (i + rot) % n : (n + rot - i) % n];
  return MFaceN(n == 3 ? TYPE_TRI : TYPE_QUA, 1, v);
}

void MTHexahedron::getFaceRep(bool curved, int num, double *x, double *y,
                              double *z, SVector3 *n)
{
  for(int i = 0; i < _class->numFaces; i++) {
    const int *f = _class->faces[i];
    const int numTriangles = (f[3] < 0) ? 1 : 2;
    if(num < numTriangles) {
      _getFaceRep(_v[f[0]], _v[f[num + 1]], _v[f[num + 2]], x, y, z, n);
      return;
    }
    num -= numTriangles;
  }
}

double MTHexahedron::getInnerRadius()
{
  MHexahedron h = getHexahedron();
  return h.getInnerRadius();
}

double MTHexahedron::angleShapeMeasure()
{
  MHexahedron h = getHexahedron();
  return h.angleShapeMeasure();
}

const nodalBasis *MTHexahedron::getFunctionSpace(int order,
                                                 bool serendip) const
{
  if(order == -1 || order == 1)
    return BasisFactory::getNodalBasis(_class->type);
  const int tag = ElementType::getType(TYPE_HEX, order, serendip);
  return tag ? BasisFactory::getNodalBasis(tag) : nullptr;
}

const JacobianBasis *MTHexahedron::getJacobianFuncSpace(int order) const
{
  const int tag = ElementType::getType(TYPE_HEX, (order == -1) ? 1 : order);
  return tag ? BasisFactory::getJacobianBasis(tag) : nullptr;
}

void MTHexahedron::getIntegrationPoints(int pOrder, int *npts, IntPt **pts)
{
  *npts = getNGQTHexPts(_class->type, pOrder);
  *pts = getGQTHexPts(_class->type, pOrder);
}

double MTHexahedron::getVolume()
{
  // det J has degree at most 6 on each piece: the rule of order 6 is exact
  int npts;
  IntPt *pts;
  getIntegrationPoints(6, &npts, &pts);
  double vol = 0.;
  for(int i = 0; i < npts; i++)
    vol += getJacobianDeterminant(pts[i].pt[0], pts[i].pt[1], pts[i].pt[2]) *
           pts[i].weight;
  return vol;
}

void MTHexahedron::reverse()
{
  // TODO(THex): renumber onto the representative of the mirrored class (the
  // type may change), and move the element to its new type in its region
  Msg::Error("Reversing a THex is not supported yet");
}
