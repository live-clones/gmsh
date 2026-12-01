// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef GAUSS_INTEGRATION_H
#define GAUSS_INTEGRATION_H

template <class scalar> class fullVector;
template <class scalar> class fullMatrix;

struct IntPt {
  double pt[3];
  double weight;
};

int GaussLegendreTri(int n1, int n2, IntPt *pts);
int GaussLegendreTet(int n1, int n2, int n3, IntPt *pts);

int getNGQLPts(int order);
IntPt *getGQLPts(int order);

int getNGQTPts(int order, bool forceTensorRule = false);
IntPt *getGQTPts(int order, bool forceTensorRule = false);

int getNGQQPts(int order, bool forceTensorRule = false);
IntPt *getGQQPts(int order, bool forceTensorRule = false);

int getNGQTetPts(int order, bool forceTensorRule = false);
IntPt *getGQTetPts(int order, bool forceTensorRule = false);

int getNGQPriPts(int order, bool forceTensorRule = false);
IntPt *getGQPriPts(int order, bool forceTensorRule = false);

int getNGQPyrPts(int order);
IntPt *getGQPyrPts(int order);

int getNGQHPts(int order, bool forceTensorRule = false);
IntPt *getGQHPts(int order, bool forceTensorRule = false);

// the rules of the THex (triangular-faced hexahedra) of MSH type `type': the
// rule of order `order' on each piece between the kink planes of the type (see
// GaussQuadratureTHex.cpp and THex.h)
int getNGQTHexPts(int type, int order, bool forceTensorRule = false);
IntPt *getGQTHexPts(int type, int order, bool forceTensorRule = false);

class gaussIntegration {
public:
  static void get(int elementType, int order, fullMatrix<double> &pts,
                  fullVector<double> &weights, bool forceTensorRule = false);
  static void getTriangle(int order, fullMatrix<double> &pts,
                          fullVector<double> &weights);
  static void getLine(int order, fullMatrix<double> &pts,
                      fullVector<double> &weights);
  static void getQuad(int order, fullMatrix<double> &pts,
                      fullVector<double> &weights);
  static void getTetrahedron(int order, fullMatrix<double> &pts,
                             fullVector<double> &weights);
  static void getHexahedron(int order, fullMatrix<double> &pts,
                            fullVector<double> &weights);
  static void getPrism(int order, fullMatrix<double> &pts,
                       fullVector<double> &weights);
  static void getPyramid(int order, fullMatrix<double> &pts,
                         fullVector<double> &weights);
  // the rule of order `order' of the THex of MSH type `type'
  static void getTHex(int type, int order, fullMatrix<double> &pts,
                      fullVector<double> &weights,
                      bool forceTensorRule = false);
};

#endif
