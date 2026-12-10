// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <vector>
#include "meshTHex.h"
#include "GModel.h"
#include "GmshMessage.h"
#include "OS.h"
#include "MHexahedron.h"
#include "MTHexahedron.h"
#include "MTetrahedron.h"
#include "MPyramid.h"
#include "MPrism.h"
#include "MTrihedron.h"
#include "MeshKeys.h"
#include "THex.h"
#include "robin_hood.h"

namespace {

  typedef meshKeys::FaceKey Key;
  typedef meshKeys::FaceHash Hash;

  struct Trihedron {
    MTrihedron *t;
    int found; // bit w: triangle w of the two splits found (see below)
    bool absorbed;
  };

  // the nodes of the elements marked (MVertex::_index 1) among the n first
  int marked(MElement *e, int n)
  {
    int m = 0;
    for(int k = 0; k < n; k++)
      if(e->getVertex(k)->getIndex() == 1) m |= 1 << k;
    return m;
  }

  // the THex of h (a hexahedron or a THex) for the configuration `states',
  // with its tag, partition and visibility
  MTHexahedron *makeTHex(MHexahedron *h, const int states[6])
  {
    const THex::ClassInfo *c;
    const int *renumbering;
    THex::canonical(THex::configurationCode(states), c, renumbering);
    std::vector<MVertex *> v(8);
    for(int i = 0; i < 8; i++) v[i] = h->getVertex(renumbering[i]);
    MTHexahedron *e =
      new MTHexahedron(v, c->type, h->getNum(), h->getPartition());
    e->setVisibility(h->getVisibility());
    return e;
  }

} // namespace

// The work is two passes over the elements: one over the tetrahedra (and
// pyramids, prisms) for the diagonals of the trihedra, one over the hexahedra
// and the THex for their configurations. The nodes of the trihedra are marked
// first (in MVertex::_index, as in
// MakeHybridHexTetMeshConformalThroughTriHedron), and only the faces with all
// their nodes marked are looked up in the (flat) hash tables of the trihedra
// and of their triangles. The class and the renumbering of a configuration are
// a lookup in the table of the 729 configurations (THex::canonical()).
std::size_t CreateTHex(GModel *gm)
{
  const double w0 = TimeOfDay();

  // the overlaps would keep the hexahedra replaced here
  if(!gm->getOverlapManagers().empty()) {
    Msg::Error("Making THex in a mesh with overlaps is not supported yet");
    return 0;
  }

  // the trihedra
  std::vector<Trihedron> trihedra;
  for(auto it = gm->firstRegion(); it != gm->lastRegion(); ++it)
    for(MTrihedron *t : (*it)->trihedra) trihedra.push_back({t, 0, false});
  if(trihedra.empty()) return 0;

  // first order elements only (the THex are first order elements)
  for(auto it = gm->firstRegion(); it != gm->lastRegion(); ++it) {
    GRegion *gr = *it;
    if((gr->hexahedra.size() &&
        gr->hexahedra.front()->getPolynomialOrder() > 1) ||
       (gr->tetrahedra.size() &&
        gr->tetrahedra.front()->getPolynomialOrder() > 1)) {
      Msg::Error("THex are first order elements: the mesh must be of order 1 "
                 "to make them");
      return 0;
    }
  }

  // their nodes marked 1, all the other nodes 0
  std::vector<GEntity *> entities;
  gm->getEntities(entities);
  for(GEntity *ge : entities)
    for(MVertex *v : ge->mesh_vertices) v->setIndex(0);
  for(const Trihedron &t : trihedra)
    for(int j = 0; j < 4; j++) t.t->getVertex(j)->setIndex(1);

  // the trihedra by their quadrangle, and the triangles of their two splits:
  // along the diagonal 1-3 of the trihedron (that of its definition,
  // MTrihedron::faces_trihedron), then along 0-2
  robin_hood::unordered_flat_map<Key, std::size_t, Hash> quads, triangles;
  quads.reserve(trihedra.size());
  triangles.reserve(4 * trihedra.size());
  static const int split[4][3] = {{0, 1, 3}, {1, 2, 3}, {0, 1, 2}, {0, 2, 3}};
  for(std::size_t i = 0; i < trihedra.size(); i++) {
    MVertex *v[4];
    for(int j = 0; j < 4; j++) v[j] = trihedra[i].t->getVertex(j);
    if(!quads.insert({Key(v, 4), i}).second) {
      Msg::Warning("Two trihedra on the quadrangle %zu %zu %zu %zu",
                   v[0]->getNum(), v[1]->getNum(), v[2]->getNum(),
                   v[3]->getNum());
      continue;
    }
    for(int w = 0; w < 4; w++) {
      MVertex *tri[3] = {v[split[w][0]], v[split[w][1]], v[split[w][2]]};
      triangles[Key(tri, 3)] = 4 * i + w;
    }
  }

  // the diagonals: the triangles of the split that are faces of the elements
  // on the other side of the trihedra
  auto lookTriangles = [&](MElement *e, int numVertices, int numFaces,
                           int (*face)(const int, const int)) {
    const int m = marked(e, numVertices);
    if(!m) return;
    for(int f = 0; f < numFaces; f++) {
      if(face(f, 3) >= 0) continue; // a quadrangle
      const int fm = (1 << face(f, 0)) | (1 << face(f, 1)) | (1 << face(f, 2));
      if((m & fm) != fm) continue;
      MVertex *tri[3] = {e->getVertex(face(f, 0)), e->getVertex(face(f, 1)),
                         e->getVertex(face(f, 2))};
      auto it = triangles.find(Key(tri, 3));
      if(it != triangles.end())
        trihedra[it->second / 4].found |= 1 << (it->second % 4);
    }
  };
  auto tetFace = [](const int f, const int j) {
    return j < 3 ? MTetrahedron::faces_tetra(f, j) : -1;
  };
  for(auto it = gm->firstRegion(); it != gm->lastRegion(); ++it) {
    GRegion *gr = *it;
    for(MTetrahedron *e : gr->tetrahedra) lookTriangles(e, 4, 4, tetFace);
    for(MPyramid *e : gr->pyramids)
      lookTriangles(e, 5, 5, MPyramid::faces_pyramid);
    for(MPrism *e : gr->prisms) lookTriangles(e, 6, 5, MPrism::faces_prism);
  }
  std::size_t noDiagonal = 0;
  for(Trihedron &t : trihedra) {
    if((t.found & 3) == 3)
      t.found = 1; // diagonal 1-3
    else if((t.found & 12) == 12)
      t.found = 2; // diagonal 0-2
    else {
      t.found = 0;
      noDiagonal++;
    }
  }

  // the states of the faces of h (a hexahedron or a THex) behind trihedra with
  // a diagonal, which these absorb; false if there is none
  int faceMask[6];
  for(int f = 0; f < 6; f++) {
    faceMask[f] = 0;
    for(int j = 0; j < 4; j++) faceMask[f] |= 1 << THex::faceNodes[f][j];
  }
  std::size_t inconsistent = 0;
  auto splitFaces = [&](MHexahedron *h, int states[6]) {
    const int m = marked(h, 8);
    bool split = false;
    for(int f = 0; f < 6; f++) {
      states[f] = 0;
      if((m & faceMask[f]) != faceMask[f]) continue;
      const int *fn = THex::faceNodes[f];
      MVertex *v[4] = {h->getVertex(fn[0]), h->getVertex(fn[1]),
                       h->getVertex(fn[2]), h->getVertex(fn[3])};
      auto q = quads.find(Key(v, 4));
      if(q == quads.end()) continue;
      Trihedron &t = trihedra[q->second];
      if(!t.found) continue;
      MVertex *a = t.t->getVertex(t.found == 1 ? 1 : 0);
      MVertex *b = t.t->getVertex(t.found == 1 ? 3 : 2);
      if((a == v[0] && b == v[3]) || (a == v[3] && b == v[0]))
        states[f] = 1;
      else if((a == v[1] && b == v[2]) || (a == v[2] && b == v[1]))
        states[f] = 2;
      else {
        inconsistent++;
        continue;
      }
      t.absorbed = true;
      split = true;
    }
    return split;
  };

  // the THex already there get their new split faces, the hexahedra with split
  // faces become THex; the THex of a region are then stored again by type, in
  // this order
  std::size_t numTHex = 0;
  std::vector<bool> changed;
  for(auto it = gm->firstRegion(); it != gm->lastRegion(); ++it) {
    GRegion *gr = *it;
    changed.push_back(false);
    std::vector<MTHexahedron *> thex;
    for(auto &t : gr->thexahedra)
      thex.insert(thex.end(), t.second.begin(), t.second.end());
    for(MTHexahedron *&h : thex) {
      int states[6];
      if(!splitFaces(h, states)) continue;
      const int *s0 = h->getClass().states;
      for(int f = 0; f < 6; f++) {
        if(states[f] && s0[f] && states[f] != s0[f]) inconsistent++;
        if(!states[f]) states[f] = s0[f];
      }
      MTHexahedron *e = makeTHex(h, states);
      delete h;
      h = e;
      changed.back() = true;
    }
    std::size_t kept = 0;
    for(MHexahedron *h : gr->hexahedra) {
      int states[6];
      if(!splitFaces(h, states)) {
        gr->hexahedra[kept++] = h;
        continue;
      }
      thex.push_back(makeTHex(h, states));
      delete h;
      numTHex++;
      changed.back() = true;
    }
    gr->hexahedra.resize(kept);
    if(!changed.back()) continue;
    gr->thexahedra.clear();
    for(MTHexahedron *e : thex) gr->addTHexahedron(e);
  }

  // the trihedra absorbed by the THex are deleted (in the order in which they
  // were collected)
  std::size_t i = 0, r = 0;
  for(auto it = gm->firstRegion(); it != gm->lastRegion(); ++it, ++r) {
    GRegion *gr = *it;
    std::size_t n = 0;
    for(MTrihedron *t : gr->trihedra) {
      if(trihedra[i++].absorbed) {
        delete t;
        changed[r] = true;
      }
      else
        gr->trihedra[n++] = t;
    }
    gr->trihedra.resize(n);
    if(changed[r]) gr->deleteVertexArrays();
  }
  gm->destroyMeshCaches();

  std::size_t kept = 0;
  for(const Trihedron &t : trihedra) kept += !t.absorbed;
  if(noDiagonal)
    Msg::Warning("%zu trihedra without the two triangles of a diagonal on "
                 "their other side",
                 noDiagonal);
  if(inconsistent)
    Msg::Warning("%zu trihedra inconsistent with the faces of their "
                 "hexahedra",
                 inconsistent);
  if(kept)
    Msg::Warning("%zu trihedra kept (no hexahedron behind them, or "
                 "inconsistent)",
                 kept);
  Msg::Info("%zu THex made from the hexahedra behind %zu trihedra (Wall %gs)",
            numTHex, trihedra.size() - kept, TimeOfDay() - w0);
  return numTHex;
}
