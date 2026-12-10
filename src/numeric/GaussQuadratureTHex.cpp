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

// The rule of order n of a THex type: on each piece of its class (see THex.h),
// the rule of gmsh of the lowest order n ... n + 3 whose points are all
// strictly inside the reference element of the piece (else the tensor rule of
// order n), mapped affinely.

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
    const THex::ClassInfo *c = THex::getClass(type);
    if(!c || order < 0) return nullptr;
    std::lock_guard<std::mutex> lock(rulesMutex);
    const RuleKey key = {type, order, forceTensorRule};
    auto it = rules.find(key);
    if(it != rules.end()) return &it->second;
    std::vector<IntPt> rule;
    for(const THex::Piece &p : c->pieces) {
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
