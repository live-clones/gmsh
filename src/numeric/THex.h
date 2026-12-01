// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef THEX_H
#define THEX_H

#include <vector>
#include "GmshDefines.h"

// THex: triangular-faced hexahedra
// =================================
//
// Where the hex-dominant mesher (meshCombine3D.cpp) leaves a quadrangular face
// of a hexahedron facing two triangles of tetrahedra, the face is split along
// the diagonal of the two triangles and the hexahedron becomes a THex (see
// meshTHex.h): the same 8 nodes and reference element [-1, 1]^3 as MHexahedron
// (node i at (u, v, w) below), but a basis whose trace on each split face is
// linear on its two triangles, so that it matches the tetrahedra: the hybrid
// mesh is conforming, without the flat trihedra (MTrihedron).
//
//          v
//   3----------2           faces (in the order f = 0 ... 5 used here):
//   |\     ^   |\            u = -1: 0 3 4 7     u = +1: 1 2 5 6
//   | \    |   | \           v = -1: 0 1 4 5     v = +1: 3 2 7 6
//   |  \   |   |  \          w = -1: 0 1 3 2     w = +1: 4 5 7 6
//   |   7------+---6       (nodes in the order of the local coordinates (s, t)
//   |   |  +-- |-- | -> u   = (0, 0), (1, 0), (0, 1), (1, 1) of the face, s
//   0---+---\--1   |        along the first and t along the second of the two
//    \  |    \  \  |        other axes, in the order u, v, w)
//     \ |     \  \ |
//      \|      w  \|
//       4----------5
//
// The basis (the "transfinite" basis of the study splithex_quadrature): with
// x = (1 + u) / 2, y = (1 + v) / 2, z = (1 + w) / 2 in [0, 1]^3,
//
//   N_i = Q1_i + sum over the split faces F of sigma_{F,i} (1 - d_F) phi_F
//
// - Q1_i the trilinear basis function of the hexahedron;
// - 1 - d_F the linear function equal to 1 on F and 0 on the opposite face
//   (e.g. z on the face w = +1, 1 - z on the face w = -1);
// - (s, t) the local coordinates of F above, in [0, 1]^2, extended to the whole
//   element (e.g. (s, t) = (x, y) for the faces w = -1 and w = +1);
// - for F split along its diagonal (0, 0)-(1, 1) ("state 1"):
//     phi_F = min(s (1 - t), t (1 - s)), with a kink on the plane s = t,
//   for F split along its diagonal (1, 0)-(0, 1) ("state 2"):
//     phi_F = -min(s t, (1 - s) (1 - t)), with a kink on the plane s + t = 1;
// - sigma_{F,i} = +1 for the nodes of F at (s, t) = (0, 0) and (1, 1), -1 for
//   those at (1, 0) and (0, 1), 0 for the nodes not on F.
//
// phi_F vanishes on the edges of F, so the correction of F vanishes on all the
// other faces (bilinear traces there, matching the hexahedra and the THex
// behind them) and at all the nodes (N_i(node j) = delta_ij); on F the trace of
// N_i is linear on each of the two triangles. The corrections sum to zero over
// the 4 nodes of F and vanish on affine nodal values (the twist X(0, 0) +
// X(1, 1) - X(1, 0) - X(0, 1) of an affine field is 0): partition of unity,
// affine fields reproduced, isoparametric mapping, patch test. The kink of
// phi_F extends through the whole element: the "kink plane" of F, through the
// center, u_b = u_c for state 1 and u_b = -u_c for state 2 ((b, c) the two
// axes of F). Between the kink planes, on each "piece", every N_i is trilinear.
//
// Classes of configurations
// -------------------------
//
// Each face is whole (state 0) or split along one of its two diagonals (states
// 1, 2): 3^6 = 729 configurations, coded by sum s_f 3^f (code 0 is the plain
// hexahedron). Up to the 24 rotations of the cube, i.e. the renumberings of the
// nodes that keep the orientation of the element (det J > 0), the 728
// configurations with a split face form the 50 classes below, F<n>.<i> for n
// split faces. Each THex type is one class: an element of type MSH_THEX_Fn_i
// always has the configuration of the representative of the class (the
// smallest configuration of the class, comparing the states (s_0, ..., s_5) in
// lexicographic order): gmsh renumbers the nodes of a hexahedron with split
// faces by the rotation that maps its configuration onto the representative of
// its class (canonical() below: a lookup in a table of the 729 codes), so that
// all the elements of a type share their basis and quadrature rules, as for any
// other type of element. The kink planes, up to rotations, form 11 "cut
// classes" P0 ... P10 (a kink plane leaves the cube on the two opposite faces
// through parallel diagonals, so that classes of faces F1.1 and F2.1 share the
// cut class P1 for instance); the cut class says how the element is cut into
// pieces (pieces() below, used by the Gauss rules of GaussQuadratureTHex.cpp).
//
// The representatives: the split faces with their diagonals (e.g. "w=+1:4-6":
// the face w = +1 is split along the diagonal from node 4 to node 6), the
// number of configurations of the class, the cut class with its kink planes and
// the pieces (prisms, pyramids and tetrahedra; the cells between the planes
// that are not affine images of a prism, of a pyramid with a parallelogram base
// or of a tetrahedron are split into the cones from the center of the element
// over their faces on the boundary of the cube):
//
//  type          class  split faces                                 configs
//                       cut class: kink planes             pieces
//  MSH_THEX_F1_1  F1.1  w=+1:4-6                                         12
//                       P1: u=v                            2 prisms
//  MSH_THEX_F2_1  F2.1  w=-1:0-2 w=+1:4-6                                 6
//                       P1: u=v                            2 prisms
//  MSH_THEX_F2_2  F2.2  w=-1:0-2 w=+1:5-7                                 6
//                       P2: u=v u=-v                       4 prisms
//  MSH_THEX_F2_3  F2.3  v=+1:3-6 w=+1:4-6                                24
//                       P3: u=v u=w                        2 pyramids, 2 tets
//  MSH_THEX_F2_4  F2.4  v=+1:3-6 w=+1:5-7                                12
//                       P3: u=-v u=w                       2 pyramids, 2 tets
//  MSH_THEX_F2_5  F2.5  v=+1:2-7 w=+1:4-6                                12
//                       P3: u=v u=-w                       2 pyramids, 2 tets
//  MSH_THEX_F3_1  F3.1  v=+1:3-6 w=-1:0-2 w=+1:4-6                       24
//                       P3: u=v u=w                        2 pyramids, 2 tets
//  MSH_THEX_F3_2  F3.2  v=+1:2-7 w=-1:0-2 w=+1:4-6                       24
//                       P3: u=v u=-w                       2 pyramids, 2 tets
//  MSH_THEX_F3_3  F3.3  v=+1:3-6 w=-1:0-2 w=+1:5-7                       12
//                       P4: u=v u=-v u=w                   2 pyramids, 12 tets
//  MSH_THEX_F3_4  F3.4  v=+1:3-6 w=-1:1-3 w=+1:4-6                       12
//                       P4: u=v u=-v u=w                   2 pyramids, 12 tets
//  MSH_THEX_F3_5  F3.5  v=+1:2-7 w=-1:0-2 w=+1:5-7                       12
//                       P4: u=v u=-v u=-w                  2 pyramids, 12 tets
//  MSH_THEX_F3_6  F3.6  v=+1:2-7 w=-1:1-3 w=+1:4-6                       12
//                       P4: u=v u=-v u=-w                  2 pyramids, 12 tets
//  MSH_THEX_F3_7  F3.7  u=+1:1-6 v=+1:3-6 w=+1:4-6                        8
//                       P5: u=v u=w v=w                    6 tets
//  MSH_THEX_F3_8  F3.8  u=+1:1-6 v=+1:3-6 w=-1:0-2                       24
//                       P5: u=v u=w v=w                    6 tets
//  MSH_THEX_F3_9  F3.9  u=+1:1-6 v=+1:3-6 w=+1:5-7                       24
//                       P6: u=-v u=w v=w                   12 tets
//  MSH_THEX_F3_10 F3.10 u=+1:1-6 v=+1:3-6 w=-1:1-3                        8
//                       P6: u=-v u=w v=w                   12 tets
//  MSH_THEX_F4_1  F4.1  v=-1:0-5 v=+1:3-6 w=-1:0-2 w=+1:4-6              12
//                       P3: u=v u=w                        2 pyramids, 2 tets
//  MSH_THEX_F4_2  F4.2  v=-1:0-5 v=+1:3-6 w=-1:0-2 w=+1:5-7              12
//                       P4: u=v u=-v u=w                   2 pyramids, 12 tets
//  MSH_THEX_F4_3  F4.3  v=-1:0-5 v=+1:3-6 w=-1:1-3 w=+1:4-6              12
//                       P4: u=v u=-v u=w                   2 pyramids, 12 tets
//  MSH_THEX_F4_4  F4.4  u=+1:1-6 v=+1:3-6 w=-1:0-2 w=+1:4-6              24
//                       P5: u=v u=w v=w                    6 tets
//  MSH_THEX_F4_5  F4.5  u=+1:1-6 v=+1:2-7 w=-1:1-3 w=+1:5-7              12
//                       P5: u=-v u=-w v=w                  6 tets
//  MSH_THEX_F4_6  F4.6  u=+1:1-6 v=-1:0-5 v=+1:3-6 w=-1:0-2              12
//                       P5: u=v u=w v=w                    6 tets
//  MSH_THEX_F4_7  F4.7  u=+1:1-6 v=+1:3-6 w=-1:1-3 w=+1:5-7              24
//                       P6: u=-v u=w v=w                   12 tets
//  MSH_THEX_F4_8  F4.8  u=+1:1-6 v=+1:2-7 w=-1:0-2 w=+1:4-6              12
//                       P6: u=v u=-w v=w                   12 tets
//  MSH_THEX_F4_9  F4.9  u=+1:1-6 v=-1:0-5 v=+1:3-6 w=+1:5-7              12
//                       P6: u=-v u=w v=w                   12 tets
//  MSH_THEX_F4_10 F4.10 v=-1:0-5 v=+1:2-7 w=-1:0-2 w=+1:5-7               6
//                       P7: u=v u=-v u=w u=-w              2 pyramids, 16 tets
//  MSH_THEX_F4_11 F4.11 v=-1:0-5 v=+1:2-7 w=-1:1-3 w=+1:4-6               3
//                       P7: u=v u=-v u=w u=-w              2 pyramids, 16 tets
//  MSH_THEX_F4_12 F4.12 v=-1:1-4 v=+1:3-6 w=-1:0-2 w=+1:5-7               3
//                       P7: u=v u=-v u=w u=-w              2 pyramids, 16 tets
//  MSH_THEX_F4_13 F4.13 u=+1:1-6 v=+1:3-6 w=-1:0-2 w=+1:5-7              24
//                       P8: u=v u=-v u=w v=w               16 tets
//  MSH_THEX_F4_14 F4.14 u=+1:1-6 v=+1:3-6 w=-1:1-3 w=+1:4-6              24
//                       P8: u=v u=-v u=w v=w               16 tets
//  MSH_THEX_F4_15 F4.15 u=+1:1-6 v=+1:2-7 w=-1:0-2 w=+1:5-7              24
//                       P8: u=v u=-v u=-w v=w              16 tets
//  MSH_THEX_F4_16 F4.16 u=+1:1-6 v=-1:0-5 v=+1:2-7 w=+1:5-7              24
//                       P8: u=-v u=w u=-w v=w              16 tets
//  MSH_THEX_F5_1  F5.1  u=+1:1-6 v=-1:0-5 v=+1:3-6 w=-1:0-2 w=+1:4-6     24
//                       P5: u=v u=w v=w                    6 tets
//  MSH_THEX_F5_2  F5.2  u=+1:1-6 v=-1:0-5 v=+1:3-6 w=-1:1-3 w=+1:5-7     24
//                       P6: u=-v u=w v=w                   12 tets
//  MSH_THEX_F5_3  F5.3  u=+1:1-6 v=-1:0-5 v=+1:3-6 w=-1:0-2 w=+1:5-7     24
//                       P8: u=v u=-v u=w v=w               16 tets
//  MSH_THEX_F5_4  F5.4  u=+1:1-6 v=-1:0-5 v=+1:3-6 w=-1:1-3 w=+1:4-6     24
//                       P8: u=v u=-v u=w v=w               16 tets
//  MSH_THEX_F5_5  F5.5  u=+1:1-6 v=-1:0-5 v=+1:2-7 w=-1:0-2 w=+1:4-6     24
//                       P8: u=v u=w u=-w v=w               16 tets
//  MSH_THEX_F5_6  F5.6  u=+1:1-6 v=-1:1-4 v=+1:3-6 w=-1:0-2 w=+1:4-6     24
//                       P8: u=v u=w u=-w v=w               16 tets
//  MSH_THEX_F5_7  F5.7  u=+1:1-6 v=-1:0-5 v=+1:2-7 w=-1:0-2 w=+1:5-7     12
//                       P9: u=v u=-v u=w u=-w v=w          20 tets
//  MSH_THEX_F5_8  F5.8  u=+1:1-6 v=-1:0-5 v=+1:2-7 w=-1:1-3 w=+1:4-6     12
//                       P9: u=v u=-v u=w u=-w v=w          20 tets
//  MSH_THEX_F5_9  F5.9  u=+1:1-6 v=-1:1-4 v=+1:3-6 w=-1:0-2 w=+1:5-7     12
//                       P9: u=v u=-v u=w u=-w v=w          20 tets
//  MSH_THEX_F5_10 F5.10 u=+1:1-6 v=-1:1-4 v=+1:3-6 w=-1:1-3 w=+1:4-6     12
//                       P9: u=v u=-v u=w u=-w v=w          20 tets
//  MSH_THEX_F6_1  F6.1  u=-1:0-7 u=+1:1-6 v=-1:0-5 v=+1:3-6 w=-1:0-2
//                       w=+1:4-6                                          4
//                       P5: u=v u=w v=w                    6 tets
//  MSH_THEX_F6_2  F6.2  u=-1:0-7 u=+1:1-6 v=-1:0-5 v=+1:3-6 w=-1:1-3
//                       w=+1:5-7                                          4
//                       P6: u=-v u=w v=w                   12 tets
//  MSH_THEX_F6_3  F6.3  u=-1:0-7 u=+1:1-6 v=-1:0-5 v=+1:3-6 w=-1:0-2
//                       w=+1:5-7                                         24
//                       P8: u=v u=-v u=w v=w               16 tets
//  MSH_THEX_F6_4  F6.4  u=-1:0-7 u=+1:1-6 v=-1:0-5 v=+1:2-7 w=-1:0-2
//                       w=+1:5-7                                         12
//                       P9: u=v u=-v u=w u=-w v=w          20 tets
//  MSH_THEX_F6_5  F6.5  u=-1:0-7 u=+1:1-6 v=-1:0-5 v=+1:2-7 w=-1:1-3
//                       w=+1:4-6                                          6
//                       P9: u=v u=-v u=w u=-w v=w          20 tets
//  MSH_THEX_F6_6  F6.6  u=-1:0-7 u=+1:1-6 v=-1:1-4 v=+1:3-6 w=-1:0-2
//                       w=+1:5-7                                          6
//                       P9: u=v u=-v u=w u=-w v=w          20 tets
//  MSH_THEX_F6_7  F6.7  u=-1:0-7 u=+1:2-5 v=-1:0-5 v=+1:2-7 w=-1:0-2
//                       w=+1:5-7                                          2
//                       P10: u=v u=-v u=w u=-w v=w v=-w    24 tets
//  MSH_THEX_F6_8  F6.8  u=-1:0-7 u=+1:2-5 v=-1:0-5 v=+1:2-7 w=-1:1-3
//                       w=+1:4-6                                          6
//                       P10: u=v u=-v u=w u=-w v=w v=-w    24 tets
//
// The cells between the kink planes of the 11 cut classes: P0 the cube, P1 2
// prisms, P2 4 prisms, P3 2 pyramids and 2 tetrahedra, P4 2 prisms, 4 pyramids
// and 2 tetrahedra, P5 6 tetrahedra, P6 2 bipyramids and 6 tetrahedra, P7 2
// pyramids, 4 bipyramids and 8 tetrahedra, P8 4 pyramids and 8 tetrahedra, P9 2
// bipyramids and 16 tetrahedra, P10 24 tetrahedra; the prisms of P4 and the
// pyramids of P4 and P8 are not affine images of the reference ones (hence the
// pieces above). On the meshes of the study, F1.1 is about 60 % of the THex,
// P1 and P2 (prisms only) 62-76 %, P1 to P3 88-94 %.

namespace THex {
  // the number of classes: types MSH_THEX_F1_1 ... MSH_THEX_F6_8
  const int numClasses = 50;

  // the class (0 ... 49, in the order of the table above) of a THex type, -1
  // for any other type
  inline int classOfType(int type)
  {
    return (type >= MSH_THEX_F1_1 && type <= MSH_THEX_F6_8) ?
             type - MSH_THEX_F1_1 :
             -1;
  }
  inline bool isTHex(int type) { return classOfType(type) >= 0; }
  inline int typeOfClass(int k) { return MSH_THEX_F1_1 + k; }

  // the name of class k ("F1.1", ...) and of its type ("THex F1.1", ...)
  const char *className(int k);
  const char *typeName(int k);

  // the nodes of face f = 0 ... 5 (u = -1, u = +1, v = -1, v = +1, w = -1,
  // w = +1) in the order of its local coordinates (s, t) = (0, 0), (1, 0),
  // (0, 1), (1, 1): state 1 = split along faceNodes[f][0]-faceNodes[f][3],
  // state 2 = along faceNodes[f][1]-faceNodes[f][2]
  extern const int faceNodes[6][4];
  // the axis normal to face f, then the axes of s and t
  extern const int faceAxes[6][3];

  // the code sum states[f] 3^f (0 ... 728) of a configuration
  int configurationCode(const int states[6]);
  // the states of the 6 faces of the representative of class k
  const int *classStates(int k);

  // the class k of the configuration of code `code' (-1 for code 0, the plain
  // hexahedron) and the renumbering of the nodes by the rotation that maps the
  // configuration onto the representative of the class: node i of the
  // renumbered element is node renumbering[i] of the original one (a lookup in
  // a table computed once)
  void canonical(int code, int &k, const int *&renumbering);

  // the code of the configuration of the element whose node i is node
  // nodeMap[i] of an element of configuration `code' (nodeMap: any symmetry of
  // the cube, a rotation or a reflection, e.g. that of MHexahedron::reverse())
  int renumberedCode(int code, const int nodeMap[8]);

  // a piece of the reference element of a class: an affine image of the
  // reference element of type TYPE_TET, TYPE_PYR or TYPE_PRI (or TYPE_HEX, the
  // whole element, for the plain hexahedron), given by its vertices in the
  // node order of that reference element (for a pyramid, the 4 vertices of the
  // base cycle, then the apex); the coordinates of the vertices are -1, 0 or 1
  struct Piece {
    int type;
    int numVertices;
    int vertices[8][3];
  };
  // the pieces of class k (their union is [-1, 1]^3, the basis is trilinear on
  // each of them; computed once from the kink planes, see THex.cpp)
  const std::vector<Piece> &pieces(int k);
} // namespace THex

#endif
