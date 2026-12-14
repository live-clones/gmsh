// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef THEX_RULES_H
#define THEX_RULES_H

#include <string>
#include <vector>
#include "THex.h"

// The quadrature rules designed for the THex (study splithex_quadrature: the
// report kvadratury_tridy.html, the data splithex_rules.json). Through the API:
// gmsh::model::mesh::getIntegrationPoints(type, name, ...) with a THex type and
// one of the names
//
//   "THexPatch"           exact on the span of the determinants
//                         det[grad N_a, grad N_b, grad N_c] of the gradients
//                         of the basis functions and on the linear functions:
//                         patch test on any (trilinear) THex, exact volume,
//                         centroid of a parallelepiped. Optimal orders in H1
//                         and L2 for a stiffness with constant coefficients;
//                         not for body loads on distorted elements
//                         (consistency O(delta h) only). 6-24 points.
//   "THexP1"              THexPatch + the products N_d det[...], i.e. exact
//                         integral of any p in P1 of the physical coordinates
//                         over any THex: stiffness and body loads, the
//                         analogue of the 2 x 2 x 2 Gauss rule of a hexahedron
//                         (which is exact on that space). 12-84 points.
//   "THexPatchComposite"  composite rules from the literature: on every piece
//   "THexP1Composite"     (as in THex.h, the cells that are not affine images
//                         of a prism or of a pyramid split into tetrahedra) a
//                         classical rule exact for the functions of THexPatch
//                         (resp. THexP1) and for the stiffness of an affine
//                         element on that piece: Xiao-Gimbutas rules on the
//                         tetrahedra and on the triangles of the prisms,
//                         Gauss-Legendre along their axes, Stroud conical
//                         products (Gauss-Legendre^2 x Gauss-Jacobi) on the
//                         pyramids. 12-264 (resp. 12-744) points.
//
// THexPatch and THexP1 were found by moment fitting: they are exact on the
// whole element only (the weights of the points of a piece do not sum to the
// volume of the piece), and their points lie inside the pieces shrunk by 1 %
// (away from the kink planes). All four rules have positive weights. The rules
// are those of the representative of each class (THex.h): the nodes of every
// THex are renumbered onto it.
//
// Which rule to use: THexPatch for the stiffness only. A single rule for
// everything (stiffness and loads) must be exact for the loads: THexP1 (the
// cheapest) or THexP1Composite. THexPatchComposite is not exact for the loads;
// in the tests of the study it gave the same results as THexP1 and
// THexP1Composite, but this is only experimental, not guaranteed.
//
// The number of points (THexPatch, THexP1, THexPatchComposite,
// THexP1Composite) by class:
//
//   F1.1   7 17  24  24   F2.1   8 12  12  12   F2.2   8 23  24  24
//   F2.3  10 38  46  94   F2.4   9 42  46  86   F2.5   9 42  46  86
//   F3.1   7 34  46  86   F3.2   7 34  46  86   F3.3  10 57 176 464
//   F3.4   9 56 176 464   F3.5   9 56 176 464   F3.6  10 57 176 464
//   F3.7  10 49  66 186   F3.8  10 58  66 170   F3.9  10 78 132 348
//   F3.10 10 71 132 297   F4.1  10 27  46  78   F4.2   9 60 176 432
//   F4.3   9 60 176 432   F4.4  10 44  66 170   F4.5   9 47  66 162
//   F4.6   9 47  66 162   F4.7  10 54 132 289   F4.8  10 66 132 324
//   F4.9  10 66 132 324   F4.10 14 63 244 556   F4.11 14 66 244 556
//   F4.12 14 66 244 556   F4.13 12 81 176 464   F4.14 12 83 176 464
//   F4.15 12 84 176 464   F4.16 12 84 176 464   F5.1  11 38  66 138
//   F5.2  10 64 132 249   F5.3  12 65 176 448   F5.4  12 65 176 448
//   F5.5  12 65 176 448   F5.6  12 65 176 448   F5.7  18 76 242 634
//   F5.8  18 82 242 634   F5.9  18 82 242 634   F5.10 18 81 242 634
//   F6.1   6 24  66  84   F6.2  10 46 132 168   F6.3  12 47 176 368
//   F6.4  18 66 242 602   F6.5  18 60 242 602   F6.6  18 60 242 602
//   F6.7  24 73 264 744   F6.8  24 79 264 744
//
// (on the meshes of the study, on average per THex: THexPatch 7.9, THexP1 26,
// THexPatchComposite 39, THexP1Composite 69).

namespace THexRules {
  // a rule: n points (x, y, z, weight) in [0, 1]^3, the weights summing to 1,
  // as in the study (THexRules.cpp, generated)
  struct Rule {
    int n;
    const double *data;
  };
  extern const Rule rules[4][THex::numClasses];

  // the index (0 ... 3 for THexPatch, THexP1, THexPatchComposite,
  // THexP1Composite) of the name of a rule, -1 for any other name
  inline int index(const std::string &name)
  {
    static const char *names[4] = {"THexPatch", "THexP1",
                                   "THexPatchComposite", "THexP1Composite"};
    for(int i = 0; i < 4; i++)
      if(name == names[i]) return i;
    return -1;
  }

  // the points (u, v, w) in [-1, 1]^3 and weights (summing to 8) of the rule
  // `name' of THex type `type'; false if there is no such rule
  inline bool get(int type, const std::string &name,
                  std::vector<double> &localCoord, std::vector<double> &weights)
  {
    localCoord.clear();
    weights.clear();
    const THex::ClassInfo *c = THex::getClass(type);
    const int l = index(name);
    if(!c || l < 0) return false;
    const Rule &r = rules[l][c->index];
    for(int i = 0; i < r.n; i++) {
      for(int j = 0; j < 3; j++)
        localCoord.push_back(2. * r.data[4 * i + j] - 1.);
      weights.push_back(8. * r.data[4 * i + 3]);
    }
    return true;
  }
} // namespace THexRules

#endif
