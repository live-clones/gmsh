// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef THEX_H
#define THEX_H

#include <string>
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
// configurations with a split face form 50 classes, F<n>.<i> for n split faces,
// listed in the table of THex.cpp: one row per class, in the order of the
// types, with the diagonals of the split faces of its representative (the
// smallest configuration of the class, comparing the states (s_0, ..., s_5) in
// lexicographic order). That table is the only place where the classes are
// written down: the states, the faces and edges of the element and its pieces
// are derived from it (ClassInfo below).
//
// Each class is one element type, MSH_THEX_F1_1 (2000) ... MSH_THEX_F6_8
// (2049), in the reserved block MSH_THEX_FIRST ... MSH_THEX_RESERVED_LAST, of
// the element family TYPE_THEX. An element of a type always has the
// configuration of the representative of its class: gmsh renumbers the nodes
// of a hexahedron with split faces by the first of the 24 rotations (in the
// order of the study, see THex.cpp) that maps its configuration onto the
// representative (canonical() below: a lookup in a table of the 729 codes), so
// that all the elements of a type share their basis and quadrature rules, as
// for any other type of element.
//
// The kink planes, up to rotations, form 11 "cut classes" P0 ... P10 (a kink
// plane leaves the cube on the two opposite faces through parallel diagonals,
// so that F1.1 and F2.1 share the cut class P1 for instance). The cells between
// the kink planes: P0 the cube, P1 2 prisms, P2 4 prisms, P3 2 pyramids and 2
// tetrahedra, P4 2 prisms, 4 pyramids and 2 tetrahedra, P5 6 tetrahedra, P6 2
// bipyramids and 6 tetrahedra, P7 2 pyramids, 4 bipyramids and 8 tetrahedra,
// P8 4 pyramids and 8 tetrahedra, P9 2 bipyramids and 16 tetrahedra, P10 24
// tetrahedra. The pieces of a class (ClassInfo::pieces, used by the Gauss rules
// of GaussQuadratureTHex.cpp) are those cells, except the cells that are not
// affine images of a prism, of a pyramid with a parallelogram base or of a
// tetrahedron (the prisms of P4, the pyramids of P4 and P8, the bipyramids),
// which are split into the cones from the center of the element over their
// faces on the boundary of the cube. On the meshes of the study, F1.1 is about
// 60 % of the THex, P1 and P2 (prisms only) 62-76 %, P1 to P3 88-94 %.
//
// Quadrature
// ----------
//
// A rule must not straddle a kink plane: every point of the rule of a piece
// must be strictly inside the piece. The rule "Gauss<n>" of a THex type
// (GaussQuadratureTHex.cpp) is a rule of gmsh on every piece of its class,
// mapped affinely, the weights multiplied by the Jacobian of the map: on each
// piece, the rule of gmsh of the lowest order n, n + 1, ..., n + 3 for its type
// whose points are all strictly inside its reference element, else the tensor
// rule of order n (collapsed Gauss-Legendre, always inside). It integrates
// exactly the functions that are polynomials of degree up to n on each piece.
// The order is raised where gmsh's default rules have points outside or on the
// boundary of the reference element: the triangle rules of orders 11, 15, 16,
// 18 and 20 (on the prisms: 11 -> 12, 15 -> 17, 16 -> 17, 18 -> 19, 20 -> 21)
// and the tetrahedron rules of orders 7 and 9 (7 -> 8, 9 -> 10); the choice is
// made piece by piece. "CompositeGauss<n>" uses the tensor rules on every
// piece. The rule depends only on the cut class up to a rotation: e.g. for F1.1
// and F2.1 (P1, 2 prisms) the rule of order 3 has 2 x 12 points. The weights
// sum to 8. With the isoparametric mapping, det J and the stiffness integrands
// are polynomials of higher degree on each piece than on a hexahedron (up to 6
// on a tetrahedral piece): the order sets the exactness on the pieces, not that
// of the stiffness matrix. The rules designed for the THex (THexRules.h) are
// cheaper ways of passing the patch test.
//
// The THex in gmsh
// ----------------
//
// - MTHexahedron (geo/MTHexahedron.h): a hexahedron that knows its class
//   (getClass()); its edges are the 12 of MHexahedron followed by the diagonals
//   of its split faces, its faces the 6 of MHexahedron with each split face
//   replaced by its two triangles (ClassInfo::edges, ClassInfo::faces).
// - Storage: GRegion::thexahedra, the THex of a region by type; by-type access
//   through GEntity::getMeshElementByMSHType().
// - Basis: THexBasis (the isoparametric mapping); Lagrange of order 1 only, no
//   higher order and no hierarchical basis. Quadrature: "Gauss<n>" on each
//   piece (GaussQuadratureTHex.cpp), and the rules designed for the THex,
//   "THexPatch", "THexP1", "THexPatchComposite" and "THexP1Composite"
//   (THexRules.h).
// - Where gmsh needs a hexahedron (the Jacobian-based quality measures, the
//   clipping caps and the post-processing views), a THex is the hexahedron of
//   its nodes and type (MTHexahedron::getHexahedron()): the quality measures
//   sample the THex mapping in the spaces of the hexahedron.
// - Not supported (yet), with an error: reversing a THex, meshes of order > 1,
//   partitioning, refinement, file formats other than MSH, making THex in a
//   mesh with overlaps.

namespace THex {
  // the number of classes: types MSH_THEX_F1_1 ... MSH_THEX_F6_8
  const int numClasses = 50;

  inline bool isTHex(int type)
  {
    return type >= MSH_THEX_F1_1 && type <= MSH_THEX_F6_8;
  }

  // the nodes of face f = 0 ... 5 (u = -1, u = +1, v = -1, v = +1, w = -1,
  // w = +1) in the order of its local coordinates (s, t) = (0, 0), (1, 0),
  // (0, 1), (1, 1): state 1 = split along faceNodes[f][0]-faceNodes[f][3],
  // state 2 = along faceNodes[f][1]-faceNodes[f][2]
  extern const int faceNodes[6][4];
  // the axis normal to face f, then the axes of s and t
  extern const int faceAxes[6][3];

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

  // a class, as derived from its row of the table in THex.cpp
  struct ClassInfo {
    int index; // 0 ... 49, in the order of the types
    int type; // MSH_THEX_F1_1 + index
    const char *name; // "F1.1", ...
    std::string typeName; // "THex F1.1", ...
    int states[6]; // of the faces of the representative (see faceNodes)
    int code; // sum states[f] 3^f
    int numConfigurations; // in the class (12 for F1.1, ...)
    // the faces of the element: those of MHexahedron (same order and
    // orientation), each split face replaced by its two triangles (faces[i][3]
    // = -1 for a triangle)
    int numFaces;
    int faces[12][4];
    // the edges: the 12 of MHexahedron, then the diagonals of the split faces
    int numEdges;
    int edges[18][2];
    // the pieces between the kink planes (their union is [-1, 1]^3, the basis
    // is trilinear on each of them)
    std::vector<Piece> pieces;
  };

  // the class of a THex type (the only mapping between types and classes);
  // nullptr for any other type
  const ClassInfo *getClass(int type);
  // the class of index k = 0 ... numClasses - 1
  const ClassInfo &getClassByIndex(int k);

  // the code sum states[f] 3^f (0 ... 728) of a configuration
  int configurationCode(const int states[6]);

  // the class of the configuration of code `code' (nullptr for code 0, the
  // plain hexahedron) and the renumbering of the nodes by the rotation that
  // maps the configuration onto the representative of the class: node i of
  // the renumbered element is node renumbering[i] of the original one
  void canonical(int code, const ClassInfo *&c, const int *&renumbering);
} // namespace THex

#endif
