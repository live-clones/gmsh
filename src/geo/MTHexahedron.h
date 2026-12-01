// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef MTHEXAHEDRON_H
#define MTHEXAHEDRON_H

#include <atomic>
#include "MHexahedron.h"

/*
 * MTHexahedron
 *
 * A THex (triangular-faced hexahedron): a hexahedron (same nodes, reference
 * element, edges and faces as MHexahedron, family TYPE_HEX, stored with the
 * hexahedra of its region) some faces of which are split into two triangles,
 * so that it matches tetrahedra there. Its type is one of the 50 types
 * MSH_THEX_F1_1 ... MSH_THEX_F6_8, one per class of configurations of split
 * faces up to the rotations, and its nodes are numbered so that its
 * configuration is the representative of its class (renumbering by a rotation,
 * keeping the orientation): all the THex of a type share the basis (THexBasis)
 * and the quadrature rules (GaussQuadratureTHex.cpp). The classes, the
 * representatives and the basis are described in src/numeric/THex.h; the THex
 * are made from the hexahedra behind the trihedra of a hybrid mesh by
 * CreateTHex() (src/mesh/meshTHex.h).
 *
 * The THex are a tool for first order meshes (P1 tetrahedra, Q1 hexahedra):
 * first order elements only, whose isoparametric mapping is the THex basis.
 * Higher orders are not supported (yet): SetOrderN() refuses them while there
 * are THex, CreateTHex() refuses meshes of higher order, and the API gives on
 * the THex their isoparametric basis only ("Lagrange", "GradLagrange"). Their
 * quadrature: "Gauss<n>" on the pieces of the element (GaussQuadratureTHex.cpp)
 * and the 4 rules of the study, under temporary names (THexTemporaryRules.h).
 * The Bezier-based quality measures treat them as trilinear hexahedra.
 */
class MTHexahedron : public MHexahedron {
protected:
  int _type;
  // the number of THex in memory, and the number of THex made, deleted or
  // whose type changed (see getNumInstances(), getStamp())
  static std::atomic<std::size_t> _numInstances, _stamp;

public:
  // the nodes must be numbered for the representative configuration of the
  // class of `type' (as read from a file, or renumbered by
  // THex::canonical())
  MTHexahedron(const std::vector<MVertex *> &v, int type, std::size_t num = 0,
               int part = 0);
  MTHexahedron(const MTHexahedron &other);
  ~MTHexahedron();
  virtual int getTypeForMSH() const { return _type; }
  // the THex basis for the order of the element (1, or -1 for the default)
  virtual const nodalBasis *getFunctionSpace(int order = -1,
                                             bool serendip = false) const;
  // the rule of order pOrder of gmsh on each piece of the element (see
  // GaussQuadratureTHex.cpp)
  virtual void getIntegrationPoints(int pOrder, int *npts, IntPt **pts);
  virtual double getVolume();
  // reverse the orientation (as MHexahedron) and renumber the nodes for the
  // representative of the class of the mirrored configuration (the type may
  // change, e.g. F2.4 <-> F2.5)
  virtual void reverse();
  // the two triangles of a face are split along its diagonal if the face is
  // split
  virtual void getFaceRep(bool curved, int num, double *x, double *y,
                          double *z, SVector3 *n);
  // the number of MTHexahedron in memory: while there is none, the hexahedra
  // of a region are all of one type (the API relies on it, see gmsh.cpp)
  static std::size_t getNumInstances() { return _numInstances; }
  // a stamp that changes whenever a THex is made or deleted or changes type
  // (what keeps the hexahedra of a type compares it, see gmsh.cpp)
  static std::size_t getStamp() { return _stamp; }
};

#endif
