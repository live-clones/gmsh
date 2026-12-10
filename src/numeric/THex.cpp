// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <cstdlib>
#include <string>
#include <utility>
#include "THex.h"
#include "GmshMessage.h"
#include "MHexahedron.h"

const int THex::faceNodes[6][4] = {{0, 3, 4, 7}, {1, 2, 5, 6}, {0, 1, 4, 5},
                                   {3, 2, 7, 6}, {0, 1, 3, 2}, {4, 5, 7, 6}};
const int THex::faceAxes[6][3] = {{0, 1, 2}, {0, 1, 2}, {1, 0, 2},
                                  {1, 0, 2}, {2, 0, 1}, {2, 0, 1}};

namespace {
  // The classes, in the order of the types (MSH_THEX_F1_1 + row): the name, and
  // for each face (in the order of faceNodes) the diagonal along which the
  // representative configuration splits it, as its two nodes ({0, 0}: whole)
  struct ClassRow {
    const char *name;
    int diagonals[6][2];
  };
  const ClassRow classRows[THex::numClasses] = {
  // clang-format off
  //           u = -1  u = +1  v = -1  v = +1  w = -1  w = +1
  {"F1.1",  {{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {4, 6}}},
  {"F2.1",  {{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 2}, {4, 6}}},
  {"F2.2",  {{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 2}, {5, 7}}},
  {"F2.3",  {{0, 0}, {0, 0}, {0, 0}, {3, 6}, {0, 0}, {4, 6}}},
  {"F2.4",  {{0, 0}, {0, 0}, {0, 0}, {3, 6}, {0, 0}, {5, 7}}},
  {"F2.5",  {{0, 0}, {0, 0}, {0, 0}, {2, 7}, {0, 0}, {4, 6}}},
  {"F3.1",  {{0, 0}, {0, 0}, {0, 0}, {3, 6}, {0, 2}, {4, 6}}},
  {"F3.2",  {{0, 0}, {0, 0}, {0, 0}, {2, 7}, {0, 2}, {4, 6}}},
  {"F3.3",  {{0, 0}, {0, 0}, {0, 0}, {3, 6}, {0, 2}, {5, 7}}},
  {"F3.4",  {{0, 0}, {0, 0}, {0, 0}, {3, 6}, {1, 3}, {4, 6}}},
  {"F3.5",  {{0, 0}, {0, 0}, {0, 0}, {2, 7}, {0, 2}, {5, 7}}},
  {"F3.6",  {{0, 0}, {0, 0}, {0, 0}, {2, 7}, {1, 3}, {4, 6}}},
  {"F3.7",  {{0, 0}, {1, 6}, {0, 0}, {3, 6}, {0, 0}, {4, 6}}},
  {"F3.8",  {{0, 0}, {1, 6}, {0, 0}, {3, 6}, {0, 2}, {0, 0}}},
  {"F3.9",  {{0, 0}, {1, 6}, {0, 0}, {3, 6}, {0, 0}, {5, 7}}},
  {"F3.10", {{0, 0}, {1, 6}, {0, 0}, {3, 6}, {1, 3}, {0, 0}}},
  {"F4.1",  {{0, 0}, {0, 0}, {0, 5}, {3, 6}, {0, 2}, {4, 6}}},
  {"F4.2",  {{0, 0}, {0, 0}, {0, 5}, {3, 6}, {0, 2}, {5, 7}}},
  {"F4.3",  {{0, 0}, {0, 0}, {0, 5}, {3, 6}, {1, 3}, {4, 6}}},
  {"F4.4",  {{0, 0}, {1, 6}, {0, 0}, {3, 6}, {0, 2}, {4, 6}}},
  {"F4.5",  {{0, 0}, {1, 6}, {0, 0}, {2, 7}, {1, 3}, {5, 7}}},
  {"F4.6",  {{0, 0}, {1, 6}, {0, 5}, {3, 6}, {0, 2}, {0, 0}}},
  {"F4.7",  {{0, 0}, {1, 6}, {0, 0}, {3, 6}, {1, 3}, {5, 7}}},
  {"F4.8",  {{0, 0}, {1, 6}, {0, 0}, {2, 7}, {0, 2}, {4, 6}}},
  {"F4.9",  {{0, 0}, {1, 6}, {0, 5}, {3, 6}, {0, 0}, {5, 7}}},
  {"F4.10", {{0, 0}, {0, 0}, {0, 5}, {2, 7}, {0, 2}, {5, 7}}},
  {"F4.11", {{0, 0}, {0, 0}, {0, 5}, {2, 7}, {1, 3}, {4, 6}}},
  {"F4.12", {{0, 0}, {0, 0}, {1, 4}, {3, 6}, {0, 2}, {5, 7}}},
  {"F4.13", {{0, 0}, {1, 6}, {0, 0}, {3, 6}, {0, 2}, {5, 7}}},
  {"F4.14", {{0, 0}, {1, 6}, {0, 0}, {3, 6}, {1, 3}, {4, 6}}},
  {"F4.15", {{0, 0}, {1, 6}, {0, 0}, {2, 7}, {0, 2}, {5, 7}}},
  {"F4.16", {{0, 0}, {1, 6}, {0, 5}, {2, 7}, {0, 0}, {5, 7}}},
  {"F5.1",  {{0, 0}, {1, 6}, {0, 5}, {3, 6}, {0, 2}, {4, 6}}},
  {"F5.2",  {{0, 0}, {1, 6}, {0, 5}, {3, 6}, {1, 3}, {5, 7}}},
  {"F5.3",  {{0, 0}, {1, 6}, {0, 5}, {3, 6}, {0, 2}, {5, 7}}},
  {"F5.4",  {{0, 0}, {1, 6}, {0, 5}, {3, 6}, {1, 3}, {4, 6}}},
  {"F5.5",  {{0, 0}, {1, 6}, {0, 5}, {2, 7}, {0, 2}, {4, 6}}},
  {"F5.6",  {{0, 0}, {1, 6}, {1, 4}, {3, 6}, {0, 2}, {4, 6}}},
  {"F5.7",  {{0, 0}, {1, 6}, {0, 5}, {2, 7}, {0, 2}, {5, 7}}},
  {"F5.8",  {{0, 0}, {1, 6}, {0, 5}, {2, 7}, {1, 3}, {4, 6}}},
  {"F5.9",  {{0, 0}, {1, 6}, {1, 4}, {3, 6}, {0, 2}, {5, 7}}},
  {"F5.10", {{0, 0}, {1, 6}, {1, 4}, {3, 6}, {1, 3}, {4, 6}}},
  {"F6.1",  {{0, 7}, {1, 6}, {0, 5}, {3, 6}, {0, 2}, {4, 6}}},
  {"F6.2",  {{0, 7}, {1, 6}, {0, 5}, {3, 6}, {1, 3}, {5, 7}}},
  {"F6.3",  {{0, 7}, {1, 6}, {0, 5}, {3, 6}, {0, 2}, {5, 7}}},
  {"F6.4",  {{0, 7}, {1, 6}, {0, 5}, {2, 7}, {0, 2}, {5, 7}}},
  {"F6.5",  {{0, 7}, {1, 6}, {0, 5}, {2, 7}, {1, 3}, {4, 6}}},
  {"F6.6",  {{0, 7}, {1, 6}, {1, 4}, {3, 6}, {0, 2}, {5, 7}}},
  {"F6.7",  {{0, 7}, {2, 5}, {0, 5}, {2, 7}, {0, 2}, {5, 7}}},
  {"F6.8",  {{0, 7}, {2, 5}, {0, 5}, {2, 7}, {1, 3}, {4, 6}}},
  // clang-format on
  };

  // the coordinates of the nodes of the reference hexahedron
  const int nodeCoord[8][3] = {{-1, -1, -1}, {1, -1, -1}, {1, 1, -1},
                               {-1, 1, -1},  {-1, -1, 1}, {1, -1, 1},
                               {1, 1, 1},    {-1, 1, 1}};

  int nodeAt(const int p[3])
  {
    for(int i = 0; i < 8; i++)
      if(nodeCoord[i][0] == p[0] && nodeCoord[i][1] == p[1] &&
         nodeCoord[i][2] == p[2])
        return i;
    return -1;
  }

  int pow3(int f)
  {
    int p = 1;
    for(int i = 0; i < f; i++) p *= 3;
    return p;
  }

  // the configuration after moving node i to the place of node m[i] (m any
  // symmetry of the cube): face f goes to the face g of the images of its
  // nodes, its diagonal to the diagonal of the images of its ends
  int moveConfiguration(int code, const int m[8])
  {
    int out = 0;
    for(int f = 0; f < 6; f++) {
      const int state = code / pow3(f) % 3;
      if(!state) continue;
      const int *fn = THex::faceNodes[f];
      const int d0 = m[state == 1 ? fn[0] : fn[1]];
      const int d1 = m[state == 1 ? fn[3] : fn[2]];
      int mask = 0;
      for(int j = 0; j < 4; j++) mask |= 1 << m[fn[j]];
      for(int g = 0; g < 6; g++) {
        const int *gn = THex::faceNodes[g];
        int maskg = 0;
        for(int j = 0; j < 4; j++) maskg |= 1 << gn[j];
        if(maskg != mask) continue;
        const bool isMain = (d0 == gn[0] && d1 == gn[3]) ||
                          (d0 == gn[3] && d1 == gn[0]);
        out += (isMain ? 1 : 2) * pow3(g);
        break;
      }
    }
    return out;
  }

  // lexicographic order of the states (s_0, ..., s_5) of two codes
  bool lessStates(int a, int b)
  {
    for(int f = 0; f < 6; f++) {
      const int sa = a / pow3(f) % 3, sb = b / pow3(f) % 3;
      if(sa != sb) return sa < sb;
    }
    return false;
  }

  // the kink planes: (b, c, s) for u_b = u_c (s = 0) or u_b = -u_c (s = 1),
  // b < c, numbered 2 p + s with p = 0, 1, 2 for (b, c) = (0, 1), (0, 2),
  // (1, 2)
  int planeIndex(int b, int c, int s)
  {
    if(b > c) std::swap(b, c);
    return 2 * (b + c - 1) + s;
  }
  void planeNormal(int plane, int n[3])
  {
    static const int axes[3][2] = {{0, 1}, {0, 2}, {1, 2}};
    n[0] = n[1] = n[2] = 0;
    n[axes[plane / 2][0]] = 1;
    n[axes[plane / 2][1]] = (plane % 2) ? 1 : -1;
  }

  int det3(const int a[3], const int b[3], const int c[3])
  {
    return a[0] * (b[1] * c[2] - b[2] * c[1]) -
           a[1] * (b[0] * c[2] - b[2] * c[0]) +
           a[2] * (b[0] * c[1] - b[1] * c[0]);
  }

  struct Point {
    int x[3];
    bool operator==(const Point &o) const
    {
      return x[0] == o.x[0] && x[1] == o.x[1] && x[2] == o.x[2];
    }
  };
  Point sub(const Point &a, const Point &b)
  {
    return {{a.x[0] - b.x[0], a.x[1] - b.x[1], a.x[2] - b.x[2]}};
  }
  Point add(const Point &a, const Point &b)
  {
    return {{a.x[0] + b.x[0], a.x[1] + b.x[1], a.x[2] + b.x[2]}};
  }
  Point node(int i)
  {
    return {{nodeCoord[i][0], nodeCoord[i][1], nodeCoord[i][2]}};
  }
  Point faceCenter(int f)
  {
    Point p = {{0, 0, 0}};
    p.x[THex::faceAxes[f][0]] = (f & 1) ? 1 : -1;
    return p;
  }

  THex::Piece makePiece(int type, const std::vector<Point> &v)
  {
    THex::Piece p;
    p.type = type;
    p.numVertices = (int)v.size();
    for(std::size_t i = 0; i < v.size(); i++)
      for(int j = 0; j < 3; j++) p.vertices[i][j] = v[i].x[j];
    return p;
  }

  // 6 times the volume of a tetrahedron, a pyramid (base cycle, apex) or a
  // prism (bottom triangle, top triangle)
  int volume6(int type, const std::vector<Point> &v)
  {
    if(type == TYPE_TET) {
      Point a = sub(v[1], v[0]), b = sub(v[2], v[0]), c = sub(v[3], v[0]);
      return std::abs(det3(a.x, b.x, c.x));
    }
    if(type == TYPE_PYR) {
      Point a = sub(v[1], v[0]), b = sub(v[3], v[0]);
      Point c = sub(sub(add(v[4], v[4]), v[0]), v[2]);
      return std::abs(det3(a.x, b.x, c.x));
    }
    if(type == TYPE_PRI) {
      Point a = sub(v[1], v[0]), b = sub(v[2], v[0]), c = sub(v[3], v[0]);
      return 3 * std::abs(det3(a.x, b.x, c.x));
    }
    return 48;
  }

  // The pieces of a configuration. The cube is cut by the 6 possible kink
  // planes into 24 "elementary" tetrahedra (center O of the cube, center of a
  // face, two nodes of an edge of that face); the kink planes of the
  // configuration cut it into the cells of elementary tetrahedra connected
  // across the other planes. A cell is convex and contains O: it is the union
  // of the cones from O over its faces on the boundary of the cube, each a
  // square (pyramid), a half of a square (tetrahedron O + 3 nodes) or a quarter
  // (elementary tetrahedron); that decomposition is used for the cells that are
  // not a tetrahedron, an affine pyramid (parallelogram base) or an affine
  // prism. All coordinates are integers (-1, 0, 1) and all the tests exact.
  void computePieces(int code, std::vector<THex::Piece> &pieces)
  {
    pieces.clear();
    // the 4 edges of a face, as pairs of indices in faceNodes: a cycle
    static const int edges[4][2] = {{0, 1}, {1, 3}, {3, 2}, {2, 0}};
    int active = 0; // the kink planes of the configuration
    for(int f = 0; f < 6; f++) {
      const int state = code / pow3(f) % 3;
      if(state)
        active |= 1 << planeIndex(THex::faceAxes[f][1], THex::faceAxes[f][2],
                                  state == 2);
    }
    // union-find of the elementary tetrahedra 4 f + e, recording the active
    // planes on their boundary
    int parent[24], bounding[24];
    for(int i = 0; i < 24; i++) {
      parent[i] = i;
      bounding[i] = 0;
    }
    auto find = [&parent](int i) {
      while(parent[i] != i) i = parent[i] = parent[parent[i]];
      return i;
    };
    struct Neighbor {
      int i, j, plane;
    };
    std::vector<Neighbor> neighbors;
    for(int f = 0; f < 6; f++) {
      const int *fn = THex::faceNodes[f];
      for(int e = 0; e < 4; e++) {
        const int k0 = edges[e][0], k1 = edges[e][1];
        // the next one around face f, through the half diagonal from its
        // center to its node k1, on the plane of that diagonal
        const int s = k1 & 1, t = k1 >> 1;
        neighbors.push_back(
          {4 * f + e, 4 * f + (e + 1) % 4,
           planeIndex(THex::faceAxes[f][1], THex::faceAxes[f][2], s != t)});
        // the one of the other face through the edge, on the plane through O
        // and the edge (the two coordinates the ends of the edge share)
        const int v = fn[k0], w = fn[k1];
        int p[2], np = 0;
        for(int x = 0; x < 3; x++)
          if(nodeCoord[v][x] == nodeCoord[w][x]) p[np++] = x;
        const int plane =
          planeIndex(p[0], p[1], nodeCoord[v][p[0]] != nodeCoord[v][p[1]]);
        for(int g = 0; g < 6; g++) {
          if(g == f) continue;
          const int *gn = THex::faceNodes[g];
          for(int eg = 0; eg < 4; eg++) {
            const int a = gn[edges[eg][0]], b = gn[edges[eg][1]];
            if((a == v && b == w) || (a == w && b == v))
              neighbors.push_back({4 * f + e, 4 * g + eg, plane});
          }
        }
      }
    }
    for(const Neighbor &n : neighbors) {
      if(active & (1 << n.plane)) {
        bounding[n.i] |= 1 << n.plane;
        bounding[n.j] |= 1 << n.plane;
      }
      else
        parent[find(n.i)] = find(n.j);
    }

    const Point O = {{0, 0, 0}};
    int total = 0;
    auto addPiece = [&pieces, &total](int type, const std::vector<Point> &v) {
      pieces.push_back(makePiece(type, v));
      total += volume6(type, v);
    };
    for(int root = 0; root < 24; root++) {
      if(find(root) != root) continue;
      std::vector<int> members;
      int planes = 0;
      for(int i = 0; i < 24; i++) {
        if(find(i) != root) continue;
        members.push_back(i);
        planes |= bounding[i];
      }
      const int vol6 = 2 * (int)members.size(); // elementary: 6 vol = 2
      // the vertices of the cell: its nodes of the cube, the centers of faces
      // not on a diagonal between two of its nodes, O if its planes meet only
      // there (normals of rank 3)
      bool hasNode[8] = {false}, hasCenter[6] = {false};
      for(int i : members) {
        const int f = i / 4, e = i % 4;
        hasNode[THex::faceNodes[f][edges[e][0]]] = true;
        hasNode[THex::faceNodes[f][edges[e][1]]] = true;
        hasCenter[f] = true;
      }
      std::vector<Point> V;
      for(int i = 0; i < 8; i++)
        if(hasNode[i]) V.push_back(node(i));
      for(int f = 0; f < 6; f++) {
        const int *fn = THex::faceNodes[f];
        if(hasCenter[f] && !(hasNode[fn[0]] && hasNode[fn[3]]) &&
           !(hasNode[fn[1]] && hasNode[fn[2]]))
          V.push_back(faceCenter(f));
      }
      std::vector<int> pl;
      for(int q = 0; q < 6; q++)
        if(planes & (1 << q)) pl.push_back(q);
      bool pointed = false;
      for(std::size_t a = 0; a < pl.size() && !pointed; a++)
        for(std::size_t b = a + 1; b < pl.size() && !pointed; b++)
          for(std::size_t c = b + 1; c < pl.size() && !pointed; c++) {
            int na[3], nb[3], nc[3];
            planeNormal(pl[a], na);
            planeNormal(pl[b], nb);
            planeNormal(pl[c], nc);
            pointed = det3(na, nb, nc) != 0;
          }
      if(pointed) V.push_back(O);

      // a tetrahedron, an affine pyramid or an affine prism (checked by its
      // volume)?
      bool done = false;
      if(V.size() == 4 && volume6(TYPE_TET, V) == vol6) {
        addPiece(TYPE_TET, V);
        done = true;
      }
      else if(V.size() == 5) {
        static const int pairs[3][4] = {
          {0, 1, 2, 3}, {0, 2, 1, 3}, {0, 3, 1, 2}};
        for(int apex = 0; apex < 5 && !done; apex++) {
          std::vector<Point> B;
          for(int i = 0; i < 5; i++)
            if(i != apex) B.push_back(V[i]);
          for(int p = 0; p < 3 && !done; p++) {
            const int *q = pairs[p];
            // a parallelogram: the diagonals q0-q1 and q2-q3 bisect each other
            if(!(add(B[q[0]], B[q[1]]) == add(B[q[2]], B[q[3]]))) continue;
            const std::vector<Point> P = {B[q[0]], B[q[2]], B[q[1]], B[q[3]],
                                          V[apex]};
            if(volume6(TYPE_PYR, P) != vol6) continue;
            addPiece(TYPE_PYR, P);
            done = true;
          }
        }
      }
      else if(V.size() == 6) {
        for(int i = 0; i < 6 && !done; i++)
          for(int j = 0; j < 6 && !done; j++) {
            if(i == j) continue;
            const Point L = sub(V[j], V[i]);
            std::vector<Point> T;
            for(int a = 0; a < 6; a++)
              for(int b = 0; b < 6; b++)
                if(add(V[a], L) == V[b]) T.push_back(V[a]);
            if(T.size() != 3) continue;
            const std::vector<Point> P = {T[0],         T[1],
                                          T[2],         add(T[0], L),
                                          add(T[1], L), add(T[2], L)};
            if(volume6(TYPE_PRI, P) != vol6) continue;
            addPiece(TYPE_PRI, P);
            done = true;
          }
      }
      else if(V.size() == 8 && vol6 == 48) {
        addPiece(TYPE_HEX, V);
        done = true;
      }
      if(done) continue;

      // the cones from O over the faces of the cell on the boundary
      int quarters[6] = {0}; // the elementary tetrahedra of the cell by face
      for(int i : members) quarters[i / 4] |= 1 << (i % 4);
      for(int f = 0; f < 6; f++) {
        if(!quarters[f]) continue;
        const int *fn = THex::faceNodes[f];
        int n = 0, first = -1;
        for(int e = 0; e < 4; e++)
          if(quarters[f] & (1 << e)) {
            n++;
            if(first < 0 || !(quarters[f] & (1 << ((e + 3) % 4)))) first = e;
          }
        if(n == 4) {
          addPiece(TYPE_PYR,
                   {node(fn[0]), node(fn[1]), node(fn[3]), node(fn[2]), O});
        }
        else if(n == 2) { // the edges first and first + 1, around their node
          const int e1 = (first + 1) % 4;
          addPiece(TYPE_TET,
                   {O, node(fn[edges[first][0]]), node(fn[edges[first][1]]),
                    node(fn[edges[e1][1]])});
        }
        else if(n == 1) {
          addPiece(TYPE_TET, {O, faceCenter(f), node(fn[edges[first][0]]),
                              node(fn[edges[first][1]])});
        }
        else
          Msg::Error("THex: %d quarters of a face in a piece", n);
      }
    }
    if(total != 48)
      Msg::Error("THex: the pieces of configuration %d do not fill the "
                 "reference element",
                 code);
  }

  // the state of face f in a row of the table (-1 if the pair of nodes is not
  // a diagonal of the face)
  int rowState(const ClassRow &row, int f)
  {
    const int a = row.diagonals[f][0], b = row.diagonals[f][1];
    const int *fn = THex::faceNodes[f];
    if(a == b) return 0;
    if((a == fn[0] && b == fn[3]) || (a == fn[3] && b == fn[0])) return 1;
    if((a == fn[1] && b == fn[2]) || (a == fn[2] && b == fn[1])) return 2;
    return -1;
  }

  // the faces and edges of the element of class c (see THex::ClassInfo): those
  // of MHexahedron, a split face replaced by its two triangles, both oriented
  // as the face, and its diagonal added to the edges
  void computeTopology(THex::ClassInfo &c)
  {
    c.numEdges = 12;
    for(int e = 0; e < 12; e++)
      for(int j = 0; j < 2; j++) c.edges[e][j] = MHexahedron::edges_hexa(e, j);
    c.numFaces = 0;
    for(int h = 0; h < 6; h++) {
      int q[4], mask = 0;
      for(int j = 0; j < 4; j++) {
        q[j] = MHexahedron::faces_hexa(h, j);
        mask |= 1 << q[j];
      }
      int state = 0, d0 = -1, d1 = -1;
      for(int f = 0; f < 6; f++) {
        const int *fn = THex::faceNodes[f];
        if(mask != ((1 << fn[0]) | (1 << fn[1]) | (1 << fn[2]) | (1 << fn[3])))
          continue;
        state = c.states[f];
        d0 = (state == 1) ? fn[0] : fn[1];
        d1 = (state == 1) ? fn[3] : fn[2];
      }
      int *t0 = c.faces[c.numFaces++];
      if(!state) {
        for(int j = 0; j < 4; j++) t0[j] = q[j];
        continue;
      }
      int *t1 = c.faces[c.numFaces++];
      // the diagonal q0-q2 or q1-q3 of the cycle q
      const int k = (d0 == q[0] || d1 == q[0]) ? 0 : 1;
      const int tri[2][2][3] = {{{0, 1, 2}, {0, 2, 3}}, {{0, 1, 3}, {1, 2, 3}}};
      for(int j = 0; j < 3; j++) {
        t0[j] = q[tri[k][0][j]];
        t1[j] = q[tri[k][1][j]];
      }
      t0[3] = t1[3] = -1;
      c.edges[c.numEdges][0] = q[k];
      c.edges[c.numEdges][1] = q[k + 2];
      c.numEdges++;
    }
  }

  // all the tables, computed once
  struct Tables {
    int rotations[24][8]; // node i moves to the place of node rotations[g][i]
    int renumberings[24][8]; // the inverse: new node i = old node r[g][i]
    int classOfCode[729];
    int rotationOfCode[729];
    THex::ClassInfo classes[THex::numClasses];
    Tables()
    {
      // the rotations: signed permutations of the axes of determinant 1, axis
      // k mapped to axis perms[p][k], flipped if bit 2 - k of `flips' is set
      // (the order of the study, so that the first rotation onto the
      // representative of a symmetric class, hence the numbering of the nodes
      // of its THex, is the same)
      static const int perms[6][3] = {{0, 1, 2}, {0, 2, 1}, {1, 0, 2},
                                      {1, 2, 0}, {2, 0, 1}, {2, 1, 0}};
      int ng = 0;
      for(int p = 0; p < 6; p++) {
        for(int flips = 0; flips < 8; flips++) {
          int M[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
          for(int k = 0; k < 3; k++)
            M[perms[p][k]][k] = (flips & (4 >> k)) ? -1 : 1;
          const int c0[3] = {M[0][0], M[1][0], M[2][0]};
          const int c1[3] = {M[0][1], M[1][1], M[2][1]};
          const int c2[3] = {M[0][2], M[1][2], M[2][2]};
          if(det3(c0, c1, c2) != 1) continue;
          for(int i = 0; i < 8; i++) {
            int q[3];
            for(int x = 0; x < 3; x++)
              q[x] = M[x][0] * nodeCoord[i][0] + M[x][1] * nodeCoord[i][1] +
                     M[x][2] * nodeCoord[i][2];
            rotations[ng][i] = nodeAt(q);
            renumberings[ng][rotations[ng][i]] = i;
          }
          ng++;
        }
      }
      // the classes, from the table
      for(int k = 0; k < THex::numClasses; k++) {
        THex::ClassInfo &c = classes[k];
        c.index = k;
        c.type = MSH_THEX_F1_1 + k;
        c.name = classRows[k].name;
        c.typeName = std::string("THex ") + c.name;
        for(int f = 0; f < 6; f++) {
          c.states[f] = rowState(classRows[k], f);
          if(c.states[f] < 0) {
            Msg::Error("THex: %d-%d is not a diagonal of face %d (class %s)",
                       classRows[k].diagonals[f][0],
                       classRows[k].diagonals[f][1], f, c.name);
            c.states[f] = 0;
          }
        }
        c.code = THex::configurationCode(c.states);
        c.numConfigurations = 0;
        computeTopology(c);
        computePieces(c.code, c.pieces);
      }
      // the class of each configuration: the smallest of its images, and the
      // first rotation giving it
      classOfCode[0] = -1;
      rotationOfCode[0] = 0;
      for(int code = 1; code < 729; code++) {
        int best = -1, bestCode = 0;
        for(int g = 0; g < 24; g++) {
          const int c = moveConfiguration(code, rotations[g]);
          if(best < 0 || lessStates(c, bestCode)) {
            best = g;
            bestCode = c;
          }
        }
        classOfCode[code] = -1;
        rotationOfCode[code] = best;
        for(int k = 0; k < THex::numClasses; k++)
          if(classes[k].code == bestCode) classOfCode[code] = k;
        if(classOfCode[code] < 0)
          Msg::Error("THex: no class for configuration %d", code);
        else
          classes[classOfCode[code]].numConfigurations++;
      }
      for(int k = 0; k < THex::numClasses; k++)
        if(classOfCode[classes[k].code] != k)
          Msg::Error("THex: class %s is not its own representative",
                     classes[k].name);
    }
  };

  const Tables &tables()
  {
    static const Tables t;
    return t;
  }
} // namespace

const THex::ClassInfo *THex::getClass(int type)
{
  return isTHex(type) ? &tables().classes[type - MSH_THEX_F1_1] : nullptr;
}

const THex::ClassInfo &THex::getClassByIndex(int k)
{
  return tables().classes[k];
}

int THex::configurationCode(const int states[6])
{
  int code = 0;
  for(int f = 5; f >= 0; f--) code = 3 * code + states[f];
  return code;
}

void THex::canonical(int code, const ClassInfo *&c, const int *&renumbering)
{
  const Tables &t = tables();
  c = (t.classOfCode[code] < 0) ? nullptr : &t.classes[t.classOfCode[code]];
  renumbering = t.renumberings[t.rotationOfCode[code]];
}
