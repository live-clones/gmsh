// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef THEX_BASIS_H
#define THEX_BASIS_H

#include "nodalBasis.h"

// The nodal basis of a THex type (triangular-faced hexahedron, see THex.h): the
// 8 functions N_i = Q1_i + sum over the split faces F of sigma_{F,i} (1 - d_F)
// phi_F of the representative configuration of the class of the type, on the
// reference hexahedron [-1, 1]^3 (nodes and closures of MSH_HEX_8). The
// functions are continuous and trilinear on each piece between the kink planes;
// their derivatives jump across those planes: on a plane, the derivatives of
// one of the two sides are returned (quadrature points are inside the pieces).
class THexBasis : public nodalBasis {
public:
  THexBasis(int tag);
  virtual ~THexBasis() {}
  virtual int getNumShapeFunctions() const { return 8; }

  virtual void f(double u, double v, double w, double *sf) const;
  virtual void f(const fullMatrix<double> &coord, fullMatrix<double> &sf) const;
  virtual void f(double u, double v, double w, int i, double *sf) const;
  virtual void df(double u, double v, double w, double grads[][3]) const;
  virtual void df(const fullMatrix<double> &coord,
                  fullMatrix<double> &dfm) const;
  virtual void df(double u, double v, double w, int i, double grad[3]) const;
  virtual void ddf(double u, double v, double w, double hess[][3][3]) const;
  virtual void dddf(double u, double v, double w,
                    double third[][3][3][3]) const;

private:
  // the states of the 6 faces of the representative of the class
  int _states[6];
  // the values (order 0), gradients (1), Hessians (2) or third derivatives (3)
  // of the 8 functions at (u, v, w), in the node order of gmsh: out[i][d] with
  // d the index of the derivative (1, 3, 9 or 27 entries, d = 9 a + 3 b + c for
  // the third derivative along a, b, c), with respect to u, v, w
  void _evaluate(double u, double v, double w, int order,
                 double out[8][27]) const;
};

#endif
