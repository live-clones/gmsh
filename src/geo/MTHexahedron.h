// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef MTHEXAHEDRON_H
#define MTHEXAHEDRON_H

#include "MHexahedron.h"
#include "THex.h"

// A THex seen as a hexahedron (family TYPE_HEX) of its THex type, with the THex
// basis: the Jacobian-based quality measures sample through it the THex mapping
// in the spaces of the hexahedron (MTHexahedron::getHexahedron())
class THexAsHexahedron : public MHexahedron {
  int _type;

public:
  THexAsHexahedron(MVertex *const *v, int type, std::size_t num, int part)
    : MHexahedron(v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], num, part),
      _type(type)
  {
  }
  virtual int getTypeForMSH() const { return _type; }
  virtual const nodalBasis *getFunctionSpace(int order = -1,
                                             bool serendip = false) const;
  virtual const JacobianBasis *getJacobianFuncSpace(int order = -1) const;
};

/*
 * MTHexahedron
 *
 * A THex: a first order hexahedron (nodes and reference element of
 * MHexahedron) some faces of which are split into two triangles, to match
 * tetrahedra. Its type is one of MSH_THEX_F1_1 ... MSH_THEX_F6_8, one per
 * class of configurations of split faces, and its nodes are numbered for the
 * representative configuration of its class. Its edges are those of the
 * hexahedron then the diagonals of the split faces; its faces are those of the
 * hexahedron, each split face replaced by its two triangles. See
 * src/numeric/THex.h.
 */
class MTHexahedron : public MHexahedron {
protected:
  const THex::ClassInfo *_class;

public:
  // the nodes are numbered for the representative of the class of `type'
  MTHexahedron(const std::vector<MVertex *> &v, int type, std::size_t num = 0,
               int part = 0);
  ~MTHexahedron() {}
  const THex::ClassInfo &getClass() const { return *_class; }
  // the THex as a hexahedron of its type (quality measures, drawing)
  THexAsHexahedron getHexahedron() const
  {
    return THexAsHexahedron(_v, _class->type, getNum(), getPartition());
  }
  virtual int getType() const { return TYPE_THEX; }
  virtual int getTypeForMSH() const { return _class->type; }
  virtual int getNumEdges() const { return _class->numEdges; }
  virtual MEdge getEdge(int num) const
  {
    return MEdge(_v[_class->edges[num][0]], _v[_class->edges[num][1]]);
  }
  virtual int getEdgeCorners(int num, MVertex *v[2]) const
  {
    v[0] = _v[_class->edges[num][0]];
    v[1] = _v[_class->edges[num][1]];
    return 2;
  }
  virtual int numEdge2numVertex(int numEdge, int numVert) const
  {
    return _class->edges[numEdge][numVert];
  }
  virtual int getNumEdgesRep(bool curved) { return _class->numEdges; }
  virtual void getEdgeRep(bool curved, int num, double *x, double *y, double *z,
                          SVector3 *n);
  virtual void getEdgeVertices(const int num, std::vector<MVertex *> &v) const
  {
    v.resize(2);
    getEdgeCorners(num, &v[0]);
  }
  virtual int getNumFaces() { return _class->numFaces; }
  virtual MFace getFace(int num) const;
  virtual int getFaceCorners(int num, MVertex *v[4]) const;
  virtual bool getFaceInfo(const MFace &face, int &ithFace, int &sign,
                           int &rot) const;
  virtual MFaceN getHighOrderFace(int num, int sign, int rot);
  // two triangles per face, as the drawing of the skin of a mesh expects (a
  // triangle of a split face is cut in two)
  virtual int getNumFacesRep(bool curved) { return 2 * _class->numFaces; }
  virtual void getFaceRep(bool curved, int num, double *x, double *y, double *z,
                          SVector3 *n);
  virtual void getFaceVertices(const int num, std::vector<MVertex *> &v) const
  {
    v.resize(4);
    v.resize(getFaceCorners(num, &v[0]));
  }
  virtual double getInnerRadius();
  virtual double angleShapeMeasure();
  virtual void scaledJacRange(double &jmin, double &jmax,
                              GEntity *ge = nullptr) const;
  virtual void idealJacRange(double &jmin, double &jmax, GEntity *ge = nullptr);
  virtual void signedInvCondNumRange(double &iCNMin, double &iCNMax,
                                     GEntity *ge = nullptr);
  virtual void signedInvGradErrorRange(double &minSIGE, double &maxSIGE);
  // the THex basis at order 1 (or -1), the hexahedron's at higher orders
  virtual const nodalBasis *getFunctionSpace(int order = -1,
                                             bool serendip = false) const;
  virtual const JacobianBasis *getJacobianFuncSpace(int order = -1) const
  {
    return getHexahedron().getJacobianFuncSpace(order);
  }
  // the rule of order pOrder on each piece (see GaussQuadratureTHex.cpp)
  virtual void getIntegrationPoints(int pOrder, int *npts, IntPt **pts);
  virtual double getVolume();
  virtual void reverse();
};

#endif
