// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.
//
// Contributor(s):
//   Michael Ermakov (ermakov@ipmnet.ru)

#include <memory>
#include <random>
#include <limits>
#include <sstream>
#include <stdlib.h>
#include <map>
#include <array>
#include <algorithm>
#include "GmshMessage.h"
#include "GModel.h"
#include "GFace.h"
#include "GEdge.h"
#include "GVertex.h"
#include "GPoint.h"
#include "discreteEdge.h"
#include "discreteFace.h"
#include "MTriangle.h"
#include "MQuadrangle.h"
#include "MLine.h"
#include "MVertex.h"
#include "meshGEdge.h"
#include "meshGFace.h"
#include "meshGFaceBDS.h"
#include "meshGFaceDelaunay.h"
#include "meshGFaceBamg.h"
#include "meshGFaceOptimize.h"
#include "meshGFaceQuadHalf.h"
#include "meshGFaceCopy.h"
#include "meshGFaceDirections.h"
#include "meshGFaceInternal.h"
#include "meshGFaceBoundaryLayer.h"
#include "DivideAndConquer.h"
#include "BackgroundMesh.h"
#include "robustPredicates.h"
#include "Numeric.h"
#include "BDS.h"
#include "qualityMeasures.h"
#include "OS.h"
#include "HighOrder.h"
#include "Context.h"
#include "boundaryLayersData.h"
#include "filterElements.h"
#include "meshGFaceBipartiteLabelling.h"
#include "meshTriangulation.h"
#include "meshDuplicateVertices.h"
#include "meshGFaceParamBoundary.h"
#if defined(HAVE_QUADMESHINGTOOLS)
#include "qoPack.h"
#endif

#if defined(HAVE_DISCRETECAD)
#include "DiscreteCADScaffold.h"
#endif

namespace {
  // Faces are meshed in parallel, so perturbing points with rand() made each
  // face's result depend on how the threads interleaved their draws. Seed a
  // generator per face and per retry instead.
  class FacePerturbation {
    std::mt19937 _generator;

  public:
    FacePerturbation(const GFace *gf, int recurIter)
    {
      std::seed_seq seed{(unsigned)CTX::instance()->mesh.randomSeed,
                         (unsigned)gf->tag(), (unsigned)recurIter};
      _generator.seed(seed);
    }
    // uniform in [0, 1]
    double operator()()
    { return (double)_generator() / (double)std::mt19937::max(); }
    // point i of the initial triangulation at (u, v), perturbed by up to
    // randFactor * lc
    void place(DocRecord &doc, int i, double u, double v, void *data, double lc)
    {
      const double du = CTX::instance()->mesh.randFactor * lc * (*this)();
      const double dv = CTX::instance()->mesh.randFactor * lc * (*this)();
      doc.points[i].where.h = u + du;
      doc.points[i].where.v = v + dv;
      doc.points[i].adjacent = nullptr;
      doc.points[i].data = data;
    }
  };
} // namespace

static void remeshUnrecoveredEdges(
  std::multimap<MVertex *, BDS_Point *> &recoverMultiMapInv,
  std::set<EdgeToRecover> &edgesNotRecovered, bool all)
{
  deMeshGFace dem;

  auto itr = edgesNotRecovered.begin();
  for(; itr != edgesNotRecovered.end(); ++itr) {
    std::vector<GFace *> l_faces = itr->ge->faces();
    // un-mesh model faces adjacent to the model edge
    for(auto it = l_faces.begin(); it != l_faces.end(); ++it) {
      if((*it)->triangles.size() || (*it)->quadrangles.size()) {
        (*it)->meshStatistics.status = GFace::PENDING;
        dem(*it);
      }
    }

    // add a new point in the middle of the intersecting segment
    int p1 = itr->p1;
    int p2 = itr->p2;
    int N = itr->ge->lines.size();
    GVertex *g1 = itr->ge->getBeginVertex();
    GVertex *g2 = itr->ge->getEndVertex();
    Range<double> bb = itr->ge->parBounds(0);

    std::vector<MLine *> newLines;

    for(int i = 0; i < N; i++) {
      MVertex *v1 = itr->ge->lines[i]->getVertex(0);
      MVertex *v2 = itr->ge->lines[i]->getVertex(1);

      auto itp1 = recoverMultiMapInv.lower_bound(v1);
      auto itp2 = recoverMultiMapInv.lower_bound(v2);

      if(itp1 != recoverMultiMapInv.end() && itp2 != recoverMultiMapInv.end()) {
        BDS_Point *pp1 = itp1->second;
        BDS_Point *pp2 = itp2->second;
        BDS_Point *pp1b = itp1->second;
        BDS_Point *pp2b = itp2->second;
        if(recoverMultiMapInv.count(v1) == 2) {
          itp1++;
          pp1b = itp1->second;
        }
        if(recoverMultiMapInv.count(v2) == 2) {
          itp2++;
          pp2b = itp2->second;
        }

        if((pp1->iD == p1 && pp2->iD == p2) ||
           (pp1->iD == p2 && pp2->iD == p1) ||
           (pp1b->iD == p1 && pp2b->iD == p2) ||
           (pp1b->iD == p2 && pp2b->iD == p1) || all) {
          double t1;
          double lc1 = -1;
          if(v1->onWhat() == g1)
            t1 = bb.low();
          else if(v1->onWhat() == g2)
            t1 = bb.high();
          else {
            MEdgeVertex *ev1 = (MEdgeVertex *)v1;
            lc1 = ev1->getLc();
            v1->getParameter(0, t1);
          }
          double t2;
          double lc2 = -1;
          if(v2->onWhat() == g1)
            t2 = bb.low();
          else if(v2->onWhat() == g2)
            t2 = bb.high();
          else {
            MEdgeVertex *ev2 = (MEdgeVertex *)v2;
            lc2 = ev2->getLc();
            v2->getParameter(0, t2);
          }

          // periodic
          if(v1->onWhat() == g1 && v1->onWhat() == g2)
            t1 =
              fabs(t2 - bb.low()) < fabs(t2 - bb.high()) ? bb.low() : bb.high();
          if(v2->onWhat() == g1 && v2->onWhat() == g2)
            t2 =
              fabs(t1 - bb.low()) < fabs(t1 - bb.high()) ? bb.low() : bb.high();

          if(lc1 == -1)
            lc1 = BGM_MeshSize(v1->onWhat(), 0, 0, v1->x(), v1->y(), v1->z());
          if(lc2 == -1)
            lc2 = BGM_MeshSize(v2->onWhat(), 0, 0, v2->x(), v2->y(), v2->z());
          // should be better, i.e. equidistant
          double t = 0.5 * (t2 + t1);
          double lc = 0.5 * (lc1 + lc2);
          GPoint V = itr->ge->point(t);
          MEdgeVertex *newv =
            new MEdgeVertex(V.x(), V.y(), V.z(), itr->ge, t, 0, lc);
          newLines.push_back(new MLine(v1, newv));
          newLines.push_back(new MLine(newv, v2));
          delete itr->ge->lines[i];
        }
        else {
          newLines.push_back(itr->ge->lines[i]);
        }
      }
      else {
        newLines.push_back(itr->ge->lines[i]);
      }
    }

    itr->ge->lines = newLines;
    itr->ge->mesh_vertices.clear();
    N = itr->ge->lines.size();
    for(int i = 1; i < N; i++) {
      itr->ge->mesh_vertices.push_back(itr->ge->lines[i]->getVertex(0));
    }
  }
}

static void
remeshUnrecoveredEdges(std::map<MVertex *, BDS_Point *> &recoverMapInv,
                       std::set<EdgeToRecover> &edgesNotRecovered)
{
  deMeshGFace dem;

  auto itr = edgesNotRecovered.begin();
  for(; itr != edgesNotRecovered.end(); ++itr) {
    std::vector<GFace *> l_faces = itr->ge->faces();
    // un-mesh model faces adjacent to the model edge
    for(auto it = l_faces.begin(); it != l_faces.end(); ++it) {
      if((*it)->triangles.size() || (*it)->quadrangles.size()) {
        (*it)->meshStatistics.status = GFace::PENDING;
        dem(*it);
      }
    }

    // add a new point in the middle of the intersecting segment
    int p1 = itr->p1;
    int p2 = itr->p2;
    int N = itr->ge->lines.size();
    GVertex *g1 = itr->ge->getBeginVertex();
    GVertex *g2 = itr->ge->getEndVertex();
    Range<double> bb = itr->ge->parBounds(0);

    std::vector<MLine *> newLines;

    for(int i = 0; i < N; i++) {
      MVertex *v1 = itr->ge->lines[i]->getVertex(0);
      MVertex *v2 = itr->ge->lines[i]->getVertex(1);
      auto itp1 = recoverMapInv.find(v1);
      auto itp2 = recoverMapInv.find(v2);
      if(itp1 != recoverMapInv.end() && itp2 != recoverMapInv.end()) {
        BDS_Point *pp1 = itp1->second;
        BDS_Point *pp2 = itp2->second;
        if((pp1->iD == p1 && pp2->iD == p2) ||
           (pp1->iD == p2 && pp2->iD == p1)) {
          double t1;
          double lc1 = -1;
          if(v1->onWhat() == g1)
            t1 = bb.low();
          else if(v1->onWhat() == g2)
            t1 = bb.high();
          else {
            MEdgeVertex *ev1 = (MEdgeVertex *)v1;
            lc1 = ev1->getLc();
            v1->getParameter(0, t1);
          }
          double t2;
          double lc2 = -1;
          if(v2->onWhat() == g1)
            t2 = bb.low();
          else if(v2->onWhat() == g2)
            t2 = bb.high();
          else {
            MEdgeVertex *ev2 = (MEdgeVertex *)v2;
            lc2 = ev2->getLc();
            v2->getParameter(0, t2);
          }

          // periodic
          if(v1->onWhat() == g1 && v1->onWhat() == g2)
            t1 =
              fabs(t2 - bb.low()) < fabs(t2 - bb.high()) ? bb.low() : bb.high();
          if(v2->onWhat() == g1 && v2->onWhat() == g2)
            t2 =
              fabs(t1 - bb.low()) < fabs(t1 - bb.high()) ? bb.low() : bb.high();

          if(lc1 == -1)
            lc1 = BGM_MeshSize(v1->onWhat(), 0, 0, v1->x(), v1->y(), v1->z());
          if(lc2 == -1)
            lc2 = BGM_MeshSize(v2->onWhat(), 0, 0, v2->x(), v2->y(), v2->z());
          // should be better, i.e. equidistant
          double t = 0.5 * (t2 + t1);
          double lc = 0.5 * (lc1 + lc2);
          GPoint V = itr->ge->point(t);
          MEdgeVertex *newv =
            new MEdgeVertex(V.x(), V.y(), V.z(), itr->ge, t, 0, lc);
          newLines.push_back(new MLine(v1, newv));
          newLines.push_back(new MLine(newv, v2));
          delete itr->ge->lines[i];
        }
        else {
          newLines.push_back(itr->ge->lines[i]);
        }
      }
      else {
        newLines.push_back(itr->ge->lines[i]);
      }
    }

    itr->ge->lines = newLines;
    itr->ge->mesh_vertices.clear();
    N = itr->ge->lines.size();
    for(int i = 1; i < N; i++) {
      itr->ge->mesh_vertices.push_back(itr->ge->lines[i]->getVertex(0));
    }
  }
}

static bool algoDelaunay2D(GFace *gf)
{
  if(gf->getMeshingAlgo() == ALGO_2D_DELAUNAY ||
     gf->getMeshingAlgo() == ALGO_2D_BAMG ||
     gf->getMeshingAlgo() == ALGO_2D_FRONTAL ||
     gf->getMeshingAlgo() == ALGO_2D_FRONTAL_QUAD ||
     gf->getMeshingAlgo() == ALGO_2D_PACK_PRLGRMS ||
     gf->getMeshingAlgo() == ALGO_2D_PACK_PRLGRMS_CSTR ||
     gf->getMeshingAlgo() == ALGO_2D_BAMG)
    return true;

  if(gf->getMeshingAlgo() == ALGO_2D_AUTO && gf->geomType() == GEntity::Plane)
    return true;

  if(gf->getMeshingAlgo() == ALGO_2D_INITIAL_ONLY) return true;

  return false;
}

static bool recoverEdge(BDS_Mesh *m, GFace *gf, GEdge *ge,
                        std::map<MVertex *, BDS_Point *> &recoverMapInv,
                        std::set<EdgeToRecover> *e2r,
                        std::set<EdgeToRecover> *notRecovered, int pass)
{
  BDS_GeomEntity *g = nullptr;
  if(pass == 2) {
    m->add_geom(ge->tag(), 1);
    g = m->get_geom(ge->tag(), 1);
  }

  bool _fatallyFailed;

  for(std::size_t i = 0; i < ge->lines.size(); i++) {
    MVertex *vstart = ge->lines[i]->getVertex(0);
    MVertex *vend = ge->lines[i]->getVertex(1);
    auto itpstart = recoverMapInv.find(vstart);
    auto itpend = recoverMapInv.find(vend);
    if(itpstart != recoverMapInv.end() && itpend != recoverMapInv.end()) {
      BDS_Point *pstart = itpstart->second;
      BDS_Point *pend = itpend->second;
      if(pass == 1)
        e2r->insert(EdgeToRecover(pstart->iD, pend->iD, ge));
      else {
        BDS_Edge *e = m->recover_edge(pstart->iD, pend->iD, _fatallyFailed, e2r,
                                      notRecovered);
        if(e)
          e->g = g;
        else {
          if(_fatallyFailed) {
            Msg::Warning(
              "Unable to recover the edge %d (%d/%d) on curve %d (on "
              "surface %d)",
              ge->lines[i]->getNum(), i + 1, ge->lines.size(), ge->tag(),
              gf->tag());
            if(Msg::GetVerbosity() == 99) {
              outputScalarField(m->triangles, "wrongmesh.pos", 0);
              outputScalarField(m->triangles, "wrongparam.pos", 1);
            }
          }
          return !_fatallyFailed;
        }
      }
    }
  }

  if(pass == 2 && ge->getBeginVertex()) {
    MVertex *vstart = *(ge->getBeginVertex()->mesh_vertices.begin());
    MVertex *vend = *(ge->getEndVertex()->mesh_vertices.begin());
    auto itpstart = recoverMapInv.find(vstart);
    auto itpend = recoverMapInv.find(vend);
    if(itpstart != recoverMapInv.end() && itpend != recoverMapInv.end()) {
      BDS_Point *pstart = itpstart->second;
      BDS_Point *pend = itpend->second;
      if(!pstart->g) {
        m->add_geom(pstart->iD, 0);
        BDS_GeomEntity *g0 = m->get_geom(pstart->iD, 0);
        pstart->g = g0;
      }
      if(!pend->g) {
        m->add_geom(pend->iD, 0);
        BDS_GeomEntity *g0 = m->get_geom(pend->iD, 0);
        pend->g = g0;
      }
    }
  }

  return true;
}

static void
BDS2GMSH(BDS_Mesh *m, GFace *gf,
         std::map<BDS_Point *, MVertex *, PointLessThan> &recoverMap)
{
  auto itt = m->triangles.begin();
  while(itt != m->triangles.end()) {
    BDS_Face *t = *itt;
    if(!t->deleted) {
      BDS_Point *n[4];
      t->getNodes(n);
      MVertex *v[4] = {nullptr, nullptr, nullptr, nullptr};
      for(int i = 0; i < 4; i++) {
        if(!n[i]) continue;
        if(recoverMap.find(n[i]) == recoverMap.end()) {
          v[i] =
            new MFaceVertex(n[i]->X, n[i]->Y, n[i]->Z, gf, n[i]->u, n[i]->v);
          recoverMap[n[i]] = v[i];
          gf->mesh_vertices.push_back(v[i]);
        }
        else
          v[i] = recoverMap[n[i]];
      }
      if(!v[3]) {
        // when a singular point is present, degenerated triangles may be
        // created, for example on a sphere that contains one pole
        if(v[0] != v[1] && v[0] != v[2] && v[1] != v[2])
          gf->triangles.push_back(new MTriangle(v[0], v[1], v[2]));
      }
      else {
        gf->quadrangles.push_back(new MQuadrangle(v[0], v[1], v[2], v[3]));
      }
    }
    ++itt;
  }
}

static void deleteUnusedVertices(GFace *gf)
{
  // O(n) via index marking instead of inserting millions of pointers into a
  // std::set. Clobbering MVertex::_index is safe here: only vertices
  // classified on this face are touched (private to the face, so also safe
  // under the per-face OpenMP parallelism of Mesh2D), and _index carries no
  // meaning at this point of the pipeline (writers re-assign it).
  // Sentinels: -2 = used by an element, -3 = already collected.
  for(std::size_t i = 0; i < gf->mesh_vertices.size(); i++)
    gf->mesh_vertices[i]->setIndex(-1);
  for(std::size_t i = 0; i < gf->triangles.size(); i++) {
    for(int j = 0; j < 3; j++) {
      MVertex *v = gf->triangles[i]->getVertex(j);
      if(v->onWhat() == gf) v->setIndex(-2);
    }
  }
  for(std::size_t i = 0; i < gf->quadrangles.size(); i++) {
    for(int j = 0; j < 4; j++) {
      MVertex *v = gf->quadrangles[i]->getVertex(j);
      if(v->onWhat() == gf) v->setIndex(-2);
    }
  }

  // Filter mesh_vertices in place (stable): keeps the existing num-sorted
  // order in all normal flows, so no re-sort is needed below.
  std::vector<MVertex *> allverts;
  allverts.reserve(gf->mesh_vertices.size());
  for(std::size_t i = 0; i < gf->mesh_vertices.size(); i++) {
    MVertex *v = gf->mesh_vertices[i];
    if(v->getIndex() == -2) {
      allverts.push_back(v);
      v->setIndex(-3); // collected (also deduplicates)
    }
    else if(v->getIndex() == -1)
      delete v;
  }

  // Register used vertices that were missing from mesh_vertices, as the
  // previous implementation did (can only happen in exotic flows).
  auto collect = [&](MVertex *v) {
    if(v->onWhat() == gf && v->getIndex() == -2) {
      allverts.push_back(v);
      v->setIndex(-3);
    }
  };
  for(std::size_t i = 0; i < gf->triangles.size(); i++)
    for(int j = 0; j < 3; j++) collect(gf->triangles[i]->getVertex(j));
  for(std::size_t i = 0; i < gf->quadrangles.size(); i++)
    for(int j = 0; j < 4; j++) collect(gf->quadrangles[i]->getVertex(j));

  // The historical contract is "sorted by num" (the original implementation
  // was a std::set<MVertex*, MVertexPtrLessThan>); only pay for the sort
  // when the preserved order does not already satisfy it.
  if(!std::is_sorted(allverts.begin(), allverts.end(), MVertexPtrLessThan()))
    std::sort(allverts.begin(), allverts.end(), MVertexPtrLessThan());
  gf->mesh_vertices.swap(allverts);
}

// Write the two debug views of the BDS mesh, in real space and in parametric
// space, as surface<tag>-<what>-real.pos and surface<tag>-<what>-param.pos.
// Only the parametric view uses the face; outputScalarField ignores it for the
// real one.
static void debugViews(BDS_Mesh *m, GFace *gf, const char *what)
{
  char name[256];
  snprintf(name, sizeof(name), "surface%d-%s-real.pos", gf->tag(), what);
  outputScalarField(m->triangles, name, 0, gf);
  snprintf(name, sizeof(name), "surface%d-%s-param.pos", gf->tag(), what);
  outputScalarField(m->triangles, name, 1, gf);
}

// Delete the faces that were not tagged as belonging to the face, then the
// edges left without any face, classifying the surviving edges and their
// endpoints. Finally drop the four fake points of the enclosing box. Returns
// false if a face of the surface touches one of them: the boundary did not
// separate the surface from the box, and the mesh is not that of the surface
static bool pruneAndCleanupBDS(BDS_Mesh *m, BDS_GeomEntity *CLASS_F)
{
  for(BDS_Face *t : m->triangles) {
    BDS_Point *n[4];
    if(!t->deleted && t->g && t->getNodes(n) &&
       (n[0]->iD < 0 || n[1]->iD < 0 || n[2]->iD < 0))
      return false;
  }
  {
    auto itt = m->triangles.begin();
    while(itt != m->triangles.end()) {
      BDS_Face *t = *itt;
      if(!t->g) m->del_face(t);
      ++itt;
    }
  }
  m->cleanup();

  {
    auto ite = m->edges.begin();
    while(ite != m->edges.end()) {
      BDS_Edge *e = *ite;
      if(e->numfaces() == 0)
        m->del_edge(e);
      else {
        if(!e->g) e->g = CLASS_F;
        if(!e->p1->g || e->p1->g->classif_degree > e->g->classif_degree)
          e->p1->g = e->g;
        if(!e->p2->g || e->p2->g->classif_degree > e->g->classif_degree)
          e->p2->g = e->g;
      }
      ++ite;
    }
  }
  m->cleanup();
  m->del_point(m->find_point(-1));
  m->del_point(m->find_point(-2));
  m->del_point(m->find_point(-3));
  m->del_point(m->find_point(-4));
  return true;
}

// Recombine the surface mesh into quadrangles, for the recombination
// algorithms that run at the end of the 2D mesher (the others run inside
// quadMeshRemoveHalfOfOneDMesh).
// On a surface with a seam and a pole (a degenerate curve collapsed to a
// point), a coarse mesh can have an interior node adjacent to both sides of
// the seam next to the pole: the two parametric triangles joining it to the
// pole and to the first seam node are then the same real triangle, with
// opposite orientations, and the pole belongs to nothing else. The two
// triangles across the pole's ring (sharing the seam node - interior node
// edge) span the pole without touching it. Repair: drop the pair and split
// that edge at the pole, which gives a fan of four triangles around it.
// Returns false when a duplicate pair cannot be repaired this way
// whether a Delaunay-based mesh of the surface that fails is made again with
// MeshAdapt (see the end of meshGFace::operator())
static bool switchesToMeshAdapt(GFace *gf)
{
  return CTX::instance()->mesh.algoSwitchOnFailure &&
         gf->getNativeType() != GEntity::GmshModel &&
         gf->geomType() != GEntity::Plane && algoDelaunay2D(gf);
}

static bool repairDuplicateTriangles(GFace *gf)
{
  typedef std::array<MVertex *, 3> Key;
  std::map<Key, std::vector<std::size_t>> byNodes;
  for(std::size_t i = 0; i < gf->triangles.size(); i++) {
    MTriangle *t = gf->triangles[i];
    Key k = {t->getVertex(0), t->getVertex(1), t->getVertex(2)};
    std::sort(k.begin(), k.end());
    byNodes[k].push_back(i);
  }
  std::vector<std::pair<std::size_t, std::size_t>> pairs;
  for(auto &kv : byNodes) {
    if(kv.second.size() == 1) continue;
    if(kv.second.size() != 2) {
      Msg::Debug("%lu triangles with the same nodes on surface %d",
                 kv.second.size(), gf->tag());
      return false;
    }
    pairs.push_back({kv.second[0], kv.second[1]});
  }
  if(pairs.empty()) return true;
  // the triangles around the nodes of the pairs
  std::map<MVertex *, std::vector<std::size_t>> around;
  for(auto &p : pairs)
    for(int k = 0; k < 3; k++) around[gf->triangles[p.first]->getVertex(k)];
  for(std::size_t i = 0; i < gf->triangles.size(); i++)
    for(int k = 0; k < 3; k++) {
      auto it = around.find(gf->triangles[i]->getVertex(k));
      if(it != around.end()) it->second.push_back(i);
    }
  std::vector<bool> removed(gf->triangles.size(), false);
  std::vector<MTriangle *> added;
  for(auto &p : pairs) {
    MTriangle *t1 = gf->triangles[p.first];
    MVertex *pole = nullptr, *s = nullptr, *q = nullptr;
    for(int k = 0; k < 3; k++) {
      MVertex *v = t1->getVertex(k);
      if(around[v].size() == 2)
        pole = v;
      else if(!s)
        s = v;
      else
        q = v;
    }
    std::vector<std::size_t> across;
    if(pole && s && q)
      for(std::size_t i : around[s])
        if(i != p.first && i != p.second && !removed[i] &&
           (gf->triangles[i]->getVertex(0) == q ||
            gf->triangles[i]->getVertex(1) == q ||
            gf->triangles[i]->getVertex(2) == q))
          across.push_back(i);
    if(!pole || across.size() != 2) {
      Msg::Debug("Cannot repair the duplicate triangle on surface %d",
                 gf->tag());
      return false;
    }
    for(std::size_t i : across) {
      MTriangle *t = gf->triangles[i];
      for(int k = 0; k < 3; k++) {
        MVertex *a = t->getVertex(k), *b = t->getVertex((k + 1) % 3),
                *c = t->getVertex((k + 2) % 3);
        if((a == s && b == q) || (a == q && b == s)) {
          added.push_back(new MTriangle(a, pole, c));
          added.push_back(new MTriangle(pole, b, c));
          removed[i] = true;
          break;
        }
      }
    }
    removed[p.first] = removed[p.second] = true;
  }
  std::vector<MTriangle *> kept;
  kept.reserve(gf->triangles.size());
  for(std::size_t i = 0; i < gf->triangles.size(); i++) {
    if(removed[i])
      delete gf->triangles[i];
    else
      kept.push_back(gf->triangles[i]);
  }
  kept.insert(kept.end(), added.begin(), added.end());
  gf->triangles.swap(kept);
  Msg::Info("Repaired %lu duplicate triangle(s) at the pole(s) of surface %d",
            pairs.size(), gf->tag());
  return true;
}

// The quadrangles that the packing of parallelograms and the recombination
// make on a surface are finished by the quad optimizer (and by quad patterns
// on simple faces, if asked): on the surfaces meshed with this algorithm and
// recombined, without boundary layer, and not for hex-dominant meshes (the
// packing placed their points in 3D for the combination). It is done by the
// mesher of the surface, so that all that is built on its mesh (a periodic
// copy, an extrusion, the node correspondences) is built on the final one.
static bool packQuadsAreFinished(GFace *gf)
{
#if defined(HAVE_QUADMESHINGTOOLS)
  return gf->getMeshingAlgo() == ALGO_2D_PACK_PRLGRMS &&
         (CTX::instance()->mesh.recombineAll || gf->meshAttributes.recombine) &&
         CTX::instance()->mesh.algoRecombine <= 3 &&
         (CTX::instance()->mesh.packOptimize ||
          CTX::instance()->mesh.packPatterns) &&
         !CTX::instance()->mesh.hexDominant() && !gf->getColumns()->size();
#else
  return false;
#endif
}

// (quadsOnly: the mesh is made of quadrangles only and must stay so)
static void finishPackQuads(GFace *gf, bool quadsOnly = false)
{
#if defined(HAVE_QUADMESHINGTOOLS)
  if(gf->meshStatistics.status != GFace::DONE || gf->quadrangles.empty() ||
     !packQuadsAreFinished(gf))
    return;
  QuadOpt::Options options;
  options.patterns = CTX::instance()->mesh.packPatterns;
  options.optimize = CTX::instance()->mesh.packOptimize;
  options.quadsOnly = quadsOnly;
  if(quadsOnly) options.patterns = false;
  QuadOpt::finishPackMesh(gf, options);
  // the quads the optimizer could not bring above the quality asked for the
  // recombination go back to triangles, as in the recombination
  double minqual = CTX::instance()->mesh.recombineMinimumQuality;
  if(minqual > 0 && !quadsOnly) quadsToTriangles(gf, minqual);
  computeElementShapes(gf, gf->meshStatistics.worst_element_shape,
                       gf->meshStatistics.average_element_shape,
                       gf->meshStatistics.best_element_shape,
                       gf->meshStatistics.nbTriangle,
                       gf->meshStatistics.nbGoodQuality);
#endif
}

static void recombineSurfaceMesh(GFace *gf)
{
  if((CTX::instance()->mesh.recombineAll || gf->meshAttributes.recombine) &&
     (CTX::instance()->mesh.algoRecombine <= 1 ||
      CTX::instance()->mesh.algoRecombine == 4)) {
    if(CTX::instance()->mesh.algoRecombine == 4) {
      meshGFaceQuadrangulateBipartiteLabelling(gf->tag());
    }
    else {
      bool blossom = (CTX::instance()->mesh.algoRecombine == 1);
      int topo = CTX::instance()->mesh.recombineOptimizeTopology;
      int repos = CTX::instance()->mesh.recombineNodeRepositioning;
      double minqual = CTX::instance()->mesh.recombineMinimumQuality;
      // the quad optimizer gets all the quads, and a chance to repair the
      // bad ones: the quality threshold is applied after it (finishPackQuads)
      if(CTX::instance()->mesh.packOptimize && packQuadsAreFinished(gf))
        minqual = 0.;
      recombineIntoQuads(gf, blossom, topo, repos, minqual);
    }
  }
}

// Compute the quality statistics of the finished mesh and drop the nodes that
// ended up unused (generated e.g. during background mesh construction).
static void finishSurfaceMesh(GFace *gf)
{
  computeElementShapes(gf, gf->meshStatistics.worst_element_shape,
                       gf->meshStatistics.average_element_shape,
                       gf->meshStatistics.best_element_shape,
                       gf->meshStatistics.nbTriangle,
                       gf->meshStatistics.nbGoodQuality);
  deleteUnusedVertices(gf);
}

// Build the background (cross field) mesh needed by the quad-oriented
// algorithms. Returns whether the mesher should work in the "infinite" metric
// of that background mesh.
//
// allowBuild is false only when the non-periodic generator is being re-entered
// from the boundary layer code, which must not rebuild the background mesh.
// The two generators spell the condition differently but mean the same thing:
// a face whose algorithm is FRONTAL_QUAD is never a face that only wants its
// initial mesh, so the InitialOnly half of the non-periodic test can never
// suppress a build.
static bool
setupBackgroundMesh(GFace *gf, bool allowBuild,
                    std::map<MVertex *, MVertex *> *equivalence,
                    std::map<MVertex *, SPoint2> *parametricCoordinates)
{
  bool infty = false;
  if(gf->getMeshingAlgo() == ALGO_2D_FRONTAL_QUAD) {
    infty = true;
    if(allowBuild)
      buildBackgroundMesh(gf, CTX::instance()->mesh.crossFieldClosestPoint,
                          equivalence, parametricCoordinates);
  }
  else if(gf->getMeshingAlgo() == ALGO_2D_PACK_PRLGRMS ||
          gf->getMeshingAlgo() == ALGO_2D_PACK_PRLGRMS_CSTR) {
    infty = true;
    /* PACK uses a different background mesh */
  }
  return infty;
}

// Run the selected Delaunay-based algorithm on the initial mesh, then smooth.
// These algorithms work directly on the gmsh structures; equivalence and
// parametricCoordinates carry the seam node duplication of periodic faces and
// are null otherwise.
//
// seedBamgWithBowyerWatson reproduces a divergence between the two generators:
// for ALGO_2D_BAMG - the only algorithm reaching the last branch - the
// non-periodic one first lays down a coarse Bowyer-Watson mesh, the periodic
// one calls Bamg directly. Note Bamg is nondeterministic (a plain square gives
// four different meshes in five runs), so neither behaviour can be compared
// against the other by hashing; left as it is.
static void
runDelaunayAlgorithm(GFace *gf, bool infty, bool seedBamgWithBowyerWatson,
                     std::map<MVertex *, MVertex *> *equivalence,
                     std::map<MVertex *, SPoint2> *parametricCoordinates,
                     std::vector<SPoint2> *true_boundary)
{
  // Mesh.FlatRefine2D picks the kernel, not the algorithm: the flat
  // one runs on index-based arrays and produces the very same mesh (1), or
  // trades that for a cheaper floating-point route (2). See
  // meshGFaceDelaunayFlat.cpp
  const bool flat = CTX::instance()->mesh.flatRefine2D != 0;

  if(gf->getMeshingAlgo() == ALGO_2D_FRONTAL) {
    if(flat)
      bowyerWatsonFrontalFlat(gf, equivalence, parametricCoordinates,
                              true_boundary);
    else
      bowyerWatsonFrontal(gf, equivalence, parametricCoordinates,
                          true_boundary);
  }
  else if(gf->getMeshingAlgo() == ALGO_2D_FRONTAL_QUAD) {
    bowyerWatsonFrontalLayers(gf, true, equivalence, parametricCoordinates);
  }
  else if(gf->getMeshingAlgo() == ALGO_2D_PACK_PRLGRMS) {
    bowyerWatsonParallelograms(gf, equivalence, parametricCoordinates);
  }
  else if(gf->getMeshingAlgo() == ALGO_2D_PACK_PRLGRMS_CSTR) {
    Msg::Error("ALGO_2D_PACK_PRLGRMS_CSTR deprecated");
  }
  else if(gf->getMeshingAlgo() == ALGO_2D_DELAUNAY ||
          gf->getMeshingAlgo() == ALGO_2D_AUTO) {
    if(flat)
      bowyerWatsonFlat(gf, 1000000000, equivalence, parametricCoordinates);
    else
      bowyerWatson(gf, 1000000000, equivalence, parametricCoordinates);
  }
  else {
    if(seedBamgWithBowyerWatson) {
      if(flat)
        bowyerWatsonFlat(gf, 15000, equivalence, parametricCoordinates);
      else
        bowyerWatson(gf, 15000, equivalence, parametricCoordinates);
    }
    meshGFaceBamg(gf);
  }

  if(!infty ||
     !(CTX::instance()->mesh.recombineAll || gf->meshAttributes.recombine))
    laplaceSmoothing(gf, CTX::instance()->mesh.nbSmoothing, infty);
}

// Tag the triangles that lie outside the domain: start from a triangle
// touching one of the four fake box points, flood fill the exterior, then
// flood fill the interior from an edge separating the two, and finally clear
// the exterior tag so that only interior faces keep a classification.
//
// A deleted face is never used as the seed: it has no usable neighbours to
// recurse through. Only the periodic generator used to check this, but no
// deleted face is ever met here in practice, so the check is now done for
// both.
//
// tagFromOppositeNegativeNode is still a divergence: only the non-periodic
// generator runs the last pass, seeding the interior from an edge whose
// opposite node is one of the fake points. Unlike the deleted-face check that
// pass really does fire - on most faces of the regression suite - so unifying
// it would change meshes, and it is left parameterised.
static void colorExteriorTriangles(BDS_Mesh *m, BDS_GeomEntity *CLASS_F,
                                   BDS_GeomEntity *CLASS_EXTERIOR,
                                   bool tagFromOppositeNegativeNode)
{
  {
    auto itt = m->triangles.begin();
    while(itt != m->triangles.end()) {
      (*itt)->g = nullptr;
      ++itt;
    }
    itt = m->triangles.begin();
    while(itt != m->triangles.end()) {
      BDS_Face *t = *itt;
      if(t->deleted) {
        // If triangle is deleted, it won't have the correct neighbours
        // to tag recursively
        ++itt;
        continue;
      }
      BDS_Point *n[4];
      if(t->getNodes(n)) {
        if(n[0]->iD < 0 || n[1]->iD < 0 || n[2]->iD < 0) {
          recur_tag(t, CLASS_EXTERIOR);
          break;
        }
      }
      ++itt;
    }
  }

  // now find an edge that has belongs to one of the exterior triangles
  {
    auto ite = m->edges.begin();
    while(ite != m->edges.end()) {
      BDS_Edge *e = *ite;
      if(e->g && e->numfaces() == 2) {
        if(e->faces(0)->g == CLASS_EXTERIOR) {
          recur_tag(e->faces(1), CLASS_F);
          break;
        }
        else if(e->faces(1)->g == CLASS_EXTERIOR) {
          recur_tag(e->faces(0), CLASS_F);
          break;
        }
      }
      ++ite;
    }
    auto itt = m->triangles.begin();
    while(itt != m->triangles.end()) {
      if((*itt)->g == CLASS_EXTERIOR) (*itt)->g = nullptr;
      ++itt;
    }
  }

  if(tagFromOppositeNegativeNode) {
    auto ite = m->edges.begin();
    while(ite != m->edges.end()) {
      BDS_Edge *e = *ite;
      if(e->g && e->numfaces() == 2) {
        BDS_Point *oface[2];
        e->oppositeof(oface);
        if(oface[0]->iD < 0) {
          recur_tag(e->faces(1), CLASS_F);
          break;
        }
        else if(oface[1]->iD < 0) {
          recur_tag(e->faces(0), CLASS_F);
          break;
        }
      }
      ++ite;
    }
  }
}

// Splice the boundary layer elements and nodes built by
// modifyInitialMeshForBoundaryLayers() into the face, in front of the elements
// the mesher produced.
//
// Beware: the two generators call this at different points. The non-periodic
// one runs the Delaunay algorithm first and splices afterwards, so that
// algorithm never sees the boundary layer elements; the periodic one splices
// first, and never calls splitElementsInBoundaryLayerIfNeeded() either.
//
// This is reachable: a standalone cylindrical surface (a seam, so the periodic
// generator, with a boundary layer on its bounding circle) goes through it,
// although the mesh that comes out of that combination is poor. Which of the
// two orders is intended is a meshing question, so both are left as they are.
static void
insertBoundaryLayerElements(GFace *gf, std::vector<MQuadrangle *> &blQuads,
                            std::vector<MTriangle *> &blTris,
                            std::set<MVertex *, MVertexPtrLessThan> &verts)
{
  gf->quadrangles.insert(gf->quadrangles.begin(), blQuads.begin(),
                         blQuads.end());
  gf->triangles.insert(gf->triangles.begin(), blTris.begin(), blTris.end());
  gf->mesh_vertices.insert(gf->mesh_vertices.begin(), verts.begin(),
                           verts.end());
}

// Set the target size at every BDS point from the background mesh, using the
// model entity the corresponding mesh node sits on. Only the non-periodic
// generator does this: the periodic one sets the sizes while building its
// consecutive lists of vertices.
static void
computeSizeField(BDS_Mesh *m,
                 std::map<BDS_Point *, MVertex *, PointLessThan> &recoverMap)
{
  auto it = m->points.begin();
  for(; it != m->points.end(); ++it) {
    BDS_Point *pp = *it;
    auto itv = recoverMap.find(pp);
    if(itv != recoverMap.end()) {
      MVertex *here = itv->second;
      GEntity *ge = here->onWhat();
      if(ge->dim() == 0) {
        pp->lcBGM() = BGM_MeshSize(ge, 0, 0, here->x(), here->y(), here->z());
      }
      else if(ge->dim() == 1) {
        double u;
        here->getParameter(0, u);
        pp->lcBGM() = BGM_MeshSize(ge, u, 0, here->x(), here->y(), here->z());
      }
      else
        pp->lcBGM() = MAX_LC;
      pp->lc() = pp->lcBGM();
    }
  }
}

// Collect every mesh node on the boundary of the face: the nodes of its
// curves (following the degenerated-vertex identifications), of its embedded
// curves and of its embedded points. Optionally dump the boundary as a view.
//
// Returns false if one of the curves is a seam, leaving the face status alone
// so that the caller falls back to the periodic generator, or if the 1D mesh
// does not close up, in which case the face is marked FAILED.
static bool collectBoundaryNodes(
  GFace *gf, std::vector<GEdge *> &edges, std::vector<GEdge *> &emb_edges,
  std::set<MVertex *, MVertexPtrLessThan> &all_vertices, bool debug)
{
  FILE *fdeb = nullptr;
  if(debug) {
    char name[245];
    sprintf(name, "surface%d-boundary-real.pos", gf->tag());
    fdeb = fopen(name, "w");
    fprintf(fdeb, "View \"\"{\n");
  }

  std::set<MVertex *, MVertexPtrLessThan> boundary;
  auto ite = edges.begin();
  while(ite != edges.end()) {
    if((*ite)->isSeam(gf)) {
      if(fdeb != nullptr) fclose(fdeb);
      return false;
    }
    // degeneratedVertices is a global singleton with no locking of its own,
    // so this loop is a serialization point for the parallel meshing of faces
#pragma omp critical
    for(std::size_t i = 0; i < (*ite)->lines.size(); i++) {
      MVertex *v1 = (*ite)->lines[i]->getVertex(0);
      MVertex *v2 = (*ite)->lines[i]->getVertex(1);
      v1 = degeneratedVertices::instance().find(v1);
      v2 = degeneratedVertices::instance().find(v2);
      if(fdeb) {
        fprintf(fdeb, "SL(%g,%g,%g,%g,%g,%g){%d,%d};\n", v1->x(), v1->y(),
                v1->z(), v2->x(), v2->y(), v2->z(), (*ite)->tag(),
                (*ite)->tag());
      }
      all_vertices.insert(v1);
      all_vertices.insert(v2);
      if(boundary.find(v1) == boundary.end())
        boundary.insert(v1);
      else
        boundary.erase(v1);
      if(boundary.find(v2) == boundary.end())
        boundary.insert(v2);
      else
        boundary.erase(v2);
    }
    ++ite;
  }

  if(fdeb) {
    fprintf(fdeb, "};\n");
    fclose(fdeb);
  }

  if(boundary.size()) {
    Msg::Error("The 1D mesh seems not to be forming a closed loop (%d boundary "
               "nodes are considered once)",
               boundary.size());
    for(auto it = boundary.begin(); it != boundary.end(); it++) {
      Msg::Debug("Remaining node %zu", (*it)->getNum());
    }
    gf->meshStatistics.status = GFace::FAILED;
    return false;
  }

  ite = emb_edges.begin();
  while(ite != emb_edges.end()) {
    if(!(*ite)->isMeshDegenerated()) {
      all_vertices.insert((*ite)->mesh_vertices.begin(),
                          (*ite)->mesh_vertices.end());
      if((*ite)->getBeginVertex())
        all_vertices.insert((*ite)->getBeginVertex()->mesh_vertices.begin(),
                            (*ite)->getBeginVertex()->mesh_vertices.end());
      if((*ite)->getEndVertex())
        all_vertices.insert((*ite)->getEndVertex()->mesh_vertices.begin(),
                            (*ite)->getEndVertex()->mesh_vertices.end());
    }
    ++ite;
  }

  // add embedded vertices
  std::vector<GVertex *> emb_vertx = gf->getEmbeddedVertices();
  auto itvx = emb_vertx.begin();
  while(itvx != emb_vertx.end()) {
    all_vertices.insert((*itvx)->mesh_vertices.begin(),
                        (*itvx)->mesh_vertices.end());
    ++itvx;
  }

  return true;
}

// Add every boundary node to the BDS mesh as a BDS point, in the parametric
// space of the face, keeping the correspondence both ways in recoverMap /
// recoverMapInv and accumulating the parametric bounding box.
static void
buildBDSPoints(GFace *gf, std::set<MVertex *, MVertexPtrLessThan> &all_vertices,
               BDS_Mesh *m, std::vector<BDS_Point *> &points,
               SBoundingBox3d &bbox,
               std::map<BDS_Point *, MVertex *, PointLessThan> &recoverMap,
               std::map<MVertex *, BDS_Point *> &recoverMapInv,
               const std::vector<SPoint2> &projected)
{
  points.resize(all_vertices.size());
  int count = 0;
  for(auto it = all_vertices.begin(); it != all_vertices.end(); it++) {
    MVertex *here = *it;
    GEntity *ge = here->onWhat();
    SPoint2 param;
    if(projected.empty()) reparamMeshVertexOnFace(here, gf, param);
    else param = projected[count];
    BDS_Point *pp = m->add_point(count, param[0], param[1], gf);
    m->add_geom(ge->tag(), ge->dim());
    BDS_GeomEntity *g = m->get_geom(ge->tag(), ge->dim());
    pp->g = g;
    recoverMap[pp] = here;
    recoverMapInv[here] = pp;
    points[count] = pp;
    bbox += SPoint3(param[0], param[1], 0);
    count++;
  }

  bbox.makeCube();
}

// Two pcurves can cross near a thin tip even though the 3D curves do
// not. Try a second image of the same nodes in the surface parameter
// plane. Only accept local projections that improve the fit in 3D.
static bool projectBoundary(
  GFace *gf, const std::vector<GEdge *> &edges,
  const std::map<MVertex *, BDS_Point *> &original,
  std::vector<SPoint2> &projected)
{
  if(gf->getNativeType() != GEntity::OpenCascadeModel ||
     gf->geomType() != GEntity::BSplineSurface || gf->periodic(0) ||
     gf->periodic(1) || !gf->getEmbeddedVertices().empty())
    return false;

  std::vector<double> size(original.size(), std::numeric_limits<double>::max());
  for(GEdge *edge : edges) {
    if(edge->isSeam(gf) || edge->isMeshDegenerated()) return false;
    for(MLine *line : edge->lines) {
      const double h = line->getLength();
      for(int k = 0; k < 2; k++) {
        const auto it = original.find(line->getVertex(k));
        if(it == original.end() || !(h > 0.)) return false;
        double &l = size[it->second->iD];
        l = std::min(l, h);
      }
    }
  }

  projected.resize(original.size());
  bool improved = false;
  for(const auto &entry : original) {
    BDS_Point *p = entry.second;
    const SPoint3 x = entry.first->point();
    double uv[2] = {p->u, p->v};
    const GPoint old = gf->point(p->u, p->v);
    const GPoint q = gf->closestPoint(x, uv);
    if(!old.succeeded() || !q.succeeded() || !std::isfinite(q.u()) ||
       !std::isfinite(q.v()))
      return false;
    const double d0 = x.distance(SPoint3(old.x(), old.y(), old.z()));
    const double d1 = x.distance(SPoint3(q.x(), q.y(), q.z()));
    const double h = size[p->iD];
    if(h == std::numeric_limits<double>::max() ||
       !(d0 < 0.1 * h && d1 <= d0 + 1.e-8 * h))
      return false;
    if(d1 + 1.e-8 * h < d0) improved = true;
    projected[p->iD] = SPoint2(q.u(), q.v());
  }
  return improved;
}

// Build the initial triangulation of the boundary nodes: either the old
// divide & conquer hull mesher, which only triangulates the points and leaves
// boundary recovery and colouring to the caller, or the newer PolyMesh based
// initial mesher, which triangulates, recovers and colours in one go.
static void
initialTriangulation(GFace *gf, BDS_Mesh *m, std::vector<BDS_Point *> &points,
                     SBoundingBox3d &bbox,
                     std::set<MVertex *, MVertexPtrLessThan> &all_vertices,
                     std::map<MVertex *, BDS_Point *> &recoverMapInv,
                     std::vector<GEdge *> *replacementEdges, int recurIter,
                     bool projected)
{
  // use a divide & conquer type algorithm to create a triangulation.
  // We add to the triangulation a box with 4 points that encloses the
  // domain.
  // PolyMesh would re-read the original pcurves. Use the supplied UVs.
  if(projected || CTX::instance()->mesh.oldInitialDelaunay2D) {
    FacePerturbation perturbation(gf, recurIter);
    // compute the bounding box in parametric space
    SVector3 dd(bbox.max(), bbox.min());
    double LC2D = norm(dd);
    DocRecord doc(points.size() + 4);
    for(std::size_t i = 0; i < points.size(); i++) {
      perturbation.place(doc, i, points[i]->u, points[i]->v, points[i], LC2D);
    }

    // increase the size of the bounding box
    bbox *= 2.5;

    // add 4 points than encloses the domain (use negative number to
    // distinguish those fake vertices)
    double bb[4][2] = {{bbox.min().x(), bbox.min().y()},
                       {bbox.min().x(), bbox.max().y()},
                       {bbox.max().x(), bbox.min().y()},
                       {bbox.max().x(), bbox.max().y()}};
    for(int ip = 0; ip < 4; ip++) {
      BDS_Point *pp = m->add_point(-ip - 1, bb[ip][0], bb[ip][1], gf);
      m->add_geom(gf->tag(), 2);
      BDS_GeomEntity *g = m->get_geom(gf->tag(), 2);
      pp->g = g;
      doc.points[points.size() + ip].where.h = bb[ip][0];
      doc.points[points.size() + ip].where.v = bb[ip][1];
      doc.points[points.size() + ip].adjacent = nullptr;
      doc.points[points.size() + ip].data = pp;
    }

    // Use "fast" inhouse recursive algo to generate the triangulation.
    // At this stage the triangulation is not what we need
    //   -) It does not necessary recover the boundaries
    //   -) It contains triangles outside the domain (the first edge
    //      loop is the outer one)
    Msg::Debug("Meshing of the convex hull (%d points)", points.size());
    try {
      doc.MakeMeshWithPoints();
    } catch(std::runtime_error &e) {
      Msg::Error("%s", e.what());
    }
    Msg::Debug("Meshing of the convex hull (%d points) done", points.size());

    for(int i = 0; i < doc.numTriangles; i++) {
      int a = doc.triangles[i].a;
      int b = doc.triangles[i].b;
      int c = doc.triangles[i].c;
      int n = doc.numPoints;
      if(a < 0 || a >= n || b < 0 || b >= n || c < 0 || c >= n) {
        Msg::Warning("Skipping bad triangle %d", i);
        continue;
      }
      BDS_Point *p1 = (BDS_Point *)doc.points[doc.triangles[i].a].data;
      BDS_Point *p2 = (BDS_Point *)doc.points[doc.triangles[i].b].data;
      BDS_Point *p3 = (BDS_Point *)doc.points[doc.triangles[i].c].data;
      m->add_triangle(p1->iD, p2->iD, p3->iD);
    }
  }
  else {
    // New initial 2D mesher --> it actually does everything
    // -- triangulate points
    // -- recover edges
    // -- color triangles

    std::vector<GEdge *> temp;
    if(replacementEdges) {
      temp = gf->edges();
      gf->set(*replacementEdges);
    }
    // recover and color so most of the code below can go away. Works also for
    // periodic faces
    PolyMesh *pm = GFaceInitialMesh(gf->tag(), 1);

    if(replacementEdges) { gf->set(temp); }

    std::map<int, BDS_Point *> aaa;
    for(auto it = all_vertices.begin(); it != all_vertices.end(); it++) {
      MVertex *here = *it;
      aaa[here->getNum()] = recoverMapInv[here];
    }

    for(int ip = 0; ip < 4; ip++) {
      PolyMesh::Vertex *v = pm->vertices[ip];
      v->data = -ip - 1;
      BDS_Point *pp =
        m->add_point(v->data, v->position.x(), v->position.y(), gf);
      m->add_geom(gf->tag(), 2);
      BDS_GeomEntity *g = m->get_geom(gf->tag(), 2);
      pp->g = g;
      aaa[v->data] = pp;
    }

    for(size_t i = 0; i < pm->faces.size(); i++) {
      PolyMesh::HalfEdge *he = pm->faces[i]->he;
      int a = he->v->data;
      int b = he->next->v->data;
      int c = he->next->next->v->data;
      BDS_Point *p1 = aaa[a];
      BDS_Point *p2 = aaa[b];
      BDS_Point *p3 = aaa[c];
      if(p1 && p2 && p3) m->add_triangle(p1->iD, p2->iD, p3->iD);
    }
    delete pm;
  }
}

// Outcome of recovering the 1D mesh inside the initial triangulation.
enum class EdgeRecovery {
  Crossed, // try a different parameterization before splitting curves
  Recovered, // every model edge is now an edge of the triangulation
  Failed, // unrecoverable, the face is marked FAILED
  Retry, // the 1D mesh self-intersects; it has been refined, mesh again
  Deferred // the 1D mesh self-intersects; the face is left PENDING until the
           // faces are meshed serially
};

// why the curve meshes of a failed surface are not subdivided, if the user
// asked for it
static const char *noSubdivisionHint()
{
  return CTX::instance()->mesh.repairSelfIntersecting1dMesh ?
           "" :
           " (Mesh.RepairSelfIntersecting1DMesh=0)";
}

// Force the model edges into the initial triangulation.
static EdgeRecovery
recoverBoundaryEdges(GFace *gf, BDS_Mesh *m, std::vector<GEdge *> &edges,
                     std::vector<GEdge *> &emb_edges,
                     std::map<MVertex *, BDS_Point *> &recoverMapInv,
                     std::set<EdgeToRecover> &edgesToRecover,
                     std::set<EdgeToRecover> &edgesNotRecovered)
{
  // Recover the boundary edges and compute characteristic lenghts using mesh
  // edge spacing. If two of these edges intersect, then the 1D mesh have to be
  // densified
  Msg::Debug("Recovering %d model edges", edges.size());
  auto ite = edges.begin();
  while(ite != edges.end()) {
    if(!(*ite)->isMeshDegenerated())
      recoverEdge(m, gf, *ite, recoverMapInv, &edgesToRecover,
                  &edgesNotRecovered, 1);
    ++ite;
  }
  ite = emb_edges.begin();
  while(ite != emb_edges.end()) {
    if(!(*ite)->isMeshDegenerated())
      recoverEdge(m, gf, *ite, recoverMapInv, &edgesToRecover,
                  &edgesNotRecovered, 1);
    ++ite;
  }

  // effectively recover the medge
  ite = edges.begin();
  while(ite != edges.end()) {
    if(!(*ite)->isMeshDegenerated()) {
      if(!recoverEdge(m, gf, *ite, recoverMapInv, &edgesToRecover,
                      &edgesNotRecovered, 2)) {
        gf->meshStatistics.status = GFace::FAILED;
        return EdgeRecovery::Failed;
      }
    }
    ++ite;
  }

  Msg::Debug("Recovering %d mesh edges (%d not recovered)",
             edgesToRecover.size(), edgesNotRecovered.size());

  return edgesNotRecovered.empty() && !gf->meshStatistics.refineAllEdges ?
           EdgeRecovery::Recovered :
           EdgeRecovery::Crossed;
}

static EdgeRecovery
splitCrossingEdges(GFace *gf, std::map<MVertex *, BDS_Point *> &recoverMapInv,
                   std::set<EdgeToRecover> &edgesNotRecovered, int RECUR_ITER,
                   bool repairSelfIntersecting1dMesh, bool debug)
{
  std::ostringstream sstream;
  for(auto itr = edgesNotRecovered.begin(); itr != edgesNotRecovered.end();
      ++itr)
    sstream << " " << itr->ge->tag();
  if(!repairSelfIntersecting1dMesh) {
    Msg::Error("Surface %d: %d intersections in the 1D mesh (curves%s), "
               "not subdivided%s",
               gf->tag(), edgesNotRecovered.size(), sstream.str().c_str(),
               noSubdivisionHint());
    gf->meshStatistics.status = GFace::FAILED;
    return EdgeRecovery::Failed;
  }
  // splitting the curves is not thread safe: it replaces their meshes and
  // deletes those of the adjacent surfaces, which other threads may be
  // reading or building. As for periodic surfaces, leave the surface for the
  // passes that Mesh2D() runs serially
  if(Msg::GetNumThreads() != 1) {
    gf->meshStatistics.status = GFace::PENDING;
    Msg::Info("Surface %d has self-intersections in its 1D mesh: serializing "
              "this one",
              gf->tag());
    return EdgeRecovery::Deferred;
  }
  if(gf->meshStatistics.refineAllEdges) {
    Msg::Info("8-| Splitting all edges and trying again");
  }
  else {
    Msg::Info(":-( There are %d intersections in the 1D mesh (curves%s)",
              edgesNotRecovered.size(), sstream.str().c_str());
    Msg::Info("8-| Splitting those edges and trying again - level %d",
              RECUR_ITER);
  }
  if(debug) {
    char name[245];
    sprintf(name, "surface%d-not_yet_recovered-real-%d.msh", gf->tag(),
            RECUR_ITER);
    gf->model()->writeMSH(name);
  }
  remeshUnrecoveredEdges(recoverMapInv, edgesNotRecovered);
  gf->meshStatistics.refineAllEdges = false;
  return EdgeRecovery::Retry;
}

// Initial triangulation for a periodic face: add the embedded points and
// curves to the BDS mesh, enclose everything in a box of four fake points and
// run the divide & conquer hull mesher. edgesEmbedded collects the BDS point
// pairs of the embedded curve segments, which the caller recovers afterwards.
static void initialTriangulationPeriodic(
  GFace *gf, BDS_Mesh *m,
  std::map<BDS_Point *, MVertex *, PointLessThan> &recoverMap,
  std::vector<std::vector<BDS_Point *>> &edgeLoops_BDS,
  std::vector<int> &edgesEmbedded, SBoundingBox3d &bbox, int &nbPointsTotal,
  double du, double dv, double LC2D, int recurIter)
{
  FacePerturbation perturbation(gf, recurIter);
  int count = 0;

  // Embedded Vertices
  // add embedded vertices
  std::vector<GVertex *> emb_vertx = gf->getEmbeddedVertices();
  auto itvx = emb_vertx.begin();

  std::map<MVertex *, std::set<BDS_Point *>> invertedRecoverMap;
  for(auto it = recoverMap.begin(); it != recoverMap.end(); it++) {
    invertedRecoverMap[it->second].insert(it->first);
  }

  int pNum = m->MAXPOINTNUMBER;
  nbPointsTotal += emb_vertx.size();
  {
    std::vector<GEdge *> emb_edges = gf->getEmbeddedEdges();
    std::set<MVertex *> vs;
    auto ite = emb_edges.begin();
    while(ite != emb_edges.end()) {
      for(std::size_t i = 0; i < (*ite)->lines.size(); i++) {
        for(std::size_t j = 0; j < 2; j++) {
          MVertex *v = (*ite)->lines[i]->getVertex(j);
          if(invertedRecoverMap.find(v) == invertedRecoverMap.end() &&
             vs.find(v) == vs.end()) {
            vs.insert(v);
          }
        }
      }
      ++ite;
    }
    nbPointsTotal += vs.size();
  }
  DocRecord doc(nbPointsTotal + 4);

  while(itvx != emb_vertx.end()) {
    MVertex *v = (*itvx)->mesh_vertices[0];
    double uv[2] = {0, 0};
    GPoint gp = gf->closestPoint(SPoint3(v->x(), v->y(), v->z()), uv);
    BDS_Point *pp = m->add_point(++pNum, gp.u(), gp.v(), gf);
    m->add_geom(-(*itvx)->tag(), 0);
    pp->g = m->get_geom(-(*itvx)->tag(), 0);
    pp->lcBGM() = BGM_MeshSize(*itvx, 0, 0, v->x(), v->y(), v->z());
    pp->lc() = pp->lcBGM();
    recoverMap[pp] = v;
    perturbation.place(doc, count++, pp->u, pp->v, pp, LC2D);
    ++itvx;
  }

  std::vector<GEdge *> emb_edges = gf->getEmbeddedEdges();
  std::set<MVertex *> vs;
  std::map<MVertex *, BDS_Point *> facile;
  auto ite = emb_edges.begin();
  while(ite != emb_edges.end()) {
    m->add_geom(-(*ite)->tag(), 1);
    for(std::size_t i = 0; i < (*ite)->lines.size(); i++) {
      for(std::size_t j = 0; j < 2; j++) {
        MVertex *v = (*ite)->lines[i]->getVertex(j);
        BDS_Point *pp = nullptr;
        const auto it = invertedRecoverMap.find(v);
        if(it != invertedRecoverMap.end()) {
          if(it->second.size() > 1) {
            const GEdge *edge = (*ite);
            const Range<double> parBounds = edge->parBoundsOnFace(gf);
            GPoint firstPoint = edge->point(parBounds.low());
            GPoint lastPoint = edge->point(parBounds.high());
            double param;
            if(v->point().distance(
                 SPoint3(firstPoint.x(), firstPoint.y(), firstPoint.z())) <
               v->point().distance(
                 SPoint3(lastPoint.x(), lastPoint.y(), lastPoint.z()))) {
              // Vertex lies on first point of edge
              param = parBounds.low();
            }
            else {
              // Vertex lies on last point of edge
              param = parBounds.high();
            }
            SPoint2 pointOnSurface = edge->reparamOnFace(gf, param, 1);

            const std::set<BDS_Point *> &possiblePoints = it->second;
            for(auto pntIt = possiblePoints.begin();
                pntIt != possiblePoints.end(); ++pntIt) {
              if(pointOnSurface.distance(SPoint2((*pntIt)->u, (*pntIt)->v)) <
                 1e-10) {
                pp = (*pntIt);
                break;
              }
            }
            if(pp == nullptr) {
              Msg::Error("Embedded edge node %d is on the seam edge of "
                         "surface %d and no appropriate point could be "
                         "found!",
                         v->getNum(), gf->tag());
            }
          }
          else {
            pp = *(it->second.begin());
          }
          facile[v] = pp;
        }
        if(pp == nullptr && vs.find(v) == vs.end()) {
          vs.insert(v);
          double uv[2] = {0, 0};
          GPoint gp = gf->closestPoint(SPoint3(v->x(), v->y(), v->z()), uv);
          BDS_Point *pp = m->add_point(++pNum, gp.u(), gp.v(), gf);
          pp->g = m->get_geom(-(*ite)->tag(), 1);
          if(v->onWhat()->dim() == 0)
            pp->lcBGM() =
              BGM_MeshSize(v->onWhat(), 0, 0, v->x(), v->y(), v->z());
          else {
            double uu;
            v->getParameter(0, uu);
            pp->lcBGM() = BGM_MeshSize(*ite, uu, 0, v->x(), v->y(), v->z());
          }
          pp->lc() = pp->lcBGM();
          recoverMap[pp] = v;
          facile[v] = pp;
          perturbation.place(doc, count++, pp->u, pp->v, pp, LC2D);
        }
      }
    }
    for(std::size_t i = 0; i < (*ite)->lines.size(); i++) {
      BDS_Point *p0 = facile[(*ite)->lines[i]->getVertex(0)];
      BDS_Point *p1 = facile[(*ite)->lines[i]->getVertex(1)];
      if(p0 && p1) {
        edgesEmbedded.push_back(p0->iD);
        edgesEmbedded.push_back(p1->iD);
      }
    }
    ++ite;
  }

  for(std::size_t i = 0; i < edgeLoops_BDS.size(); i++) {
    std::vector<BDS_Point *> &edgeLoop_BDS = edgeLoops_BDS[i];
    for(std::size_t j = 0; j < edgeLoop_BDS.size(); j++) {
      BDS_Point *pp = edgeLoop_BDS[j];
      perturbation.place(doc, count++, pp->u, pp->v, pp, LC2D);
    }
  }

  // Increase the size of the bounding box, add 4 points that enclose
  // the domain, use negative number to distinguish those fake
  // vertices

  if(du / dv < 1200 && dv / du < 1200) {
    // Fix a bug here if the size of the box is zero
    bbox.makeCube();
  }

  bbox *= 3.5;
  GPoint bb[4] = {GPoint(bbox.min().x(), bbox.min().y(), 0),
                  GPoint(bbox.min().x(), bbox.max().y(), 0),
                  GPoint(bbox.max().x(), bbox.min().y(), 0),
                  GPoint(bbox.max().x(), bbox.max().y(), 0)};
  for(int ip = 0; ip < 4; ip++) {
    BDS_Point *pp = m->add_point(-ip - 1, bb[ip].x(), bb[ip].y(), gf);
    m->add_geom(gf->tag(), 2);
    BDS_GeomEntity *g = m->get_geom(gf->tag(), 2);
    pp->g = g;
    doc.points[nbPointsTotal + ip].where.h = bb[ip].x();
    doc.points[nbPointsTotal + ip].where.v = bb[ip].y();
    doc.points[nbPointsTotal + ip].adjacent = nullptr;
    doc.points[nbPointsTotal + ip].data = pp;
  }

  // Use "fast" inhouse recursive algo to generate the triangulation
  // At this stage the triangulation is not what we need
  //   -) It does not necessary recover the boundaries
  //   -) It contains triangles outside the domain (the first edge
  //      loop is the outer one)
  Msg::Debug("Meshing of the convex hull (%d nodes)", nbPointsTotal);

  try {
    doc.MakeMeshWithPoints();
  } catch(std::runtime_error &e) {
    Msg::Error("%s", e.what());
  }

  for(int i = 0; i < doc.numTriangles; i++) {
    int a = doc.triangles[i].a;
    int b = doc.triangles[i].b;
    int c = doc.triangles[i].c;
    int n = doc.numPoints;
    if(a < 0 || a >= n || b < 0 || b >= n || c < 0 || c >= n) {
      Msg::Warning("Skipping bad triangle %d", i);
      continue;
    }
    BDS_Point *p1 = (BDS_Point *)doc.points[doc.triangles[i].a].data;
    BDS_Point *p2 = (BDS_Point *)doc.points[doc.triangles[i].b].data;
    BDS_Point *p3 = (BDS_Point *)doc.points[doc.triangles[i].c].data;
    m->add_triangle(p1->iD, p2->iD, p3->iD);
  }
}

// Builds An initial triangular mesh that respects the boundaries of
// the domain, including embedded points and surfaces

bool meshGenerator(GFace *gf, int RECUR_ITER, bool repairSelfIntersecting1dMesh,
                   MeshExtent extent, bool debug,
                   std::vector<GEdge *> *replacementEdges)
{
  if(CTX::instance()->debugSurface > 0 &&
     gf->tag() != CTX::instance()->debugSurface) {
    gf->meshStatistics.status = GFace::DONE;
    return true;
  }
  if(CTX::instance()->debugSurface > 0) debug = true;

  BDS_GeomEntity CLASS_F(1, 2);
  BDS_GeomEntity CLASS_EXTERIOR(1, 3);
  std::map<BDS_Point *, MVertex *, PointLessThan> recoverMap;
  std::map<MVertex *, BDS_Point *> recoverMapInv;
  std::vector<GEdge *> edges =
    replacementEdges ? *replacementEdges : gf->edges();

  std::vector<GEdge *> emb_edges = gf->getEmbeddedEdges();
  std::set<MVertex *, MVertexPtrLessThan> all_vertices;
  if(!collectBoundaryNodes(gf, edges, emb_edges, all_vertices,
                           debug && RECUR_ITER == 0))
    return false;

  if(all_vertices.size() < 3) {
    Msg::Warning("Mesh generation of surface %d skipped: only %d nodes on "
                 "the boundary",
                 gf->tag(), all_vertices.size());
    gf->meshStatistics.status = GFace::DONE;
    return true;
  }
  else if(all_vertices.size() == 3) {
    MVertex *vv[3] = {nullptr, nullptr, nullptr};
    int i = 0;
    for(auto it = all_vertices.begin(); it != all_vertices.end(); it++) {
      vv[i++] = *it;
    }
    gf->triangles.push_back(new MTriangle(vv[0], vv[1], vv[2]));
    gf->meshStatistics.status = GFace::DONE;
    return true;
  }

  BDS_Mesh *m = nullptr;
  std::set<EdgeToRecover> edgesToRecover, edgesNotRecovered;
  std::vector<SPoint2> projected;
  const auto triangulate = [&]() {
    m = new BDS_Mesh;
    std::vector<BDS_Point *> points;
    SBoundingBox3d bbox;
    buildBDSPoints(gf, all_vertices, m, points, bbox, recoverMap, recoverMapInv,
                   projected);
    initialTriangulation(gf, m, points, bbox, all_vertices, recoverMapInv,
                         replacementEdges, RECUR_ITER, !projected.empty());
    if(debug && RECUR_ITER == 0) debugViews(m, gf, "initial");
    return recoverBoundaryEdges(gf, m, edges, emb_edges, recoverMapInv,
                                edgesToRecover, edgesNotRecovered);
  };

  EdgeRecovery rec = triangulate();
  if(rec == EdgeRecovery::Crossed && repairSelfIntersecting1dMesh &&
     CTX::instance()->mesh.repairSelfIntersecting1dMesh == 2 &&
     !RECUR_ITER && !replacementEdges && emb_edges.empty() &&
     !gf->meshStatistics.refineAllEdges &&
     projectBoundary(gf, edges, recoverMapInv, projected)) {
    // Keep the original crossings for the usual subdivision if the
    // projected boundary also crosses. Neither attempt moves a 3D node.
    std::unique_ptr<BDS_Mesh> original(m);
    auto nodes = std::move(recoverMapInv);
    auto crossed = std::move(edgesNotRecovered);
    recoverMap.clear();
    recoverMapInv.clear();
    edgesToRecover.clear();
    edgesNotRecovered.clear();
    Msg::Info("Surface %d: retrying with projected boundary nodes", gf->tag());
    rec = triangulate();
    if(rec == EdgeRecovery::Crossed)
      rec = splitCrossingEdges(gf, nodes, crossed, RECUR_ITER,
                               repairSelfIntersecting1dMesh, debug);
  }
  else if(rec == EdgeRecovery::Crossed)
    rec = splitCrossingEdges(gf, recoverMapInv, edgesNotRecovered, RECUR_ITER,
                             repairSelfIntersecting1dMesh, debug);
  if(rec != EdgeRecovery::Recovered) {
    delete m;
    if(rec == EdgeRecovery::Deferred) return true;
    if(rec == EdgeRecovery::Retry &&
       RECUR_ITER < CTX::instance()->mesh.maxRetries)
      return meshGenerator(gf, RECUR_ITER + 1, repairSelfIntersecting1dMesh,
                           extent, debug, replacementEdges);
    return false;
  }

  if(RECUR_ITER > 0)
    Msg::Info(":-) All edges recovered after %d iteration%s", RECUR_ITER,
              (RECUR_ITER > 1) ? "s" : "");

  Msg::Debug("Boundary edges recovered for surface %d", gf->tag());

  colorExteriorTriangles(m, &CLASS_F, &CLASS_EXTERIOR, true);

  auto ite = emb_edges.begin();
  while(ite != emb_edges.end()) {
    if(!(*ite)->isMeshDegenerated())
      recoverEdge(m, gf, *ite, recoverMapInv, &edgesToRecover,
                  &edgesNotRecovered, 2);
    ++ite;
  }

  // compute characteristic lengths at vertices
  if(CTX::instance()->mesh.algo2d != ALGO_2D_BAMG &&
     extent == MeshExtent::Full) {
    Msg::Debug("Computing mesh size field at mesh nodes %d",
               edgesToRecover.size());
    computeSizeField(m, recoverMap);
  }

  if(!pruneAndCleanupBDS(m, &CLASS_F)) {
    Msg::Error("Surface %d: its boundary does not enclose it in the parametric "
               "plane", gf->tag());
    delete m;
    gf->meshStatistics.status = GFace::FAILED;
    return false;
  }

  if(debug) debugViews(m, gf, "recovered");

  {
    int nb_swap;
    Msg::Debug("Delaunizing the initial mesh");
    delaunayizeBDS(gf, *m, nb_swap);
  }

  Msg::Debug("Starting to add internal nodes");
  // start mesh generation
  if(!algoDelaunay2D(gf) && extent == MeshExtent::Full) {
    refineMeshBDS(gf, *m, CTX::instance()->mesh.refineSteps, true,
                  &recoverMapInv, nullptr);
    refineMeshBDS(gf, *m, CTX::instance()->mesh.refineSteps, false,
                  &recoverMapInv, nullptr);
  }

  gf->meshStatistics.status = GFace::DONE;

  // fill the small gmsh structures
  BDS2GMSH(m, gf, recoverMap);

  std::vector<MQuadrangle *> blQuads;
  std::vector<MTriangle *> blTris;
  std::set<MVertex *, MVertexPtrLessThan> verts;

  bool infty =
    setupBackgroundMesh(gf, extent == MeshExtent::Full, nullptr, nullptr);

  if(extent == MeshExtent::Full)
    modifyInitialMeshForBoundaryLayers(gf, blQuads, blTris, verts, debug);

  if(algoDelaunay2D(gf) && extent == MeshExtent::Full)
    runDelaunayAlgorithm(gf, infty, true, nullptr, nullptr, nullptr);

  if(debug) {
    char name[256];
    sprintf(name, "real%d.pos", gf->tag());
    outputScalarField(m->triangles, name, 0, gf);
    sprintf(name, "param%d.pos", gf->tag());
    outputScalarField(m->triangles, name, 1, gf);
  }

  delete m;

  insertBoundaryLayerElements(gf, blQuads, blTris, verts);

  splitElementsInBoundaryLayerIfNeeded(gf);

  if(extent != MeshExtent::BoundaryLayerRemesh) recombineSurfaceMesh(gf);

  finishSurfaceMesh(gf);

  return true;
}

// this function buils a list of BDS points that are consecutive in one given
// edge loop, taking care of periodic surfaces with seams; it also fills the
// recoverMap to link BDS points with mesh nodes. If merged is given, the nodes
// that cannot be told apart in the parametric plane are merged and the chains
// of merged nodes returned, for restoreMergedBoundaryNodes. With reorder, a
// curve that does not follow the previous one in the parametric plane is
// exchanged with one further in the loop that does: the order of the loop is
// only topological, and cannot tell apart the curves that leave a point
// shared by more than two of them (e.g. the pole of a sphere cut there)

static bool buildConsecutiveListOfVertices(
  GFace *gf, GEdgeLoop &gel, std::vector<BDS_Point *> &result,
  SBoundingBox3d &bbox, BDS_Mesh *m,
  std::map<BDS_Point *, MVertex *, PointLessThan> &recoverMap, int &count,
  int countTot, double tol, bool seam_the_first = false,
  std::vector<std::vector<MVertex *>> *merged = nullptr, bool reorder = false,
  bool projectEnds = false)
{
  result.clear();
  count = 0;

  // building the list of nodes in the parametric space for periodic surfaces is
  // tricky:
  // 1) both reparametrizations of the seams must be tested, as the topological
  //    representation does not know which one to use
  // 2) both orientations of curves must be tested, as the topological
  //    representation of periodic curves cannot distinguish them
  // 3) reparametrization of curves on surfaces can lead to slightly different
  //    parametric coordinates, especially with OpenCASCADE - so a tolerance is
  //    needed
  std::vector<GEdgeSigned> signedEdges(gel.begin(), gel.end());
  std::vector<SPoint2> coords;
  std::vector<MVertex *> verts;

  // the side of each seam that the list went along already (1 or -1): when
  // reordering, the second time has to be on the other one
  std::map<GEdge *, int> side;

  // does this curve start, by either of its ends, where the list ends?
  auto follows = [&](GEdge *ge) {
    Range<double> range = ge->parBoundsOnFace(gf);
    bool seam = ge->isSeam(gf);
    auto used = side.find(ge);
    int done = (used != side.end()) ? used->second : 0;
    for(int end = 0; end < 2; end++) {
      GVertex *gv = end ? ge->getEndVertex() : ge->getBeginVertex();
      if(!gv || gv->mesh_vertices.empty() ||
         gv->mesh_vertices[0] != verts.back())
        continue;
      double t = end ? range.high() : range.low();
      if((done != 1 &&
          coords.back().distance(ge->reparamOnFace(gf, t, 1)) < tol) ||
         (seam && done != -1 &&
          coords.back().distance(ge->reparamOnFace(gf, t, -1)) < tol))
        return true;
    }
    return false;
  };

#if 0 // for debugging - don't remove
  printf("curve loop for surface %d\n", gf->tag());
  for(std::size_t i = 0; i < signedEdges.size(); i++) {
    GEdge *ge = signedEdges[i].getEdge();
    bool seam = ge->isSeam(gf);
    Range<double> range = ge->parBoundsOnFace(gf);
    printf("  curve %d: ", ge->tag());
    SPoint2 p;
    p = ge->reparamOnFace(gf, range.low(), 1);
    printf("beg (%g,%g) ", p.x(), p.y());
    if(seam) {
      p = ge->reparamOnFace(gf, range.low(), -1);
      printf("beg_alt (%g,%g) ", p.x(), p.y());
    }
    p = ge->reparamOnFace(gf, range.high(), 1);
    printf("end (%g,%g) ", p.x(), p.y());
    if(seam) {
      p = ge->reparamOnFace(gf, range.high(), -1);
      printf("end_alt (%g,%g) ", p.x(), p.y());
    }
    printf("\n");
  }
#endif

  for(int initial_dir = 0; initial_dir < 2; initial_dir++) {
    if(coords.size()) break; // we succeeded with initial_dir == 0

    signedEdges.assign(gel.begin(), gel.end());
    side.clear();
    std::vector<bool> exchanged(signedEdges.size(), false);
    // put at position i a curve further in the loop that follows the list
    auto exchange = [&](std::size_t i) {
      if(!reorder || exchanged[i]) return false;
      for(std::size_t j = i + 1; j < signedEdges.size(); j++) {
        if(!follows(signedEdges[j].getEdge())) continue;
        std::swap(signedEdges[i], signedEdges[j]);
        exchanged[i] = true;
        return true;
      }
      return false;
    };

    for(std::size_t i = 0; i < signedEdges.size(); i++) {
      std::vector<SPoint2> p, p_alt, p_rev, p_alt_rev;
      std::vector<MVertex *> v, v_rev;
      GEdge *ge = signedEdges[i].getEdge();
      bool seam = ge->isSeam(gf);
      Range<double> range = ge->parBoundsOnFace(gf);

      // get parametric coordinates of curve nodes on the surface, with both
      // possible values for seams
      if(ge->getBeginVertex()) {
        p.push_back(ge->reparamOnFace(gf, range.low(), 1));
        if(seam) p_alt.push_back(ge->reparamOnFace(gf, range.low(), -1));
        v.push_back(ge->getBeginVertex()->mesh_vertices[0]);
      }
      for(std::size_t j = 0; j < ge->mesh_vertices.size(); j++) {
        double u;
        ge->mesh_vertices[j]->getParameter(0, u);
        p.push_back(ge->reparamOnFace(gf, u, 1));
        if(seam) p_alt.push_back(ge->reparamOnFace(gf, u, -1));
        v.push_back(ge->mesh_vertices[j]);
      }
      if(ge->getEndVertex()) {
        p.push_back(ge->reparamOnFace(gf, range.high(), 1));
        if(seam) p_alt.push_back(ge->reparamOnFace(gf, range.high(), -1));
        v.push_back(ge->getEndVertex()->mesh_vertices[0]);
      }

      if(projectEnds) {
        // Use the common vertex's image for both pcurves. Keep all 3D
        // nodes and interior parameters, and never cross a periodic cut.
        if(seam || !ge->getBeginVertex() || !ge->getEndVertex() ||
           v.size() < 3 || v.front() == v.back())
          return false;
        for(std::size_t k : {std::size_t(0), v.size() - 1}) {
          const SPoint3 x = v[k]->point();
          const SPoint2 uv = gf->parFromPoint(x);
          for(int d = 0; d < 2; d++)
            if(gf->periodic(d) &&
               std::abs(uv[d] - p[k][d]) >= 0.5 * gf->period(d))
              return false;
          // Both images must be close on the scale of the end segment.
          const double h = x.distance(v[k ? k - 1 : 1]->point());
          auto close = [&](const SPoint2 &q) {
            const GPoint y = gf->point(q);
            return y.succeeded() &&
                   x.distance(SPoint3(y.x(), y.y(), y.z())) < 0.1 * h;
          };
          if(!close(p[k]) || !close(uv)) return false;
          p[k] = uv;
        }
      }

      // get the reverse mesh
      p_rev = p;
      std::reverse(p_rev.begin(), p_rev.end());
      if(seam) {
        p_alt_rev = p_alt;
        std::reverse(p_alt_rev.begin(), p_alt_rev.end());
      }
      v_rev = v;
      std::reverse(v_rev.begin(), v_rev.end());

      if(i == 0) {
        // choose which mesh to consider for the first curve in the loop
        if(initial_dir == 0) {
          if(seam && seam_the_first)
            coords = p_alt;
          else
            coords = p;
          verts = v;
        }
        else {
          if(seam && seam_the_first)
            coords = p_alt_rev;
          else
            coords = p_rev;
          verts = v_rev;
        }
        if(seam && reorder) side[ge] = seam_the_first ? -1 : 1;
      }
      else {
        // Preserve the topological junction before choosing the closest
        // parametric image. OCC pcurves can require a large UV tolerance: it
        // must not let a different endpoint replace the current mesh vertex.
        const double incompatible = std::numeric_limits<double>::infinity();
        double dist1 = verts.back() == v.front() ?
                         coords.back().distance(p.front()) : incompatible;
        double dist2 = verts.back() == v_rev.front() ?
                         coords.back().distance(p_rev.front()) : incompatible;
        if(!seam) {
          if(dist1 < dist2 && dist1 < tol) {
            coords.pop_back();
            coords.insert(coords.end(), p.begin(), p.end());
            verts.pop_back();
            verts.insert(verts.end(), v.begin(), v.end());
          }
          else if(dist2 < dist1 && dist2 < tol) {
            coords.pop_back();
            coords.insert(coords.end(), p_rev.begin(), p_rev.end());
            verts.pop_back();
            verts.insert(verts.end(), v_rev.begin(), v_rev.end());
          }
          else if(exchange(i)) {
            i--;
            continue;
          }
          else {
            Msg::Debug("Distances (%g, %g) in parametric space larger than "
                       "tolerance (%g) between end of curve %d and "
                       "begining of curve %d...",
                       dist1, dist2, tol, signedEdges[i - 1].getEdge()->tag(),
                       ge->tag());
            if(initial_dir == 0) {
              Msg::Debug("... will try with alternate initial orientation");
              coords.clear();
              verts.clear();
              break;
            }
            else {
              Msg::Debug("... will try with larger tolerance");
              return false;
            }
          }
        }
        else {
          double dist3 = verts.back() == v.front() ?
                           coords.back().distance(p_alt.front()) : incompatible;
          double dist4 = verts.back() == v_rev.front() ?
                           coords.back().distance(p_alt_rev.front()) : incompatible;
          auto used = side.find(ge);
          if(used != side.end()) {
            if(used->second == 1)
              dist1 = dist2 = incompatible;
            else
              dist3 = dist4 = incompatible;
          }
          if(dist1 < dist2 && dist1 < dist3 && dist1 < dist4 && dist1 < tol) {
            coords.pop_back();
            coords.insert(coords.end(), p.begin(), p.end());
            verts.pop_back();
            verts.insert(verts.end(), v.begin(), v.end());
            if(reorder) side[ge] = 1;
          }
          else if(dist2 < dist1 && dist2 < dist3 && dist2 < dist4 &&
                  dist2 < tol) {
            coords.pop_back();
            coords.insert(coords.end(), p_rev.begin(), p_rev.end());
            verts.pop_back();
            verts.insert(verts.end(), v_rev.begin(), v_rev.end());
            if(reorder) side[ge] = 1;
          }
          else if(dist3 < dist1 && dist3 < dist2 && dist3 < dist4 &&
                  dist3 < tol) {
            coords.pop_back();
            coords.insert(coords.end(), p_alt.begin(), p_alt.end());
            verts.pop_back();
            verts.insert(verts.end(), v.begin(), v.end());
            if(reorder) side[ge] = -1;
          }
          else if(dist4 < dist1 && dist4 < dist2 && dist4 < dist3 &&
                  dist4 < tol) {
            coords.pop_back();
            coords.insert(coords.end(), p_alt_rev.begin(), p_alt_rev.end());
            verts.pop_back();
            verts.insert(verts.end(), v_rev.begin(), v_rev.end());
            if(reorder) side[ge] = -1;
          }
          else if(exchange(i)) {
            i--;
            continue;
          }
          else {
            Msg::Debug("Distances (%g, %g, %g, %g) in parametric space larger "
                       "than tolerance (%g) between end of curve %d and "
                       "begining of seam curve %d...",
                       dist1, dist2, dist3, dist4, tol,
                       signedEdges[i - 1].getEdge()->tag(), ge->tag());
            if(initial_dir == 0) {
              Msg::Debug("... will try with alternate initial orientation");
              coords.clear();
              verts.clear();
              break;
            }
            else {
              Msg::Debug("... will try with larger tolerance");
              return false;
            }
          }
        }
      }
    }
  }

  if(verts.size() != coords.size()) {
    Msg::Error("Wrong number of parametric coordinates for boundary nodes "
               "on surface %d",
               gf->tag());
    return false;
  }
  if(verts.empty()) {
    Msg::Debug("No nodes in 1D mesh on surface %d", gf->tag());
    return true;
  }
  double dist = coords.back().distance(coords.front());
  if(verts.back() == verts.front() && dist < tol) {
    coords.pop_back();
    verts.pop_back();
  }
  else {
    Msg::Debug("First and last node in 1D mesh of surface %d do not match "
               "(nodes %zu and %zu, parametric distance %g, tolerance %g)",
               gf->tag(), verts.front()->getNum(), verts.back()->getNum(),
               dist, tol);
    return false;
  }

  // Merge the runs of consecutive nodes that fall within the tolerance of the
  // first node of the run. The tolerance is the mismatch between the pcurves
  // at the junctions of the curves: at that scale the pcurves of tiny curves
  // fold over their neighbours, and the loop intersects itself
  if(merged) {
    std::size_t n = verts.size(), start = n;
    for(std::size_t i = 0; i < n && start == n; i++)
      if(coords[i].distance(coords[(i + n - 1) % n]) >= tol) start = i;
    if(start < n) {
      // start the loop on a node away from the previous one
      std::rotate(coords.begin(), coords.begin() + start, coords.end());
      std::rotate(verts.begin(), verts.begin() + start, verts.end());
      std::vector<SPoint2> c;
      std::vector<std::vector<MVertex *>> runs;
      for(std::size_t i = 0; i < n; i++) {
        if(i && coords[i].distance(c.back()) < tol)
          runs.back().push_back(verts[i]);
        else {
          c.push_back(coords[i]);
          runs.push_back({verts[i]});
        }
      }
      coords = c;
      verts.clear();
      for(std::size_t i = 0; i < runs.size(); i++) {
        verts.push_back(runs[i].front());
        if(runs[i].size() > 1) {
          Msg::Info("Surface %d: merging %zu boundary nodes closer than %g in "
                    "the parametric plane",
                    gf->tag(), runs[i].size(), tol);
          merged->push_back(runs[i]);
          merged->back().push_back(runs[(i + 1) % runs.size()].front());
        }
      }
    }
  }

  std::map<BDS_Point *, MVertex *, PointLessThan> recoverMapLocal;

  for(std::size_t i = 0; i < verts.size(); i++) {
    MVertex *here = verts[i];
    GEntity *ge = here->onWhat();
    BDS_Point *pp = nullptr;
    if(ge->dim() == 0) {
      // point might already be part of another loop in the same surface
      for(auto it = recoverMap.begin(); it != recoverMap.end(); ++it) {
        if(it->second == here) {
          SPoint2 param(it->first->u, it->first->v);
          double dist = coords[i].distance(param);
          if(dist < tol) {
            pp = it->first;
            break;
          }
        }
      }
    }
    if(pp == nullptr) {
      double U, V;
      SPoint2 param = coords[i];
      U = param.x();
      V = param.y();
      pp = m->add_point(count + countTot, U, V, gf);
      if(ge->dim() == 0) {
        pp->lcBGM() = BGM_MeshSize(ge, 0, 0, here->x(), here->y(), here->z());
      }
      else if(ge->dim() == 1) {
        double u;
        here->getParameter(0, u);
        pp->lcBGM() = BGM_MeshSize(ge, u, 0, here->x(), here->y(), here->z());
      }
      else {
        pp->lcBGM() = MAX_LC;
      }
      pp->lc() = pp->lcBGM();
      m->add_geom(ge->tag(), ge->dim());
      BDS_GeomEntity *g = m->get_geom(ge->tag(), ge->dim());
      pp->g = g;
      bbox += SPoint3(U, V, 0);
    }
    result.push_back(pp);
    recoverMapLocal[pp] = here;
    count++;
  }

  Msg::Debug("Succeeded finding consecutive list of nodes on surface "
             "%d, with tolerance %g",
             gf->tag(), tol);

  // we're all set!
  recoverMap.insert(recoverMapLocal.begin(), recoverMapLocal.end());

  return true;
}

static GEdge *getGEdge(GFace *gf, MVertex *v1, MVertex *v2)
{
  std::vector<GEdge *> e = gf->edges();
  for(size_t i = 0; i < e.size(); i++) {
    GEdge *ge = e[i];
    for(size_t j = 0; j < ge->lines.size(); j++) {
      MLine *l = ge->lines[j];
      if(l->getVertex(0) == v1 && l->getVertex(1) == v2) return ge;
      if(l->getVertex(1) == v1 && l->getVertex(0) == v2) return ge;
    }
  }
  return nullptr;
}

// Put back the boundary nodes merged by buildConsecutiveListOfVertices. Each
// chain holds the node that was kept, the nodes that were removed and the node
// that follows them in the loop: the triangle on the boundary edge from the
// kept node to the following one is replaced by a fan from its third node
static bool restoreMergedBoundaryNodes(
  GFace *gf, const std::vector<std::vector<MVertex *>> &merged)
{
  for(auto &c : merged) {
    MVertex *kept = c.front(), *next = c.back();
    MTriangle *found = nullptr;
    int n = 0, ik = 0, in = 0;
    for(MTriangle *t : gf->triangles) {
      int i = -1, j = -1;
      for(int k = 0; k < 3; k++) {
        if(t->getVertex(k) == kept) i = k;
        if(t->getVertex(k) == next) j = k;
      }
      if(i < 0 || j < 0) continue;
      found = t;
      ik = i;
      in = j;
      n++;
    }
    if(n != 1) return false;
    for(std::size_t k = 0; k + 2 < c.size(); k++) {
      MVertex *v[3] = {found->getVertex(0), found->getVertex(1),
                       found->getVertex(2)};
      v[ik] = c[k];
      v[in] = c[k + 1];
      gf->triangles.push_back(new MTriangle(v[0], v[1], v[2]));
    }
    found->setVertex(ik, c[c.size() - 2]);
  }
  return true;
}

// (boundaryFailed, if given, set when the surface failed before its interior
// was meshed, on its 1D mesh as it was given: not a closed loop, or edges
// that could not be recovered. Nothing before that depends on the 2D
// algorithm: MeshAdapt would start from the same 1D mesh and fail the same
// way. Not after the curves were split: MeshAdapt splits them again)
static bool meshGeneratorPeriodic(GFace *gf, int RECUR_ITER,
                                  bool repairSelfIntersecting1dMesh,
                                  bool debug = true,
                                  bool *boundaryFailed = nullptr)
{
  const auto onBoundary = [&]() {
    if(boundaryFailed) *boundaryFailed = true;
  };
  if(CTX::instance()->debugSurface > 0 &&
     gf->tag() != CTX::instance()->debugSurface) {
    gf->meshStatistics.status = GFace::DONE;
    return true;
  }
  if(CTX::instance()->debugSurface > 0) debug = true;

  std::map<BDS_Point *, MVertex *, PointLessThan> recoverMap;
  std::multimap<MVertex *, BDS_Point *> recoverMultiMapInv;

  Range<double> rangeU = gf->parBounds(0);
  Range<double> rangeV = gf->parBounds(1);

  double du = rangeU.high() - rangeU.low();
  double dv = rangeV.high() - rangeV.low();

  const double LC2D = std::sqrt(du * du + dv * dv);

  // Buid a BDS_Mesh structure that is convenient for doing the actual meshing
  // procedure
  BDS_Mesh *m = new BDS_Mesh;

  std::vector<std::vector<BDS_Point *>> edgeLoops_BDS;
  SBoundingBox3d bbox;
  int nbPointsTotal = 0;
  // the boundary nodes are only merged once the 1D mesh was found to
  // intersect itself
  std::vector<std::vector<MVertex *>> merged;
  std::vector<std::vector<MVertex *>> *toMerge =
    (RECUR_ITER > 0) ? &merged : nullptr;
  {
    for(auto it = gf->edgeLoops.begin(); it != gf->edgeLoops.end(); it++) {
      std::vector<BDS_Point *> edgeLoop_BDS;
      int nbPointsLocal;
      const double fact[6] = {1.e-12, 1.e-9, 1.e-6, 1.e-3, 1.e-2, 1.e-1};
      bool ok = false;
      for(int i = 0; i < 6; i++) {
        if(buildConsecutiveListOfVertices(gf, *it, edgeLoop_BDS, bbox, m,
                                          recoverMap, nbPointsLocal,
                                          nbPointsTotal, fact[i] * LC2D, false,
                                          toMerge)) {
          ok = true;
          break;
        }
        if(buildConsecutiveListOfVertices(
             gf, *it, edgeLoop_BDS, bbox, m, recoverMap, nbPointsLocal,
             nbPointsTotal, fact[i] * LC2D, true, toMerge)) {
          ok = true;
          break;
        }
      }
      // Let the parametric plane order the curves of the loop
      for(int i = 0; i < 6 && !ok; i++)
        for(int seamFirst = 0; seamFirst < 2 && !ok; seamFirst++)
          ok = buildConsecutiveListOfVertices(
            gf, *it, edgeLoop_BDS, bbox, m, recoverMap, nbPointsLocal,
            nbPointsTotal, fact[i] * LC2D, seamFirst, toMerge, true);
      // On a thin cylindrical strip bounded by two curves, the pcurves
      // can disagree by the full width of the strip at both tips. Retry
      // with the shared vertices projected onto the cylinder.
      if(!ok && gf->getNativeType() == GEntity::OpenCascadeModel &&
         gf->geomType() == GEntity::Cylinder && gf->edgeLoops.size() == 1 &&
         it->count() == 2)
        ok = buildConsecutiveListOfVertices(
          gf, *it, edgeLoop_BDS, bbox, m, recoverMap, nbPointsLocal,
          nbPointsTotal, fact[0] * LC2D, false, nullptr, false, true);
      if(!ok) {
        gf->meshStatistics.status = GFace::FAILED;
        Msg::Error("The 1D mesh seems not to be forming a closed loop");
        onBoundary();
        delete m;
        return false;
      }
      nbPointsTotal += nbPointsLocal;
      edgeLoops_BDS.push_back(edgeLoop_BDS);
    }
  }

  {
    auto it = recoverMap.begin();
    std::map<MVertex *, BDS_Point *> INV;
    for(; it != recoverMap.end(); ++it) {
      recoverMultiMapInv.insert(std::make_pair(it->second, it->first));

      auto it2 = INV.find(it->second);
      if(it2 != INV.end()) {
        it->first->_periodicCounterpart = it2->second;
        it2->second->_periodicCounterpart = it->first;
      }
      INV[it->second] = it->first;
    }
  }

  // A seam that is only once in the loops bounds the surface on one side
  // only, the other side being in a part of the periodic surface that was cut
  // away (a torus cut through the crossing of its two seams): find that side
  // from the first mesh edge of the seam in the loops, so that the other one
  // is left out of the boundary used to tell if a point is in the surface
  std::map<GEdge *, int> seamSide;
  for(GEdge *ge : gf->edges()) {
    if(!ge->isSeam(gf) || ge->lines.empty() || seamSide.count(ge)) continue;
    int n = 0;
    for(auto &loop : gf->edgeLoops) n += loop.count(ge);
    if(n != 1) continue;
    Range<double> range = ge->parBoundsOnFace(gf);
    MVertex *v[2] = {ge->lines[0]->getVertex(0), ge->lines[0]->getVertex(1)};
    double t[2];
    for(int i = 0; i < 2; i++) {
      if(v[i]->onWhat() == ge)
        v[i]->getParameter(0, t[i]);
      else
        t[i] = (ge->getBeginVertex() &&
                ge->getBeginVertex()->mesh_vertices[0] == v[i]) ?
                 range.low() : range.high();
    }
    for(auto &loop : edgeLoops_BDS) {
      for(std::size_t j = 0; j < loop.size(); j++) {
        BDS_Point *p[2] = {loop[j], loop[(j + 1) % loop.size()]};
        MVertex *w[2] = {recoverMap[p[0]], recoverMap[p[1]]};
        if(w[0] == v[1] && w[1] == v[0]) std::swap(p[0], p[1]);
        else if(w[0] != v[0] || w[1] != v[1]) continue;
        double d[2] = {0., 0.};
        for(int i = 0; i < 2; i++) {
          SPoint2 uv(p[i]->u, p[i]->v);
          d[0] += uv.distance(ge->reparamOnFace(gf, t[i], 1));
          d[1] += uv.distance(ge->reparamOnFace(gf, t[i], -1));
        }
        seamSide[ge] = (d[0] <= d[1]) ? 1 : -1;
      }
    }
  }

  std::vector<SPoint2> true_boundary;
  trueBoundary(gf, true_boundary, debug, &seamSide);

  if(nbPointsTotal < 3) {
    Msg::Warning("Mesh generation of surface %d skipped: only %d nodes on "
                 "the boundary",
                 gf->tag(), nbPointsTotal);
    gf->meshStatistics.status = GFace::DONE;
    delete m;
    return true;
  }
  else if(nbPointsTotal == 3) {
    MVertex *vv[3] = {nullptr, nullptr, nullptr};
    int i = 0;
    for(auto it = recoverMap.begin(); it != recoverMap.end(); it++) {
      vv[i++] = it->second;
    }
    if(vv[0] && vv[1] && vv[2])
      gf->triangles.push_back(new MTriangle(vv[0], vv[1], vv[2]));
    gf->meshStatistics.status = GFace::DONE;
    delete m;
    return true;
  }

  // Use a divide & conquer type algorithm to create a triangulation.  We add to
  // the triangulation a box with 4 points that encloses the domain.

  std::vector<int> edgesEmbedded;

  initialTriangulationPeriodic(gf, m, recoverMap, edgeLoops_BDS, edgesEmbedded,
                               bbox, nbPointsTotal, du, dv, LC2D, RECUR_ITER);

  // Recover the boundary edges and compute characteristic lenghts using mesh
  // edge spacing
  BDS_GeomEntity CLASS_F(1, 2);
  BDS_GeomEntity CLASS_E(1, 1);
  BDS_GeomEntity CLASS_EXTERIOR(3, 2);

  if(debug) debugViews(m, gf, "initial");

  bool _fatallyFailed;

  for(std::size_t i = 0; i < edgesEmbedded.size() / 2; i++) {
    BDS_Edge *e = m->recover_edge(edgesEmbedded[2 * i],
                                  edgesEmbedded[2 * i + 1], _fatallyFailed);
    if(!e) {
      Msg::Error("Impossible to recover the edge %d %d", edgesEmbedded[2 * i],
                 edgesEmbedded[2 * i + 1]);
      gf->meshStatistics.status = GFace::FAILED;
      onBoundary();
      delete m;
      return false;
    }
    else
      e->g = &CLASS_E;
  }

  std::set<EdgeToRecover> edgesNotRecovered;

  bool doItAgain = gf->meshStatistics.refineAllEdges;
  for(std::size_t i = 0; i < edgeLoops_BDS.size(); i++) {
    std::vector<BDS_Point *> &edgeLoop_BDS = edgeLoops_BDS[i];
    for(std::size_t j = 0; j < edgeLoop_BDS.size(); j++) {
      int num1 = edgeLoop_BDS[j]->iD;
      int num2 = edgeLoop_BDS[(j + 1) % edgeLoop_BDS.size()]->iD;
      BDS_Edge *e = m->find_edge(num1, num2);
      if(!e) {
        e = m->recover_edge(num1, num2, _fatallyFailed);
        BDS_Point *p1 = m->find_point(num1);
        BDS_Point *p2 = m->find_point(num2);
        MVertex *v1 = recoverMap[p1];
        MVertex *v2 = recoverMap[p2];
        GEdge *ge = getGEdge(gf, v1, v2);
        if(ge) edgesNotRecovered.insert(EdgeToRecover(num1, num2, ge));
        if(!e) { doItAgain = true; }
        else {
          e->g = &CLASS_E;
        }
      }
      else
        e->g = &CLASS_E;
    }
  }

  if(doItAgain) {
    std::ostringstream sstream;
    for(auto itr = edgesNotRecovered.begin(); itr != edgesNotRecovered.end();
        ++itr)
      sstream << " " << itr->ge->tag() << "("
              << (itr->ge->getBeginVertex() ? itr->ge->getBeginVertex()->tag() :
                                              -1)
              << ","
              << (itr->ge->getEndVertex() ? itr->ge->getEndVertex()->tag() : -1)
              << ")";
    // before the serialization and any change to the curve meshes shared
    // with the surfaces meshed already
    if(!repairSelfIntersecting1dMesh) {
      Msg::Error("Surface %d: %d intersections in the 1D mesh (curves%s), "
                 "not subdivided%s",
                 gf->tag(), edgesNotRecovered.size(), sstream.str().c_str(),
                 noSubdivisionHint());
      gf->meshStatistics.status = GFace::FAILED;
      onBoundary();
      delete m;
      return false;
    }
    // this block is not thread safe. 2D mesh will be serialized for surfaces
    // that have their 1D mesh self-intersect
    if(Msg::GetNumThreads() != 1) {
      gf->meshStatistics.status = GFace::PENDING;
      delete m;
      Msg::Info("Surface %d has self-intersections in its 1D mesh: serializing "
                "this one",
                gf->tag());
      return true;
    }

    // an edge that is on no curve (e.g. a degenerate edge at the pole of a
    // sphere) cannot be split: trying again would fail the same way
    if(edgesNotRecovered.empty() && !gf->meshStatistics.refineAllEdges) {
      Msg::Error("Surface %d: could not recover a boundary edge in the "
                 "initial mesh",
                 gf->tag());
      gf->meshStatistics.status = GFace::FAILED;
      onBoundary();
      delete m;
      return false;
    }

    if(!gf->meshStatistics.refineAllEdges)
      Msg::Info(":-( There are %d intersections in the 1D mesh (curves%s)",
                edgesNotRecovered.size(), sstream.str().c_str());
    Msg::Info("8-| Splitting those edges and trying again");
    if(gf->meshStatistics.refineAllEdges) {
      std::vector<GEdge *> eds = gf->edges();
      edgesNotRecovered.clear();
      for(size_t i = 0; i < eds.size(); i++) {
        const std::size_t NN = eds[i]->lines.size() ? 1 : 0;
        for(size_t j = 0; j < NN; j++) {
          MVertex *v1 = eds[i]->lines[j]->getVertex(0);
          MVertex *v2 = eds[i]->lines[j]->getVertex(1);
          auto itp1 = recoverMultiMapInv.lower_bound(v1);
          auto itp2 = recoverMultiMapInv.lower_bound(v2);
          if(itp1 != recoverMultiMapInv.end() &&
             itp2 != recoverMultiMapInv.end())
            edgesNotRecovered.insert(
              EdgeToRecover(itp1->second->iD, itp2->second->iD, eds[i]));
        }
      }
    }
    remeshUnrecoveredEdges(recoverMultiMapInv, edgesNotRecovered,
                           gf->meshStatistics.refineAllEdges);
    gf->meshStatistics.refineAllEdges = false;
    // delete the mesh
    if(debug) {
      char name[245];
      sprintf(name, "surface%d-initial-real-afterITER%d.pos", gf->tag(),
              RECUR_ITER);
      outputScalarField(m->triangles, name, 0, gf);
      sprintf(name, "surface%d-initial-param-afterITER%d.pos", gf->tag(),
              RECUR_ITER);
      outputScalarField(m->triangles, name, 1, gf);
    }
    delete m;
    if(RECUR_ITER < CTX::instance()->mesh.maxRetries) {
      return meshGeneratorPeriodic(gf, RECUR_ITER + 1,
                                   repairSelfIntersecting1dMesh, debug);
    }
    return false;
  }

  if(RECUR_ITER > 0)
    Msg::Info(":-) All edges recovered after %d iteration%s", RECUR_ITER,
              (RECUR_ITER > 1) ? "s" : "");

  colorExteriorTriangles(m, &CLASS_F, &CLASS_EXTERIOR, false);

  if(!pruneAndCleanupBDS(m, &CLASS_F)) {
    Msg::Error("Surface %d: its boundary does not enclose it in the parametric "
               "plane", gf->tag());
    delete m;
    gf->meshStatistics.status = GFace::FAILED;
    onBoundary();
    return false;
  }

  if(debug) debugViews(m, gf, "recovered");

  if(algoDelaunay2D(gf)) {
    // Call this function to untangle elements in Cartesian space
    Msg::Debug("Delaunizing the initial mesh");
    int nb_swap;
    delaunayizeBDS(gf, *m, nb_swap);
  }
  else {
    // tag points that are degenerated
    modifyInitialMeshToRemoveDegeneracies(gf, *m, &recoverMap);

    Msg::Debug("Delaunizing the initial mesh");
    int nb_swap;
    delaunayizeBDS(gf, *m, nb_swap);

    refineMeshBDS(gf, *m, CTX::instance()->mesh.refineSteps, true, nullptr,
                  &recoverMap, &true_boundary);
    if(debug) debugViews(m, gf, "phase1");
    if(debug) debugViews(m, gf, "phase2");
    refineMeshBDS(gf, *m, -CTX::instance()->mesh.refineSteps, false, nullptr,
                  &recoverMap, &true_boundary);
    if(debug) debugViews(m, gf, "phase3");
    if(debug) debugViews(m, gf, "phase4");

    if(gf->meshStatistics.status == GFace::FAILED &&
       !repairSelfIntersecting1dMesh) {
      Msg::Error("Surface %d: meshing failed, its bounding curves not "
                 "subdivided%s",
                 gf->tag(), noSubdivisionHint());
      delete m;
      return false;
    }

    // refining the bounding curves does not always help, e.g. near the apex
    // of a cone, where the circumference always ends up smaller than the mesh
    // size: stop after a few attempts, as each one doubles the number of nodes
    if(gf->meshStatistics.status == GFace::FAILED &&
       gf->meshStatistics.nbRefineAllEdges < 3) {
      // splitall
      gf->meshStatistics.status = GFace::PENDING;
      gf->meshStatistics.refineAllEdges = true;
      gf->meshStatistics.nbRefineAllEdges++;
      delete m;
      Msg::Info("Serializing surface %d and refining all its bounding edges",
                gf->tag());
      return true;
    }
    else {
      if(gf->meshStatistics.status == GFace::FAILED)
        Msg::Warning("Elements remain invalid in surface %d after refining "
                     "its bounding curves %d times",
                     gf->tag(), gf->meshStatistics.nbRefineAllEdges);
      gf->meshStatistics.status = GFace::DONE;
    }

    if(debug) {
      char name[245];
      sprintf(name, "surface%d-just-real.pos", gf->tag());
      outputScalarField(m->triangles, name, 0, gf);
    }
  }

  // This is a structure that we need only for periodic cases. We will duplicate
  // the vertices (MVertex) that are on seams

  std::map<MVertex *, MVertex *> equivalence;
  std::map<MVertex *, SPoint2> parametricCoordinates;
  if(algoDelaunay2D(gf)) {
    std::map<MVertex *, BDS_Point *> invertMap;
    auto it = recoverMap.begin();
    while(it != recoverMap.end()) {
      // we have twice vertex MVertex with 2 different coordinates
      MVertex *mv1 = it->second;
      BDS_Point *bds = it->first;
      auto invIt = invertMap.find(mv1);
      if(invIt != invertMap.end()) {
        // create a new "fake" vertex that will be destroyed afterwards
        MVertex *mv2 = nullptr;
        if(mv1->onWhat()->dim() == 1) {
          double t;
          mv1->getParameter(0, t);
          mv2 = new MEdgeVertex(mv1->x(), mv1->y(), mv1->z(), mv1->onWhat(), t,
                                0, ((MEdgeVertex *)mv1)->getLc());
        }
        else if(mv1->onWhat()->dim() == 0) {
          mv2 = new MVertex(mv1->x(), mv1->y(), mv1->z(), mv1->onWhat());
        }
        else
          Msg::Error("Could not reconstruct seam");
        if(mv2) {
          it->second = mv2;
          equivalence[mv2] = mv1;
          parametricCoordinates[mv2] = SPoint2(bds->u, bds->v);
          invertMap[mv2] = bds;
        }
      }
      else {
        parametricCoordinates[mv1] = SPoint2(bds->u, bds->v);
        invertMap[mv1] = bds;
      }
      ++it;
    }
  }

  // fill the small gmsh structures
  BDS2GMSH(m, gf, recoverMap);

  if(debug) debugViews(m, gf, "final");

  bool infty =
    setupBackgroundMesh(gf, true, &equivalence, &parametricCoordinates);

  bool onlyInitialMesh = (gf->getMeshingAlgo() == ALGO_2D_INITIAL_ONLY);

  if(!onlyInitialMesh) {
    // boundary layer
    std::vector<MQuadrangle *> blQuads;
    std::vector<MTriangle *> blTris;
    std::set<MVertex *, MVertexPtrLessThan> verts;
    modifyInitialMeshForBoundaryLayers(gf, blQuads, blTris, verts, debug);
    insertBoundaryLayerElements(gf, blQuads, blTris, verts);
  }

  if(algoDelaunay2D(gf) && !onlyInitialMesh)
    runDelaunayAlgorithm(gf, infty, false, &equivalence, &parametricCoordinates,
                         &true_boundary);

  if(debug) {
    char name[256];
    sprintf(name, "real%d.pos", gf->tag());
    outputScalarField(m->triangles, name, 0, gf);
    sprintf(name, "param%d.pos", gf->tag());
    outputScalarField(m->triangles, name, 1, gf);
  }

  // remove fake duplicate nodes on seams
  for(auto eq : equivalence) delete eq.first;

  // delete the mesh
  delete m;

  if(!repairDuplicateTriangles(gf)) {
    if(switchesToMeshAdapt(gf))
      Msg::Info("Surface %d has duplicate triangles: the mesh size is too "
                "large for this periodic surface, trying MeshAdapt",
                gf->tag());
    else
      Msg::Error("Surface %d has duplicate triangles: the mesh size is too "
                 "large for this periodic surface",
                 gf->tag());
    gf->meshStatistics.status = GFace::FAILED;
    return false;
  }

  if(!restoreMergedBoundaryNodes(gf, merged)) {
    Msg::Error("Surface %d: could not restore the merged boundary nodes",
               gf->tag());
    gf->meshStatistics.status = GFace::FAILED;
    return false;
  }

  recombineSurfaceMesh(gf);

  gf->meshStatistics.status = GFace::DONE;

  finishSurfaceMesh(gf);

  return true;
}

void deMeshGFace::operator()(GFace *gf)
{
  if(gf->isFullyDiscrete()) return;
  gf->deleteMesh();
  gf->meshStatistics.status = GFace::PENDING;
  gf->meshStatistics.nbTriangle = gf->meshStatistics.nbEdge = 0;
}

static double TRIANGLE_VALIDITY(GFace *gf, MTriangle *t)
{
  SPoint2 p1, p2, p3;
  reparamMeshVertexOnFace(t->getVertex(0), gf, p1);
  reparamMeshVertexOnFace(t->getVertex(1), gf, p2);
  reparamMeshVertexOnFace(t->getVertex(2), gf, p3);
  SVector3 N1 = gf->normal(p1);
  SVector3 N2 = gf->normal(p2);
  SVector3 N3 = gf->normal(p3);
  SVector3 N = N1 + N2 + N3;
  N.normalize();
  SVector3 d1(t->getVertex(1)->x() - t->getVertex(0)->x(),
              t->getVertex(1)->y() - t->getVertex(0)->y(),
              t->getVertex(1)->z() - t->getVertex(0)->z());
  SVector3 d2(t->getVertex(2)->x() - t->getVertex(0)->x(),
              t->getVertex(2)->y() - t->getVertex(0)->y(),
              t->getVertex(2)->z() - t->getVertex(0)->z());
  SVector3 c = crossprod(d1, d2);
  return dot(N, c);
}

static bool isMeshValid(GFace *gf)
{
  size_t invalid = 0;
  for(size_t i = 0; i < gf->triangles.size(); i++) {
    double v = TRIANGLE_VALIDITY(gf, gf->triangles[i]);
    if(v < 0) invalid++;
  }

  if(invalid == 0 || invalid == gf->triangles.size()) return true;

  return false;
}

void meshGFace::operator()(GFace *gf, bool print)
{
  gf->model()->setCurrentMeshEntity(gf);

  if(gf->meshAttributes.method == MESH_NONE) return;
  if(CTX::instance()->mesh.meshOnlyVisible && !gf->getVisibility()) return;
  if(CTX::instance()->mesh.meshOnlyEmpty && gf->getNumMeshElements()) return;

  // destroy the mesh if it exists
  deMeshGFace dem;
  dem(gf);

  if(MeshTransfiniteSurface(gf)) {
    if(CTX::instance()->mesh.hexDominant()) directions_storage(gf);
    return;
  }
  if(MeshExtrudedSurface(gf)) return;
  if(gf->getMeshMaster() != gf) {
    GFace *gff = dynamic_cast<GFace *>(gf->getMeshMaster());
    if(gff) {
      if(gff->meshStatistics.status != GFace::DONE) {
        gf->meshStatistics.status = GFace::PENDING;
        return;
      }
      Msg::Info("Meshing surface %d (%s) as a copy of surface %d", gf->tag(),
                gf->getTypeString().c_str(), gf->getMeshMaster()->tag());
      copyMesh(gff, gf);
      gf->meshStatistics.status = GFace::DONE;
      if(CTX::instance()->mesh.hexDominant()) directions_storage(gf);
      return;
    }
    else
      Msg::Warning("Unknown mesh master surface %d",
                   gf->getMeshMaster()->tag());
  }

  const char *algo = "Unknown";

  switch(gf->getMeshingAlgo()) {
  case ALGO_2D_MESHADAPT: algo = "MeshAdapt"; break;
  case ALGO_2D_AUTO:
    algo = (gf->geomType() == GEntity::Plane) ? "Delaunay" : "MeshAdapt";
    break;
  case ALGO_2D_INITIAL_ONLY: algo = "Initial Mesh Only"; break;
  case ALGO_2D_DELAUNAY: algo = "Delaunay"; break;
  case ALGO_2D_FRONTAL: algo = "Frontal-Delaunay"; break;
  case ALGO_2D_BAMG: algo = "Bamg"; break;
  case ALGO_2D_FRONTAL_QUAD: algo = "Frontal-Delaunay for Quads"; break;
  case ALGO_2D_PACK_PRLGRMS: algo = "Packing of Parallelograms"; break;
  case ALGO_2D_PACK_PRLGRMS_CSTR:
    algo = "Packing of Parallelograms Constrained";
    break;
  case ALGO_2D_FRONTAL_SCAFFOLD:
    algo = "Frontal-Delaunay on the triangulation";
    break;
  }

  if(print)
    Msg::Info("Meshing surface %d (%s, %s)", gf->tag(),
              gf->getTypeString().c_str(), algo);

  bool singularEdges = false;
  auto ite = gf->edges().begin();
  while(ite != gf->edges().end()) {
    if((*ite)->isSeam(gf)) singularEdges = true;
    ite++;
  }

  bool periodic = (gf->getNativeType() != GEntity::GmshModel) &&
                  (gf->periodic(0) || gf->periodic(1) || singularEdges);

  quadMeshRemoveHalfOfOneDMesh halfmesh(gf, periodic);

  // (the curve meshes are subdivided when their recovery fails, unless the
  // caller or the user said not to)
  const bool repair = repairSelfIntersecting1dMesh &&
                      CTX::instance()->mesh.repairSelfIntersecting1dMesh;

  // (failed: the surface is meshed again with MeshAdapt below, unless its 1D
  // mesh failed)
  bool failed = false, boundaryFailed = false;
  if(gf->getMeshingAlgo() == ALGO_2D_FRONTAL_SCAFFOLD) {
    // no parametrization: the triangulation of a discrete surface is the
    // geometry, and the initial mesh (DiscreteCADScaffold.cpp in the discrete
    // CAD modeler)
#if defined(HAVE_DISCRETECAD)
    if(gf->geomType() != GEntity::DiscreteSurface) {
      Msg::Error("Frontal-Delaunay on the triangulation only meshes discrete "
                 "surfaces, not surface %d",
                 gf->tag());
      gf->meshStatistics.status = GFace::FAILED;
    }
    else if(!meshGFaceScaffold(gf))
      gf->meshStatistics.status = GFace::FAILED;
    else {
      gf->meshStatistics.status = GFace::DONE;
      recombineSurfaceMesh(gf);
      if(CTX::instance()->mesh.recombineAll || gf->meshAttributes.recombine)
        smoothScaffoldQuads(gf, std::max(5, CTX::instance()->mesh.nbSmoothing));
      finishSurfaceMesh(gf);
    }
#else
    Msg::Error("Frontal-Delaunay on the triangulation requires the discrete "
               "CAD modeler (DISCRETECAD)");
    gf->meshStatistics.status = GFace::FAILED;
#endif
  }
  else if(periodic) {
    // the generators turn debug output on themselves, from
    // CTX::instance()->debugSurface
    if(!meshGeneratorPeriodic(gf, 0, repair, false, &boundaryFailed)) {
      // (an error only if MeshAdapt does not take over below; it does not
      // when the 1D mesh failed: it would mesh from the same one)
      if(boundaryFailed || !switchesToMeshAdapt(gf))
        Msg::Error("Impossible to mesh periodic surface %d", gf->tag());
      gf->meshStatistics.status = GFace::FAILED;
      failed = true;
    }
  }
  else {
    meshGenerator(gf, 0, repair,
                  (gf->getMeshingAlgo() == ALGO_2D_INITIAL_ONLY) ?
                    MeshExtent::InitialOnly :
                    MeshExtent::Full,
                  false, nullptr);
  }

  if(CTX::instance()->mesh.hexDominant()) directions_storage(gf);

  Msg::Debug("Type %d %d triangles generated, %d internal nodes",
             gf->geomType(), gf->triangles.size(), gf->mesh_vertices.size());

  std::size_t numSplit = 0;
  if(halfmesh.active()) {
    // quadrangles only: recombined and optimized at twice the size on the
    // half mesh, subdivided, optimized again
    halfmesh.recombine();
    finishPackQuads(gf);
    halfmesh.subdivide();
    finishPackQuads(gf, true);
    // the quadrangles still invalid, e.g. on a strip narrower than the sag of
    // its elements, are split into triangles
    const std::size_t nq = gf->quadrangles.size();
    quadsToTriangles(gf, 1.e-3);
    numSplit = nq - gf->quadrangles.size();
    if(numSplit) {
      computeElementShapes(gf, gf->meshStatistics.worst_element_shape,
                           gf->meshStatistics.average_element_shape,
                           gf->meshStatistics.best_element_shape,
                           gf->meshStatistics.nbTriangle,
                           gf->meshStatistics.nbGoodQuality);
    }
  }
  else {
    halfmesh.recombine();
    finishPackQuads(gf);
  }

  if(gf->getNumMeshElements() == 0 &&
     gf->meshStatistics.status == GFace::DONE) {
    Msg::Warning("Surface %d consists of no elements", gf->tag());
  }

  // test validity for non-Gmsh models (currently we cannot reliably evaluate
  // the normal on the boundary of surfaces with the Gmsh kernel)

  if(switchesToMeshAdapt(gf) && !boundaryFailed &&
     (failed || !isMeshValid(gf))) {
    Msg::Debug(
      "Delaunay-based mesher failed on surface %d -> moving to MeshAdapt",
      gf->tag());
    deMeshGFace killer;
    killer(gf);
    gf->setMeshingAlgo(1);
    (*this)(gf, print);
    gf->unsetMeshingAlgo();
  }
  else if(numSplit) {
    Msg::Warning("Surface %d: %lu invalid quadrangle%s split into triangles "
                 "(mesh size too large for the surface?)",
                 gf->tag(), numSplit, (numSplit > 1) ? "s" : "");
  }
}
