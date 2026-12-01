// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include "MTHexahedron.h"
#include "BasisFactory.h"
#include "GaussIntegration.h"
#include "THex.h"

std::atomic<std::size_t> MTHexahedron::_numInstances(0);
std::atomic<std::size_t> MTHexahedron::_stamp(0);

MTHexahedron::MTHexahedron(const std::vector<MVertex *> &v, int type,
                           std::size_t num, int part)
  : MHexahedron(v, num, part), _type(type)
{
  _numInstances++;
  _stamp++;
}

MTHexahedron::MTHexahedron(const MTHexahedron &other)
  : MHexahedron(other), _type(other._type)
{
  _numInstances++;
  _stamp++;
}

MTHexahedron::~MTHexahedron()
{
  _numInstances--;
  _stamp++;
}

const nodalBasis *MTHexahedron::getFunctionSpace(int order,
                                                 bool serendip) const
{
  if(order == -1 || order == 1) return BasisFactory::getNodalBasis(_type);
  return MHexahedron::getFunctionSpace(order, serendip);
}

void MTHexahedron::getIntegrationPoints(int pOrder, int *npts, IntPt **pts)
{
  *npts = getNGQTHexPts(_type, pOrder);
  *pts = getGQTHexPts(_type, pOrder);
}

double MTHexahedron::getVolume()
{
  // det J is a polynomial of degree at most 6 on each piece (a product of
  // three derivatives of trilinear functions): the rule of order 6 is exact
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
  // MHexahedron::reverse() makes node i the old node map[i]; the configuration
  // of the reversed element, mirrored, is renumbered onto its representative
  static const int map[8] = {2, 1, 0, 3, 6, 5, 4, 7};
  const int k = THex::classOfType(_type);
  const int code = THex::renumberedCode(
    THex::configurationCode(THex::classStates(k)), map);
  MHexahedron::reverse();
  int newClass;
  const int *renumbering;
  THex::canonical(code, newClass, renumbering);
  MVertex *v[8];
  for(int i = 0; i < 8; i++) v[i] = _v[i];
  for(int i = 0; i < 8; i++) _v[i] = v[renumbering[i]];
  _type = THex::typeOfClass(newClass);
  _stamp++;
}

void MTHexahedron::getFaceRep(bool curved, int num, double *x, double *y,
                              double *z, SVector3 *n)
{
  // triangle num % 2 of face num / 2: as MHexahedron (diagonal from the first
  // to the third node of the face), but along the other diagonal if the face
  // is split along it
  const int face = num / 2;
  int v[4];
  for(int i = 0; i < 4; i++) v[i] = faces_hexa(face, i);
  bool other = false;
  const int *states = THex::classStates(THex::classOfType(_type));
  for(int f = 0; f < 6; f++) {
    if(!states[f]) continue;
    const int *fn = THex::faceNodes[f];
    const int d0 = (states[f] == 1) ? fn[0] : fn[1];
    const int d1 = (states[f] == 1) ? fn[3] : fn[2];
    if((d0 == v[1] && d1 == v[3]) || (d0 == v[3] && d1 == v[1])) other = true;
  }
  static const int tri[2][2][3] = {{{0, 1, 2}, {0, 2, 3}},
                                   {{0, 1, 3}, {1, 2, 3}}};
  const int *t = tri[other ? 1 : 0][num % 2];
  _getFaceRep(_v[v[t[0]]], _v[v[t[1]]], _v[v[t[2]]], x, y, z, n);
}
