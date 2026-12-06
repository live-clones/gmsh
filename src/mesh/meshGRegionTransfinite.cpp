// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.
//
// Contributor(s):
//   Trevor S. Strickler
//   Michael Ermakov (ermakov@ipmnet.ru)
//

#include <map>
#include <set>
#include "GmshConfig.h"
#include "GmshMessage.h"
#include "meshGFace.h"
#include "GFace.h"
#include "GRegion.h"
#include "GEdge.h"
#include "GModel.h"
#include "GModelIO_GEO.h"
#include "MVertex.h"
#include "MTetrahedron.h"
#include "MHexahedron.h"
#include "MPrism.h"
#include "MFace.h"
#include "Context.h"

/*
  Transfinite volume meshes

                     a0   s0 s1  f0  s0 s1 s5 s4              s6
   s7        s6      a1   s1 s2  f1  s1 s2 s6 s5              *
     *-------*       a2   s3 s2  f2  s3 s2 s6 s7             /|\
     |\s4    |\      a3   s0 s3  f3  s0 s3 s7 s4            / | \
     | *-------* s5  a4   s4 s5  f4  s0 s1 s2 s3      s7/s4/  |s2\
     | |   s2| |     a5   s5 s6  f5  s4 s5 s6 s7          *---*---* s5
  s3 *-|-----* |     a6   s7 s6                           |  / \  |
      \|      \|     a7   s4 s7                           | /   \ |
       *-------*     a8   s0 s4                           |/     \|
 v w  s0       s1    a9   s1 s5                           *-------*
  \|                 a10  s2 s6                  v w    s3/s0     s1
   *--u              a11  s3 s7                   \|
                                                   *--u
  Important limitations:

  - only works with 5- or 6-face volumes

  - the faces have to be meshed with the 2D transfinite algorithm

  - the definition of a 5-face volume has to follow the ordering given
    in the figure above (degenerescence has to be along s0,s4)

  - meshing a volume with prisms or tetrahedra assumes that the
    triangular mesh is consistent with the volume mesh: there is no
    coherence check in the volume algorithm to ensure that edges will
    match.
*/

// The transfinite interpolation at (u, v, w) in a hexahedron, from the nodes
// at (u, v, w) on its faces f, at u, v or w on its edges c, and its corners s
// (all numbered from 0 as in the figure)
static MVertex *transfiniteHex(GRegion *gr, MVertex *const f[6],
                               MVertex *const c[12], MVertex *const s[8],
                               double u, double v, double w)
{
  double xyz[3];
  for(int d = 0; d < 3; d++) {
    auto F = [&](int i) { return f[i]->point()[d]; };
    auto C = [&](int i) { return c[i]->point()[d]; };
    auto S = [&](int i) { return s[i]->point()[d]; };
    xyz[d] = (1 - u) * F(3) + u * F(1) + (1 - v) * F(0) + v * F(2) +
             (1 - w) * F(4) + w * F(5) -
             ((1 - u) * (1 - v) * C(8) + (1 - u) * v * C(11) +
              u * (1 - v) * C(9) + u * v * C(10)) -
             ((1 - v) * (1 - w) * C(0) + (1 - v) * w * C(4) +
              v * (1 - w) * C(2) + v * w * C(6)) -
             ((1 - u) * (1 - w) * C(3) + (1 - w) * u * C(1) +
              w * (1 - u) * C(7) + u * w * C(5)) +
             (1 - u) * (1 - v) * (1 - w) * S(0) + u * (1 - v) * (1 - w) * S(1) +
             u * v * (1 - w) * S(2) + (1 - u) * v * (1 - w) * S(3) +
             (1 - u) * (1 - v) * w * S(4) + u * (1 - v) * w * S(5) +
             u * v * w * S(6) + (1 - u) * v * w * S(7);
  }
  return new MVertex(xyz[0], xyz[1], xyz[2], gr);
}

class GOrientedTransfiniteFace {
private:
  GFace *_gf;
  int _ll, _hh;
  int _permutation, _index;
  std::vector<MVertex *> _list;

public:
  GOrientedTransfiniteFace()
    : _gf(nullptr), _ll(0), _hh(0), _permutation(-1), _index(-1)
  {
  }
  GOrientedTransfiniteFace(GFace *gf, std::vector<MVertex *> &corners)
    : _gf(gf), _ll(0), _hh(0), _permutation(-1), _index(-1)
  {
    _ll = gf->transfinite_vertices.size() - 1;
    if(_ll <= 0) return;
    _hh = gf->transfinite_vertices[0].size() - 1;
    if(_hh <= 0) return;
    Msg::Debug("Surface %d: L = %d  H = %d", gf->tag(), _ll, _hh);

    // get the corners of the transfinite volume interpolation
    std::vector<MVertex *> s(8);
    if(corners.size() == 8) {
      for(int i = 0; i < 8; i++) s[i] = corners[i];
    }
    else if(corners.size() == 6) {
      s[0] = corners[0];
      s[1] = corners[1];
      s[2] = corners[2];
      s[3] = corners[0];
      s[4] = corners[3];
      s[5] = corners[4];
      s[6] = corners[5];
      s[7] = corners[3];
    }
    else
      return;

    // get the corners of the transfinite surface mesh
    std::vector<MVertex *> c(4);
    if(_gf->meshAttributes.corners.empty() ||
       _gf->meshAttributes.corners.size() == 4) {
      c[0] = _gf->transfinite_vertices[0][0];
      c[1] = _gf->transfinite_vertices[_ll][0];
      c[2] = _gf->transfinite_vertices[_ll][_hh];
      c[3] = _gf->transfinite_vertices[0][_hh];
    }
    else if(_gf->meshAttributes.corners.size() == 3) {
      c[0] = _gf->transfinite_vertices[0][0];
      c[1] = _gf->transfinite_vertices[_ll][0];
      c[2] = _gf->transfinite_vertices[_ll][_hh];
      c[3] = _gf->transfinite_vertices[0][0];
    }
    else
      return;

    // map the surface mesh onto the canonical transfinite hexahedron
    int faces[] = {0, 1, 5, 4, 1, 2, 6, 5, 3, 2, 6, 7,
                   0, 3, 7, 4, 0, 1, 2, 3, 4, 5, 6, 7};
    int permutations[] = {0, 1, 2, 3, 1, 2, 3, 0, 2, 3, 0, 1, 3, 0, 1, 2,
                          3, 2, 1, 0, 2, 1, 0, 3, 1, 0, 3, 2, 0, 3, 2, 1};
    for(int p = 0; p < 8; p++) {
      for(int f = 0; f < 6; f++) {
        if(s[faces[4 * f + 0]] == c[permutations[4 * p + 0]] &&
           s[faces[4 * f + 1]] == c[permutations[4 * p + 1]] &&
           s[faces[4 * f + 2]] == c[permutations[4 * p + 2]] &&
           s[faces[4 * f + 3]] == c[permutations[4 * p + 3]]) {
          _index = f;
          _permutation = p;
          break;
        }
      }
    }
    Msg::Debug("Found canonical face index %d  (permutation = %d)", _index,
               _permutation);
    for(int i = 0; i <= _ll; i++)
      for(int j = 0; j <= _hh; j++)
        _list.push_back(_gf->transfinite_vertices[i][j]);
  }
  GFace *getSurface() { return _gf; }
  // returns the index of the face in the reference hexahedron
  int index() const { return _index; }
  int recombined() const
  {
    // a periodic copy has the mesh of its master
    GFace *gf = dynamic_cast<GFace *>(_gf->getMeshMaster());
    if(!gf) gf = _gf;
    return CTX::instance()->mesh.recombineAll || gf->meshAttributes.recombine;
  }
  // returns the number or points in the transfinite mesh in both
  // parameter directions
  int getNumU() { return (_permutation % 2) ? _hh + 1 : _ll + 1; }
  int getNumV() { return (_permutation % 2) ? _ll + 1 : _hh + 1; }
  // returns the (i,j) vertex in the face, i and j being defined in
  // the coordinate system of the reference transfinite hexahedron
  MVertex *getVertex(int i, int j)
  {
    int index = -1, m = i, n = j, M = getNumU(), N = getNumV();
    switch(_permutation) {
    case 0: index = (n + N * m); break;
    case 1: index = (M * N - M * (n + 1) + m); break;
    case 2: index = (M * N - (n + N * m) - 1); break;
    case 3: index = (M + n * M - m - 1); break;
    case 4: index = (N + m * N - n - 1); break;
    case 5: index = (M * N - (m + M * n) - 1); break;
    case 6: index = (M * N - N * (m + 1) + n); break;
    case 7: index = (m + M * n); break;
    }
    MVertex *v = nullptr;
    if(index >= 0 && index < (int)_list.size()) v = _list[index];
    if(index < 0 || index >= (int)_list.size() || !v) {
      Msg::Error("Wrong node index in transfinite mesh of surface %d: "
                 "m=%d n=%d M=%d N=%d perm=%d",
                 _gf->tag(), m, n, M, N, _permutation);
      return _list[0];
    }
    return v;
  }
};

void findTransfiniteCorners(GRegion *gr, std::vector<MVertex *> &corners)
{
  if(gr->meshAttributes.corners.size()) {
    // corners have been specified explicitly
    for(std::size_t i = 0; i < gr->meshAttributes.corners.size(); i++)
      corners.push_back(gr->meshAttributes.corners[i]->mesh_vertices[0]);
  }
  else {
    // try to find the corners automatically
    std::vector<GFace *> faces = gr->faces();
    GFace *gf = nullptr;
    if(faces.size() == 6) {
      // any face will do as a starting face
      gf = faces.front();
    }
    else if(faces.size() == 5) {
      // we need to start with a triangular face
      auto found_it = std::find_if(begin(faces), end(faces), [](GFace *face) {
        return face->edges().size() == 3 ||
               face->meshAttributes.corners.size() == 3;
      });
      if(found_it != end(faces)) { gf = *found_it; }
    }
    if(gf) {
      std::vector<GEdge *> redges = gr->edges();
      for(auto *fedge : gf->edges()) {
        const auto found_it = std::find(begin(redges), end(redges), fedge);
        if(found_it != end(redges)) { redges.erase(found_it); }
      }
      findTransfiniteCorners(gf, corners);
      std::size_t N = corners.size();
      // the opposite corner of each corner of the starting face is at the
      // other end of a curve leaving it, which is not a corner of the starting
      // face itself (in a defective model, two curves can join the same two
      // corners of a face, and one of them is then not in gf->edges(), #2918)
      auto onStartFace = [&](MVertex *v) {
        return std::find(corners.begin(), corners.begin() + N, v) !=
               corners.begin() + N;
      };
      for(std::size_t i = 0; i < N; i++) {
        for(auto it = redges.begin(); it != redges.end(); it++) {
          MVertex *v0 = (*it)->getBeginVertex()->mesh_vertices[0];
          MVertex *v1 = (*it)->getEndVertex()->mesh_vertices[0];
          MVertex *other = (v0 == corners[i]) ? v1 :
                           (v1 == corners[i]) ? v0 :
                                                nullptr;
          if(other && !onStartFace(other)) {
            corners.push_back(other);
            break;
          }
        }
      }
    }
  }
}

// The elements of a transfinite volume are split along fixed diagonals, which
// need not be those of the triangles of its surfaces (they depend on the
// arrangement of each surface): warn about the surfaces whose elements are not
// faces of the volume elements
static void checkBoundary(GRegion *gr)
{
  std::set<MFace, MFaceLessThan> faces;
  for(std::size_t i = 0; i < gr->getNumMeshElements(); i++) {
    MElement *e = gr->getMeshElement(i);
    for(int j = 0; j < e->getNumFaces(); j++) faces.insert(e->getFace(j));
  }
  for(GFace *gf : gr->faces()) {
    for(std::size_t i = 0; i < gf->getNumMeshElements(); i++) {
      MElement *e = gf->getMeshElement(i);
      if(!faces.count(e->getFace(0))) {
        Msg::Warning("Transfinite volume %d does not match the mesh of surface "
                     "%d: change its arrangement, or recombine it",
                     gr->tag(), gf->tag());
        break;
      }
    }
  }
}

int MeshTransfiniteVolume(GRegion *gr)
{
  if(gr->meshAttributes.method != MESH_TRANSFINITE) return 0;

  Msg::Info("Meshing volume %d (Transfinite)", gr->tag());

  std::vector<GFace *> faces = gr->faces();
  if(faces.size() != 5 && faces.size() != 6) {
    Msg::Error("Transfinite algorithm only available for volumes bounded by "
               "5 or 6 surfaces");
    return 0;
  }

  // make sure that all bounding edges have begin/end points: everything in here
  // depends on it
  const std::vector<GEdge *> &edges = gr->edges();
  for(auto it = edges.begin(); it != edges.end(); it++) {
    if(!(*it)->getBeginVertex() || !(*it)->getEndVertex()) {
      Msg::Error("Transfinite algorithm cannot be applied to volume with bounding "
                 "curve %d without begin or end point",
                 (*it)->tag());
      return 0;
    }
  }

  std::vector<MVertex *> corners;
  findTransfiniteCorners(gr, corners);
  // (6 corners for 5 faces, 8 for 6)
  if(corners.size() != 2 * faces.size() - 4) {
    Msg::Error("Transfinite volume %d has %zu surfaces but %zu corners",
               gr->tag(), faces.size(), corners.size());
    return 0;
  }

  std::vector<GOrientedTransfiniteFace> orientedFaces(6);
  for(auto it = faces.begin(); it != faces.end(); ++it) {
    GOrientedTransfiniteFace f(*it, corners);
    if(f.index() < 0) {
      Msg::Error("Incompatible surface %d in transfinite volume %d",
                 (*it)->tag(), gr->tag());
      return 0;
    }
    else if(orientedFaces[f.index()].getSurface()) {
      Msg::Error("Surfaces %d and %d mapped to the same index in transfinite "
                 "volume %d",
                 orientedFaces[f.index()].getSurface()->tag(), (*it)->tag(),
                 gr->tag());
      return 0;
    }
    orientedFaces[f.index()] = f;
  }

  int N_i = orientedFaces[4].getNumU();
  int N_j = orientedFaces[4].getNumV();
  int N_k = orientedFaces[1].getNumV();

  std::vector<double> lengths_i, lengths_j, lengths_k;
  double L_i = 0., L_j = 0., L_k = 0.;
  lengths_i.push_back(0.);
  lengths_j.push_back(0.);
  lengths_k.push_back(0.);
  for(int i = 0; i < N_i - 1; i++) {
    MVertex *v1 = orientedFaces[4].getVertex(i, 0);
    MVertex *v2 = orientedFaces[4].getVertex(i + 1, 0);
    L_i += v1->distance(v2);
    lengths_i.push_back(L_i);
  }
  for(int i = 0; i < N_j - 1; i++) {
    MVertex *v1 = orientedFaces[1].getVertex(i, 0);
    MVertex *v2 = orientedFaces[1].getVertex(i + 1, 0);
    L_j += v1->distance(v2);
    lengths_j.push_back(L_j);
  }
  for(int i = 0; i < N_k - 1; i++) {
    MVertex *v1 = orientedFaces[1].getVertex(0, i);
    MVertex *v2 = orientedFaces[1].getVertex(0, i + 1);
    L_k += v1->distance(v2);
    lengths_k.push_back(L_k);
  }

  // create points using transfinite interpolation

  // the triangular faces of a 5-face volume meshed with the 3-sided surface
  // algorithm (Mesh.TransfiniteTri) only have nodes (i, j) with j < i, the
  // node (i, i) of the slanted side standing for all j >= i
  bool tri = false;
  for(int f = 0; f < 6; f++)
    if(faces.size() == 5 && orientedFaces[f].getSurface() &&
       orientedFaces[f].getSurface()->meshAttributes.transfinite3)
      tri = true;

  MVertex *const sv[8] = {orientedFaces[4].getVertex(0, 0),
                          orientedFaces[4].getVertex(N_i - 1, 0),
                          orientedFaces[4].getVertex(N_i - 1, N_j - 1),
                          orientedFaces[4].getVertex(0, N_j - 1),
                          orientedFaces[5].getVertex(0, 0),
                          orientedFaces[5].getVertex(N_i - 1, 0),
                          orientedFaces[5].getVertex(N_i - 1, N_j - 1),
                          orientedFaces[5].getVertex(0, N_j - 1)};

  std::vector<std::vector<std::vector<MVertex *> > > &tab(
    gr->transfinite_vertices);
  tab.resize(N_i);
  for(int i = 0; i < N_i; i++) {
    tab[i].resize(N_j);
    for(int j = 0; j < N_j; j++) { tab[i][j].resize(N_k); }
  }

  for(int i = 0; i < N_i; i++) {
    double u = lengths_i[i] / L_i;

    for(int j = 0; j < N_j; j++) {
      double v = lengths_j[j] / L_j;

      MVertex *c[12], *f[6];
      c[0] = orientedFaces[4].getVertex(i, 0);
      c[1] = orientedFaces[4].getVertex(N_i - 1, j);
      c[2] = orientedFaces[4].getVertex(i, N_j - 1);
      c[3] = orientedFaces[4].getVertex(0, j);
      c[4] = orientedFaces[5].getVertex(i, 0);
      c[5] = orientedFaces[5].getVertex(N_i - 1, j);
      c[6] = orientedFaces[5].getVertex(i, N_j - 1);
      c[7] = orientedFaces[5].getVertex(0, j);
      f[4] = orientedFaces[4].getVertex(i, j);
      f[5] = orientedFaces[5].getVertex(i, j);

      for(int k = 0; k < N_k; k++) {
        double w = lengths_k[k] / L_k;

        c[8] = orientedFaces[0].getVertex(0, k);
        c[9] = orientedFaces[0].getVertex(N_i - 1, k);
        c[10] = orientedFaces[2].getVertex(N_i - 1, k);
        c[11] = orientedFaces[2].getVertex(0, k);
        f[0] = orientedFaces[0].getVertex(i, k);
        f[1] = orientedFaces[1].getVertex(j, k);
        f[2] = orientedFaces[2].getVertex(i, k);
        // (the degenerate face of a 5-face volume is the edge s0 s4)
        f[3] = (corners.size() == 8) ? orientedFaces[3].getVertex(j, k) : c[8];

        if(tri && j >= i && i && k && k != N_k - 1 && i != N_i - 1)
          tab[i][j][k] = f[2]; // (on the slanted lateral face)
        else if(i && j && k && i != N_i - 1 && j != N_j - 1 && k != N_k - 1) {
          MVertex *newv = transfiniteHex(gr, f, c, sv, u, v, w);
          gr->mesh_vertices.push_back(newv);
          tab[i][j][k] = newv;
        }
        else if(!i)
          tab[i][j][k] = f[3];
        else if(!j)
          tab[i][j][k] = f[0];
        else if(!k)
          tab[i][j][k] = f[4];
        else if(i == N_i - 1)
          tab[i][j][k] = f[1];
        else if(j == N_j - 1)
          tab[i][j][k] = f[2];
        else
          tab[i][j][k] = f[5];
      }
    }
  }

  // create elements: the nodes of cell (i, j, k) are numbered as the corners
  // of a hexahedron (0 to 3 at k, 4 to 7 at k + 1, see the figure), and each
  // pattern lists the elements of a cell by their nodes in the cell
  using pattern = std::vector<std::vector<int>>;
  static const pattern hex = {{0, 1, 2, 3, 4, 5, 6, 7}};
  static const pattern prisms01 = {{0, 1, 3, 4, 5, 7}, {2, 3, 1, 6, 7, 5}};
  static const pattern prisms02 = {{0, 1, 4, 3, 2, 7}, {5, 4, 1, 6, 7, 2}};
  static const pattern prisms13 = {{1, 2, 5, 0, 3, 4}, {6, 5, 2, 7, 4, 3}};
  static const pattern prism4 = {{0, 1, 2, 4, 5, 6}};
  static const pattern prisms34 = {{0, 3, 2, 4, 7, 6}, {0, 1, 2, 4, 5, 6}};
  static const pattern tets6 = {{0, 1, 3, 4}, {1, 3, 4, 5}, {4, 5, 3, 7},
                                {1, 3, 5, 2}, {3, 7, 5, 2}, {5, 7, 6, 2}};
  static const pattern tets3 = {{0, 1, 2, 4}, {1, 2, 4, 5}, {4, 6, 5, 2}};
  static const pattern tets3b = {{0, 1, 2, 4}, {1, 2, 4, 5}, {4, 5, 2, 6}};
  static const pattern tets6b = {{0, 3, 4, 2}, {3, 7, 4, 2}, {4, 7, 6, 2},
                                 {0, 1, 2, 4}, {1, 2, 4, 5}, {4, 5, 2, 6}};
  auto addCell = [&](const pattern &p, int i, int j, int k) {
    MVertex *n[8] = {tab[i][j][k],
                     tab[i + 1][j][k],
                     tab[i + 1][j + 1][k],
                     tab[i][j + 1][k],
                     tab[i][j][k + 1],
                     tab[i + 1][j][k + 1],
                     tab[i + 1][j + 1][k + 1],
                     tab[i][j + 1][k + 1]};
    for(auto &e : p) {
      if(e.size() == 8)
        gr->hexahedra.push_back(new MHexahedron(n[e[0]], n[e[1]], n[e[2]],
                                                n[e[3]], n[e[4]], n[e[5]],
                                                n[e[6]], n[e[7]]));
      else if(e.size() == 6)
        gr->prisms.push_back(
          new MPrism(n[e[0]], n[e[1]], n[e[2]], n[e[3]], n[e[4]], n[e[5]]));
      else
        gr->tetrahedra.push_back(
          new MTetrahedron(n[e[0]], n[e[1]], n[e[2]], n[e[3]]));
    }
  };

  // which faces are recombined (face 3 is missing in a 5-face volume)
  bool r[6];
  for(int f = 0; f < 6; f++)
    r[f] = orientedFaces[f].getSurface() && orientedFaces[f].recombined();
  const bool all = r[0] && r[1] && r[2] && r[4] && r[5];
  const bool none = !r[0] && !r[1] && !r[2] && !r[4] && !r[5];
  const bool sides = r[0] && r[1] && r[2] && !r[4] && !r[5];

  const pattern *p = nullptr, *first = nullptr;
  if(faces.size() == 6) {
    if(all && r[3])
      p = &hex;
    else if(!r[0] && r[1] && !r[2] && r[3] && r[4] && r[5])
      p = &prisms02;
    else if(r[0] && !r[1] && r[2] && !r[3] && r[4] && r[5])
      p = &prisms13;
    else if(sides && r[3])
      p = &prisms01;
    else if(none && !r[3])
      p = &tets6;
    first = p;
  }
  else {
    // the first column of cells (i = 0, or on the diagonal i = j with the
    // 3-sided surface algorithm), whose nodes s0 and s4 are degenerate
    if(!tri) {
      if(all || sides) {
        first = &prism4;
        p = all ? &hex : &prisms01;
      }
      else if(none) {
        first = &tets3;
        p = &tets6;
      }
    }
    else {
      // (recombined, the triangular faces have quadrangles away from their
      // slanted side only with the Right arrangement)
      auto right = [&](int f) {
        return orientedFaces[f]
                 .getSurface()
                 ->meshAttributes.transfiniteArrangement == 1;
      };
      if(r[0] && r[1] && r[2] && !r[4] && !r[5]) {
        first = &prism4;
        p = &prisms34;
      }
      else if(r[0] && r[1] && r[2] && r[4] && r[5]) {
        if(!right(4) || !right(5)) {
          Msg::Error("Transfinite volume %d: its recombined 3-sided surfaces "
                     "need the Right arrangement",
                     gr->tag());
          return 0;
        }
        first = &prism4;
        p = &hex;
      }
      else if(none) {
        first = &tets3b;
        p = &tets6b;
      }
    }
    if(tri && p) {
      for(int i = 0; i < N_i - 1; i++)
        for(int k = 0; k < N_k - 1; k++) addCell(*first, i, i, k);
      for(int i = 1; i < N_i - 1; i++)
        for(int j = 0; j < i; j++)
          for(int k = 0; k < N_k - 1; k++) addCell(*p, i, j, k);
      checkBoundary(gr);
      return 1;
    }
  }
  if(!p) {
    Msg::Error("Wrong surface recombination in transfinite volume %d",
               gr->tag());
    return 0;
  }
  for(int i = 0; i < N_i - 1; i++)
    for(int j = 0; j < N_j - 1; j++)
      for(int k = 0; k < N_k - 1; k++) addCell(i ? *p : *first, i, j, k);
  checkBoundary(gr);
  return 1;
}

// the Euler characteristic of the boundary of a volume (2 for a ball)
static int eulerCharacteristic(GRegion *gr)
{
  std::set<GVertex *> vertices;
  std::set<GEdge *> edges;
  for(GFace *gf : gr->faces()) {
    for(GEdge *ge : gf->edges()) {
      edges.insert(ge);
      vertices.insert(ge->getBeginVertex());
      vertices.insert(ge->getEndVertex());
    }
  }
  return int(vertices.size()) - int(edges.size()) + int(gr->faces().size());
}

void MeshSetTransfiniteAutomatic(
  GModel *m, const std::vector<std::pair<int, int>> &dimTags,
  double cornerAngle, bool recombine)
{
  Msg::Info("Setting automatic transfinite constraints (corner angle=%.3f,"
            " recombine=%i)...",
            cornerAngle, int(recombine));

  // the 4-sided surfaces, given or of the given volumes (all if none given)
  std::set<GFace *> faces;
  if(dimTags.empty()) {
    for(auto it = m->firstFace(); it != m->lastFace(); ++it)
      if((*it)->edges().size() == 4) faces.insert(*it);
  }
  for(auto &dt : dimTags) {
    if(dt.first == 2) {
      GFace *gf = m->getFaceByTag(dt.second);
      if(!gf) {
        Msg::Error("Unknown surface %d", dt.second);
        continue;
      }
      if(gf->edges().size() == 4) faces.insert(gf);
    }
    else if(dt.first == 3) {
      GRegion *gr = m->getRegionByTag(dt.second);
      if(!gr) {
        Msg::Error("Unknown volume %d", dt.second);
        continue;
      }
      for(GFace *gf : gr->faces())
        if(gf->edges().size() == 4) faces.insert(gf);
    }
  }

  std::set<GRegion *> regions;
  if(dimTags.empty()) {
    for(auto it = m->firstRegion(); it != m->lastRegion(); ++it)
      regions.insert(*it);
  }
  for(auto &dt : dimTags) {
    if(dt.first != 3) continue;
    GRegion *gr = m->getRegionByTag(dt.second);
    if(gr) regions.insert(gr);
  }

  // the entities already transfinite, i.e. set by the user, are left alone
  std::set<GEntity *> user;
  for(GFace *gf : faces) {
    if(gf->meshAttributes.method == MESH_TRANSFINITE) user.insert(gf);
    for(GEdge *ge : gf->edges())
      if(ge->meshAttributes.method == MESH_TRANSFINITE) user.insert(ge);
  }
  for(GRegion *gr : regions)
    if(gr->meshAttributes.method == MESH_TRANSFINITE) user.insert(gr);

  // the chords, the averaged number of points on each chord and the
  // transfinite attributes of the surfaces; then the 6-sided volumes (balls)
  // whose surfaces are all transfinite
  MeshSetTransfiniteFacesAutomatic(faces, cornerAngle, recombine);
  std::size_t nr = 0;
  for(GRegion *gr : regions) {
    if(user.count(gr)) continue;
    if(gr->faces().size() != 6 || eulerCharacteristic(gr) != 2) continue;
    bool transfinite = true;
    for(GFace *gf : gr->faces()) {
      if(gf->meshAttributes.method != MESH_TRANSFINITE) {
        transfinite = false;
        break;
      }
    }
    if(transfinite) {
      gr->meshAttributes.method = MESH_TRANSFINITE;
      nr += 1;
    }
  }
  if(nr > 0) Msg::Info("Transfinite constraints set on %lu volumes", nr);

  // the constraints of the entities of the built-in kernel are also stored
  // in its internals, which set them again when synchronized (e.g. at the
  // end of a .geo file)
  GEO_Internals *geo = m->getGEOInternals();
  for(GFace *gf : faces) {
    if(user.count(gf) || gf->meshAttributes.method != MESH_TRANSFINITE ||
       gf->getNativeType() != GEntity::GmshModel)
      continue;
    for(GEdge *ge : gf->edges())
      if(!user.count(ge) && ge->meshAttributes.method == MESH_TRANSFINITE &&
         ge->getNativeType() == GEntity::GmshModel)
        geo->setTransfiniteLine(ge->tag(),
                                ge->meshAttributes.nbPointsTransfinite,
                                ge->meshAttributes.typeTransfinite,
                                ge->meshAttributes.coeffTransfinite);
    geo->setTransfiniteSurface(
      gf->tag(), gf->meshAttributes.transfiniteArrangement, std::vector<int>());
    if(gf->meshAttributes.recombine)
      geo->setRecombine(2, gf->tag(), gf->meshAttributes.recombineAngle);
  }
  for(GRegion *gr : regions)
    if(!user.count(gr) && gr->meshAttributes.method == MESH_TRANSFINITE &&
       gr->getNativeType() == GEntity::GmshModel)
      geo->setTransfiniteVolume(gr->tag(), std::vector<int>());
  Msg::Info("Done setting automatic transfinite constraints");
}
