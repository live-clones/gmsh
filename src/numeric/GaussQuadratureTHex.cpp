// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <cmath>
#include <map>
#include <mutex>
#include <tuple>
#include <vector>
#include "GaussIntegration.h"
#include "THex.h"

// The Gauss rules of order `order' on the THex (triangular-faced hexahedra, see
// THex.h). The basis of a THex is trilinear on each piece between its kink
// planes, and has kinks across them: a rule must not straddle a plane, every
// point of the rule of a piece must be strictly inside that piece. The rule of
// order n of a THex type is a rule of gmsh on every piece of its class
// (THex::pieces(): prisms, pyramids and tetrahedra, see the table in THex.h),
// mapped affinely, the weights multiplied by the Jacobian of the map: on each
// piece, the rule of gmsh of the lowest order n, n + 1, ..., n + 3 for its type
// whose points are all strictly inside its reference element, else the tensor
// rule of order n (collapsed Gauss-Legendre, always inside). It integrates
// exactly every function that is a polynomial of degree up to n on each piece
// (polynomials of the coordinates (u, v, w), i.e. of those of the piece; for a
// prism, as getGQPriPts, degree n on the triangle times degree n along the
// axis), and of a higher degree on the pieces whose order was raised.
//
// The order is raised for the default rules ("Gauss") whose points are not all
// strictly inside the reference element: the triangle rules of Solin
// (GaussQuadratureTri.cpp, through getGQPriPts on the prisms) of orders 11, 15,
// 16, 18 and 20 have 3 to 9 points outside the triangle (a barycentric
// coordinate down to -0.069), and the tetrahedron rules (GaussQuadratureTet.cpp)
// of order 7 have 6 points on the boundary (a barycentric coordinate 0) and of
// order 9 12 points outside: on a THex they would be on a kink plane or beyond
// it. The prisms get the orders 11 -> 12, 15 -> 17, 16 -> 17, 18 -> 19 and
// 20 -> 21 (the tensor rule of the triangle), the tetrahedra 7 -> 8 and 9 -> 10
// (Grundmann-Moller, with weights of alternating signs); the other rules of
// gmsh (pyramids, hexahedra, tetrahedra of orders 10 to 21, the tensor rules
// of "CompositeGauss") are used as they are. The choice is made piece by
// piece: the prisms of a THex may get a higher order than its tetrahedra.
//
// The rule depends only on the pieces, i.e. on the cut class of the type up to
// a rotation (11 cut classes, see THex.h); e.g. for F1.1 and F2.1 (cut class
// P1, 2 prisms) the rule of order 3 has 2 x 12 points, that of order 11 2 x 231
// points (the rule of order 12 on the prisms).
//
// The points are strictly inside the pieces, never on a kink plane, and the
// weights sum to 8, the volume of the reference element [-1, 1]^3. As on the
// hexahedra, "CompositeGauss" (forceTensorRule) uses the tensor rules on the
// tetrahedra and prisms.
//
// Choosing the order: with the isoparametric mapping x(u, v, w) of a THex, the
// determinant of the Jacobian and the integrands of the stiffness of a
// parallelepiped are polynomials on each piece, but of higher degree than on a
// hexahedron (up to 6 on a tetrahedral piece), and the stiffness matrix of a
// general element is rational: as on any element, the order sets the exactness
// on the pieces, not the exactness of the stiffness matrix. The rules of the
// study of the THex quadrature (THexTemporaryRules.h) are cheaper ways of
// passing the patch test.

namespace {
  // the rule of gmsh of order `order' on the reference element of a piece
  // (type TYPE_TET, TYPE_PYR, TYPE_PRI or TYPE_HEX)
  int rawRule(int type, int order, bool forceTensorRule, IntPt **pts)
  {
    switch(type) {
    case TYPE_TET:
      *pts = getGQTetPts(order, forceTensorRule);
      return getNGQTetPts(order, forceTensorRule);
    case TYPE_PYR:
      *pts = getGQPyrPts(order);
      return getNGQPyrPts(order);
    case TYPE_PRI:
      *pts = getGQPriPts(order, forceTensorRule);
      return getNGQPriPts(order, forceTensorRule);
    case TYPE_HEX:
      *pts = getGQHPts(order, forceTensorRule);
      return getNGQHPts(order, forceTensorRule);
    }
    *pts = nullptr;
    return 0;
  }

  // is the point strictly inside the reference element of a piece (those of
  // pieceMap below)?
  bool inside(int type, const double *pt)
  {
    const double u = pt[0], v = pt[1], w = pt[2];
    switch(type) {
    case TYPE_TET: return u > 0 && v > 0 && w > 0 && u + v + w < 1;
    case TYPE_PRI: return u > 0 && v > 0 && u + v < 1 && std::abs(w) < 1;
    case TYPE_PYR:
      return w > 0 && w < 1 && std::abs(u) < 1 - w && std::abs(v) < 1 - w;
    case TYPE_HEX:
      return std::abs(u) < 1 && std::abs(v) < 1 && std::abs(w) < 1;
    }
    return false;
  }

  // the rule used on a piece for the order `order': the rule of gmsh of the
  // lowest order order, ..., order + 3 whose points are all strictly inside the
  // reference element, else the tensor rule of order `order' (see above)
  int referenceRule(int type, int order, bool forceTensorRule, IntPt **pts)
  {
    for(int o = order; o <= order + 3; o++) {
      const int n = rawRule(type, o, forceTensorRule, pts);
      if(!*pts || n <= 0) return n; // not available (error printed)
      bool in = true;
      for(int q = 0; q < n && in; q++) in = inside(type, (*pts)[q].pt);
      if(in) return n;
    }
    return rawRule(type, order, true, pts);
  }

  // the affine map x = x0 + J xi from the reference element of a piece onto the
  // piece:
  // - tetrahedron (0,0,0) (1,0,0) (0,1,0) (0,0,1) -> V0 V1 V2 V3;
  // - pyramid (-1,-1,0) (1,-1,0) (1,1,0) (-1,1,0) (0,0,1) -> B0 B1 B2 B3 A
  //   (B0 B1 B2 B3 a parallelogram);
  // - prism (0,0,-1) (1,0,-1) (0,1,-1) (0,0,1) (1,0,1) (0,1,1) -> T0 ... T5
  //   (T3 - T0 = T4 - T1 = T5 - T2);
  // - hexahedron: the identity
  void pieceMap(const THex::Piece &p, double x0[3], double J[3][3])
  {
    const int(*V)[3] = p.vertices;
    for(int i = 0; i < 3; i++) {
      switch(p.type) {
      case TYPE_TET:
        x0[i] = V[0][i];
        J[i][0] = V[1][i] - V[0][i];
        J[i][1] = V[2][i] - V[0][i];
        J[i][2] = V[3][i] - V[0][i];
        break;
      case TYPE_PYR:
        x0[i] = (V[0][i] + V[2][i]) / 2.; // center of the base
        J[i][0] = (V[1][i] - V[0][i]) / 2.;
        J[i][1] = (V[3][i] - V[0][i]) / 2.;
        J[i][2] = V[4][i] - x0[i];
        break;
      case TYPE_PRI:
        J[i][0] = V[1][i] - V[0][i];
        J[i][1] = V[2][i] - V[0][i];
        J[i][2] = (V[3][i] - V[0][i]) / 2.;
        x0[i] = V[0][i] + J[i][2]; // the image of (0, 0, 0)
        break;
      default:
        x0[i] = 0.;
        J[i][0] = J[i][1] = J[i][2] = 0.;
        J[i][i] = 1.;
      }
    }
  }

  struct RuleKey {
    int type, order;
    bool tensor;
    bool operator<(const RuleKey &o) const
    {
      return std::tie(type, order, tensor) <
             std::tie(o.type, o.order, o.tensor);
    }
  };
  std::mutex rulesMutex;
  std::map<RuleKey, std::vector<IntPt>> rules;

  const std::vector<IntPt> *getRule(int type, int order, bool forceTensorRule)
  {
    const int k = THex::classOfType(type);
    if(k < 0 || order < 0) return nullptr;
    std::lock_guard<std::mutex> lock(rulesMutex);
    const RuleKey key = {type, order, forceTensorRule};
    auto it = rules.find(key);
    if(it != rules.end()) return &it->second;
    std::vector<IntPt> rule;
    for(const THex::Piece &p : THex::pieces(k)) {
      IntPt *ref;
      const int n = referenceRule(p.type, order, forceTensorRule, &ref);
      if(!ref || n <= 0) return nullptr; // not available (error printed)
      double x0[3], J[3][3];
      pieceMap(p, x0, J);
      const double det =
        std::abs(J[0][0] * (J[1][1] * J[2][2] - J[1][2] * J[2][1]) -
                 J[0][1] * (J[1][0] * J[2][2] - J[1][2] * J[2][0]) +
                 J[0][2] * (J[1][0] * J[2][1] - J[1][1] * J[2][0]));
      for(int q = 0; q < n; q++) {
        IntPt ip;
        for(int i = 0; i < 3; i++)
          ip.pt[i] = x0[i] + J[i][0] * ref[q].pt[0] + J[i][1] * ref[q].pt[1] +
                     J[i][2] * ref[q].pt[2];
        ip.weight = ref[q].weight * det;
        rule.push_back(ip);
      }
    }
    return &(rules[key] = rule);
  }
} // namespace

IntPt *getGQTHexPts(int type, int order, bool forceTensorRule)
{
  const std::vector<IntPt> *rule = getRule(type, order, forceTensorRule);
  return rule ? const_cast<IntPt *>(rule->data()) : nullptr;
}

int getNGQTHexPts(int type, int order, bool forceTensorRule)
{
  const std::vector<IntPt> *rule = getRule(type, order, forceTensorRule);
  return rule ? (int)rule->size() : 0;
}
