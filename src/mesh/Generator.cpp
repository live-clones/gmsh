// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <sstream>
#include <limits>
#include <stdlib.h>
#include <algorithm>
#include <cstdio>
#include <set>
#include <stack>
#include <stdexcept>

#include "GmshConfig.h"
#include "GmshMessage.h"
#include "MVertex.h"
#include "Numeric.h"
#include "Context.h"
#include "OS.h"
#include "GModel.h"
#include "MPoint.h"
#include "MLine.h"
#include "MTriangle.h"
#include "MQuadrangle.h"
#include "MTetrahedron.h"
#include "MHexahedron.h"
#include "MTHexahedron.h"
#include "MPrism.h"
#include "MPyramid.h"
#include "MTrihedron.h"
#include "meshGEdge.h"
#include "meshGFace.h"
#include "meshGFaceOptimize.h"
#include "meshGFaceBDS.h"
#include "meshGRegion.h"
#include "meshGRegionHxt.h"
#include "meshGRegionLocalMeshMod.h"
#include "meshRelocateVertex.h"
#include "meshRefine.h"
#include "meshTriangulation.h"
#include "BackgroundMesh.h"
#include "BoundaryLayers.h"
#include "ExtrudeParams.h"
#include "HighOrder.h"
#include "Field.h"
#include "Options.h"
#include "Generator.h"
#include "meshGFaceGuidingField.h"
#include "meshGFaceBipartiteLabelling.h"
#include "sizeField.h"
#include "meshCombine3D.h"
#include "meshTHex.h"
#include "meshQuantize2.h"
#include "meshUntangling.h"
#include "meshMesquite.h"
#include "meshDuplicateVertices.h"

#if defined(HAVE_DOMHEX)
#include "pointInsertionFlat.h"
#endif

#if defined(HAVE_OPTHOM)
#include "HighOrderMeshOptimizer.h"
#include "HighOrderMeshElasticAnalogy.h"
#include "HighOrderMeshFastCurving.h"
#endif

#if defined(HAVE_QUADMESHINGTOOLS)
#include "cppUtils.h"
#include "qmtMeshUtils.h"
#include "qmtCrossField.h"
#include "qmtSizeMap.h"
#include "qmtQuadCavityRemeshing.h"
#include "qmtMeshGeometryOptimization.h"
#include "arrayGeometry.h"
#endif

#if defined(HAVE_QUADMESHINGTOOLS)
#include "qoOptimizer.h"
#endif

class EmbeddedCompatibilityTest {
public:
  void operator()(GRegion *gr)
  {
    std::vector<GEdge *> const &e = gr->embeddedEdges();
    std::vector<GFace *> const &f = gr->embeddedFaces();
    if(e.empty() && f.empty()) return;
    std::map<MEdge, GEdge *, MEdgeLessThan> edges;
    std::map<MFace, GFace *, MFaceLessThan> faces;
    auto it = e.begin();
    auto itf = f.begin();
    for(; it != e.end(); ++it) {
      for(std::size_t i = 0; i < (*it)->lines.size(); ++i) {
        if(distance((*it)->lines[i]->getVertex(0),
                    (*it)->lines[i]->getVertex(1)) > 1.e-12)
          edges.insert(std::make_pair(
            MEdge((*it)->lines[i]->getVertex(0), (*it)->lines[i]->getVertex(1)),
            *it));
      }
    }
    for(; itf != f.end(); ++itf) {
      for(std::size_t i = 0; i < (*itf)->triangles.size(); ++i) {
        faces.insert(std::make_pair(MFace((*itf)->triangles[i]->getVertex(0),
                                          (*itf)->triangles[i]->getVertex(1),
                                          (*itf)->triangles[i]->getVertex(2)),
                                    *itf));
      }
    }
    Msg::Info("Searching for %d embedded mesh edges and %d embedded mesh faces "
              "in region %d",
              edges.size(), faces.size(), gr->tag());
    for(std::size_t k = 0; k < gr->getNumMeshElements(); k++) {
      for(int j = 0; j < gr->getMeshElement(k)->getNumEdges(); j++) {
        edges.erase(gr->getMeshElement(k)->getEdge(j));
      }
      for(int j = 0; j < gr->getMeshElement(k)->getNumFaces(); j++) {
        faces.erase(gr->getMeshElement(k)->getFace(j));
      }
    }
    if(edges.empty() && faces.empty()) {
      Msg::Info("All embedded edges and faces are present in the final mesh");
    }
    if(edges.size()) {
      char name[256];
      sprintf(name, "missingEdgesOnRegion%d.pos", gr->tag());
      Msg::Warning("Region %d : %d mesh edges that should be embedded are "
                   "missing in the final mesh",
                   gr->tag(), (int)edges.size());
      Msg::Info("Saving the missing edges in file %s", name);
      FILE *f = fopen(name, "w");
      fprintf(f, "View \" \" {\n");
      for(auto it = edges.begin(); it != edges.end(); ++it) {
        MVertex *v1 = it->first.getVertex(0);
        MVertex *v2 = it->first.getVertex(1);
        fprintf(f, "SL(%g,%g,%g,%g,%g,%g){%d,%d};\n", v1->x(), v1->y(), v1->z(),
                v2->x(), v2->y(), v2->z(), it->second->tag(),
                it->second->tag());
      }
      fprintf(f, "};\n");
      fclose(f);
    }
    if(faces.size()) {
      char name[256];
      sprintf(name, "missingFacesOnRegion%d.pos", gr->tag());
      Msg::Warning("Volume %d : %d mesh faces that should be embedded are "
                   "missing in the final mesh",
                   gr->tag(), (int)faces.size());
      Msg::Info("Saving the missing faces in file %s", name);
      FILE *f = fopen(name, "w");
      fprintf(f, "View \" \" {\n");
      for(auto it = faces.begin(); it != faces.end(); ++it) {
        MVertex *v1 = it->first.getVertex(0);
        MVertex *v2 = it->first.getVertex(1);
        MVertex *v3 = it->first.getVertex(2);
        fprintf(f, "ST(%g,%g,%g,%g,%g,%g,%g,%g,%g){%d,%d,%d};\n", v1->x(),
                v1->y(), v1->z(), v2->x(), v2->y(), v2->z(), v3->x(), v3->y(),
                v3->z(), it->second->tag(), it->second->tag(),
                it->second->tag());
      }
      fprintf(f, "};\n");
      fclose(f);
    }
  }
};

// The quality measures of some elements (gamma, SICN, SIGE): their sums and
// ranges, and their histograms (101 bins: ]j/101, (j+1)/101] for gamma,
// ](2j-101)/101, (2j-99)/101] for SICN and SIGE)
struct qualityStats {
  double gamma = 0., gammaMin = 1., gammaMax = 0.;
  double sicn = 0., sicnMin = 1., sicnMax = -1.;
  double sige = 0., sigeMin = 1., sigeMax = -1.;
  double histogram[3][101] = {};
  void add(const qualityStats &o)
  {
    gamma += o.gamma;
    gammaMin = std::min(gammaMin, o.gammaMin);
    gammaMax = std::max(gammaMax, o.gammaMax);
    sicn += o.sicn;
    sicnMin = std::min(sicnMin, o.sicnMin);
    sicnMax = std::max(sicnMax, o.sicnMax);
    sige += o.sige;
    sigeMin = std::min(sigeMin, o.sigeMin);
    sigeMax = std::max(sigeMax, o.sigeMax);
    for(int i = 0; i < 3; i++)
      for(int j = 0; j < 101; j++) histogram[i][j] += o.histogram[i][j];
  }
};

// the bin j such that lo(j) < v <= hi(j), if any: guessed, then checked with
// the bounds themselves
template <class L, class H>
static int histogramBin(double v, double guess, L lo, H hi)
{
  if(!(guess > -2. && guess < 103.)) return -1; // (NaN, or far outside)
  int j0 = (int)std::ceil(guess);
  for(int j = j0 - 1; j <= j0 + 1; j++)
    if(j >= 0 && j <= 100 && lo(j) < v && v <= hi(j)) return j;
  return -1;
}

static void addQualityMeasures(MElement *e, qualityStats &q)
{
  double g = e->gammaShapeMeasure();
  q.gamma += g;
  q.gammaMin = std::min(q.gammaMin, g);
  q.gammaMax = std::max(q.gammaMax, g);
  double s = e->minSICNShapeMeasure();
  q.sicn += s;
  q.sicnMin = std::min(q.sicnMin, s);
  q.sicnMax = std::max(q.sicnMax, s);
  double ge = e->minSIGEShapeMeasure();
  q.sige += ge;
  q.sigeMin = std::min(q.sigeMin, ge);
  q.sigeMax = std::max(q.sigeMax, ge);
  auto lo2 = [](int j) { return (2 * j - 101) / 101.; };
  auto hi2 = [](int j) { return (2 * j - 99) / 101.; };
  int j = histogramBin(s, (101. * s + 99.) / 2., lo2, hi2);
  if(j >= 0) q.histogram[0][j]++;
  j = histogramBin(
    g, 101. * g - 1., [](int j) { return j / 101.; },
    [](int j) { return (j + 1) / 101.; });
  if(j >= 0) q.histogram[1][j]++;
  j = histogramBin(ge, (101. * ge + 99.) / 2., lo2, hi2);
  if(j >= 0) q.histogram[2][j]++;
}

// the quality measures of the elements, computed by several threads (each on
// its share, added up in order)
static void getQualityMeasures(const std::vector<MElement *> &elements,
                               qualityStats &q)
{
  // (the bases the measures use are made by the first element of each type,
  // before the threads, which then only read them)
  std::set<int> types;
  std::vector<bool> first(elements.size(), false);
  for(std::size_t i = 0; i < elements.size(); i++)
    if(types.insert(elements[i]->getTypeForMSH()).second) {
      addQualityMeasures(elements[i], q);
      first[i] = true;
    }
  int nthreads = CTX::instance()->numThreadsFor(elements.size(), 1000);
  std::vector<qualityStats> parts(nthreads);
#pragma omp parallel for schedule(static, 1) num_threads(nthreads)
  for(int t = 0; t < nthreads; t++) {
    std::size_t beg = elements.size() * t / nthreads;
    std::size_t end = elements.size() * (t + 1) / nthreads;
    for(std::size_t i = beg; i < end; i++)
      if(!first[i]) addQualityMeasures(elements[i], parts[t]);
  }
  for(auto &p : parts) q.add(p);
}

void GetStatistics(double stat[50], double quality[3][101], bool visibleOnly)
{
  for(int i = 0; i < 50; i++) stat[i] = 0.;

  GModel *m = GModel::current();

  if(!m) return;

  stat[0] = m->getNumVertices();
  stat[1] = m->getNumEdges();
  stat[2] = m->getNumFaces();
  stat[3] = m->getNumRegions();

  std::map<int, std::vector<GEntity *>> physicals[4];
  m->getPhysicalGroups(physicals);
  stat[45] = physicals[0].size() + physicals[1].size() + physicals[2].size() +
             physicals[3].size();

  for(auto it = m->firstVertex(); it != m->lastVertex(); ++it) {
    if(visibleOnly && !(*it)->getVisibility()) continue;
    stat[4] += (*it)->mesh_vertices.size();
    stat[5] += (*it)->points.size();
  }

  for(auto it = m->firstEdge(); it != m->lastEdge(); ++it) {
    if(visibleOnly && !(*it)->getVisibility()) continue;
    stat[4] += (*it)->mesh_vertices.size();
    stat[6] += (*it)->lines.size();
  }

  for(auto it = m->firstFace(); it != m->lastFace(); ++it) {
    if(visibleOnly && !(*it)->getVisibility()) continue;
    stat[4] += (*it)->mesh_vertices.size();
    stat[7] += (*it)->triangles.size();
    stat[8] += (*it)->quadrangles.size();
    stat[46] += (*it)->polygons.size();
  }

  for(auto it = m->firstRegion(); it != m->lastRegion(); ++it) {
    if(visibleOnly && !(*it)->getVisibility()) continue;
    stat[4] += (*it)->mesh_vertices.size();
    stat[9] += (*it)->tetrahedra.size();
    // the THex with the hexahedra
    stat[10] += (*it)->hexahedra.size() +
                (*it)->getNumMeshElementsByType(TYPE_THEX);
    stat[11] += (*it)->prisms.size();
    stat[12] += (*it)->pyramids.size();
    stat[13] += (*it)->trihedra.size();
    stat[47] += (*it)->polyhedra.size();
  }

  stat[14] = CTX::instance()->mesh.timer[0];
  stat[15] = CTX::instance()->mesh.timer[1];
  stat[16] = CTX::instance()->mesh.timer[2];

  if(quality) {
    // the 3D elements if there are any, else the 2D ones
    std::vector<MElement *> elements;
    double N = stat[9] + stat[10] + stat[11] + stat[12] + stat[13];
    if(N) {
      for(auto it = m->firstRegion(); it != m->lastRegion(); ++it) {
        if(visibleOnly && !(*it)->getVisibility()) continue;
        GRegion *r = *it;
        elements.insert(elements.end(), r->tetrahedra.begin(),
                        r->tetrahedra.end());
        elements.insert(elements.end(), r->hexahedra.begin(),
                        r->hexahedra.end());
        for(auto &t : r->thexahedra)
          elements.insert(elements.end(), t.second.begin(), t.second.end());
        elements.insert(elements.end(), r->prisms.begin(), r->prisms.end());
        elements.insert(elements.end(), r->pyramids.begin(), r->pyramids.end());
      }
    }
    else {
      N = stat[7] + stat[8];
      for(auto it = m->firstFace(); it != m->lastFace(); ++it) {
        if(visibleOnly && !(*it)->getVisibility()) continue;
        GFace *f = *it;
        elements.insert(elements.end(), f->quadrangles.begin(),
                        f->quadrangles.end());
        elements.insert(elements.end(), f->triangles.begin(),
                        f->triangles.end());
      }
    }
    qualityStats q;
    getQualityMeasures(elements, q);
    for(int i = 0; i < 3; i++)
      for(int j = 0; j < 101; j++) quality[i][j] = q.histogram[i][j];
    if(N) {
      stat[18] = q.sicn / N;
      stat[19] = q.sicnMin;
      stat[20] = q.sicnMax;
      stat[21] = q.gamma / N;
      stat[22] = q.gammaMin;
      stat[23] = q.gammaMax;
      stat[24] = q.sige / N;
      stat[25] = q.sigeMin;
      stat[26] = q.sigeMax;
    }
  }

}

// Same quantity as MElement::minSICNShapeMeasure() (signedInvCondNumRange
// with no GEntity), specialized for a straight 3-node triangle: the Jacobian
// is constant, so the generic machinery (basis lookup, fullMatrix
// allocations, getNodesCoord, Eigen products) reduces to a handful of flops.
// The gradients in the ideal (equilateral) frame are d/dX = p1 - p0 and
// d/dY = (2 (p2 - p0) - (p1 - p0)) / sqrt(3) (see
// GradientBasis::calcMapFromIdealElement), and the formula below is
// calcInvCondNum2D (CondNumBasis.cpp) verbatim.
static double sicnStraightTriangle(const MElement *e)
{
  const MVertex *v0 = e->getVertex(0), *v1 = e->getVertex(1),
                *v2 = e->getVertex(2);
  static const double c1 = -1. / std::sqrt(3.), c2 = 2. / std::sqrt(3.);
  const double u1x = v1->x() - v0->x(), u1y = v1->y() - v0->y(),
               u1z = v1->z() - v0->z();
  const double u2x = v2->x() - v0->x(), u2y = v2->y() - v0->y(),
               u2z = v2->z() - v0->z();
  const double dxdX = u1x, dydX = u1y, dzdX = u1z;
  const double dxdY = c2 * u2x + c1 * u1x, dydY = c2 * u2y + c1 * u1y,
               dzdY = c2 * u2z + c1 * u1z;
  // face normal (as MFace::normal, up to positive normalization, which does
  // not affect the sign of the dot product below)
  const double nx = u1y * u2z - u1z * u2y, ny = u1z * u2x - u1x * u2z,
               nz = u1x * u2y - u1y * u2x;

  const double dxdXSq = dxdX * dxdX, dydXSq = dydX * dydX,
               dzdXSq = dzdX * dzdX;
  const double dxdYSq = dxdY * dxdY, dydYSq = dydY * dydY,
               dzdYSq = dzdY * dzdY;
  const double Dx = dxdXSq - dxdYSq, Dy = dydXSq - dydYSq;
  const double Cx = dxdX * dxdY, Cy = dydX * dydY;
  const double S1 = dzdYSq * dzdYSq;
  const double S2 = (dzdXSq - Dy - Dx) * dzdYSq;
  const double S3 = (Cy + Cx) * dzdX * dzdY;
  const double S4 = dzdXSq * dzdXSq;
  const double S5 = (Dy + Dx) * dzdXSq;
  const double S6 = Cx * Cy;
  const double S7 = dydXSq * dydXSq;
  const double S8 = Dy * dydXSq;
  const double S9 = dxdXSq * dxdXSq;
  const double S10 = Dx * dxdXSq;
  const double S11 = Dy * Dy;
  const double S12 = Dx * Dy;
  const double S13 = Dx * Dx;
  const double S = 2. * (S2 + S5 + S12) + 4. * (S7 - S8 + S9 - S10) +
                   8. * (S3 + S6) + S1 + S4 + S11 + S13;
  const double N = dxdXSq + dxdYSq + dydXSq + dydYSq + dzdXSq + dzdYSq;
  const double sqrtS = (S > 0.0) ? sqrt(S) : 0.0;
  const double sigma1Sq = 0.5 * (N + sqrtS), sigma2Sq = 0.5 * (N - sqrtS);
  const double iCN = 2. * sqrt(sigma1Sq * sigma2Sq) / (sigma1Sq + sigma2Sq);
  const double lnx = dydX * dzdY - dzdX * dydY,
               lny = dzdX * dxdY - dxdX * dzdY,
               lnz = dxdX * dydY - dydX * dxdY;
  const double dp = lnx * nx + lny * ny + lnz * nz;
  return (dp >= 0.) ? iCN : -iCN;
}

// the same for a straight tetrahedron: 3 det(J) / (|J| |adj(J)|), with J the
// (constant) jacobian with respect to the regular reference tetrahedron
static double sicnStraightTetrahedron(const MElement *e)
{
  const MVertex *v0 = e->getVertex(0);
  double u[3][3];
  for(int i = 0; i < 3; i++) {
    const MVertex *v = e->getVertex(i + 1);
    u[i][0] = v->x() - v0->x();
    u[i][1] = v->y() - v0->y();
    u[i][2] = v->z() - v0->z();
  }
  static const double c1 = 1. / std::sqrt(3.), c2 = 1. / std::sqrt(6.),
                      c3 = std::sqrt(1.5);
  double J[3][3]; // J[row][column]
  for(int k = 0; k < 3; k++) {
    J[k][0] = u[0][k];
    J[k][1] = -c1 * u[0][k] + 2. * c1 * u[1][k];
    J[k][2] = -c2 * (u[0][k] + u[1][k]) + c3 * u[2][k];
  }
  const double I[9] = {J[1][1] * J[2][2] - J[1][2] * J[2][1],
                       J[0][2] * J[2][1] - J[0][1] * J[2][2],
                       J[0][1] * J[1][2] - J[0][2] * J[1][1],
                       J[1][2] * J[2][0] - J[1][0] * J[2][2],
                       J[0][0] * J[2][2] - J[0][2] * J[2][0],
                       J[0][2] * J[1][0] - J[0][0] * J[1][2],
                       J[1][0] * J[2][1] - J[1][1] * J[2][0],
                       J[0][1] * J[2][0] - J[0][0] * J[2][1],
                       J[0][0] * J[1][1] - J[0][1] * J[1][0]};
  const double D = J[0][0] * I[0] + J[0][1] * I[3] + J[0][2] * I[6];
  if(D == 0.) return 0.;
  double nJ = 0., nI = 0.;
  for(int k = 0; k < 9; k++) {
    nJ += J[k / 3][k % 3] * J[k / 3][k % 3];
    nI += I[k] * I[k];
  }
  return 3. * D / std::sqrt(nJ * nI);
}

static void GetQualityFast(GModel *m, int dim, double &qmin, double &qavg)
{
  int nthreads = CTX::instance()->numThreads;
  if(!nthreads) nthreads = Msg::GetMaxThreads();

  std::size_t N = 0;
  std::vector<GEntity *> entities;
  m->getEntities(entities, dim);
  double qm = 1e200, qa = 0;
  for(auto ge : entities) {
    if(ge->dim() < 2) continue;
    std::size_t ne = ge->getNumMeshElements();
    N += ne;
#pragma omp parallel for num_threads(nthreads) reduction(min : qm)             \
  reduction(+ : qa)
    for(std::size_t i = 0; i < ne; i++) {
      MElement *e = ge->getMeshElement(i);
      const int type = e->getTypeForMSH();
      double q = (type == MSH_TRI_3) ? sicnStraightTriangle(e) :
                 (type == MSH_TET_4) ? sicnStraightTetrahedron(e) :
                                       e->minSICNShapeMeasure();
      qm = std::min(qm, q);
      qa += q;
    }
  }
  if(N) qa /= N;
  qmin = qm;
  qavg = qa;
}

static void CheckEmptyMesh(GModel *m, int dim)
{
  std::vector<int> tags;
  std::vector<GEntity *> entities;
  m->getEntities(entities, dim);
  for(auto ge : entities) {
    if(CTX::instance()->mesh.meshOnlyVisible && !ge->getVisibility()) {
      continue;
    }
    else if(ge->isFullyDiscrete()) {
      continue;
    }
    else if(dim == 1) {
      if(ge->geomType() == GEntity::BoundaryLayerCurve || ge->degenerate(0))
        continue;
      GEdge *ged = static_cast<GEdge *>(ge);
      if(ged->meshStatistics.status == GFace::DONE) continue;
    }
    else if(dim == 2) {
      if(ge->geomType() == GEntity::BoundaryLayerSurface) continue;
      GFace *gf = static_cast<GFace *>(ge);
      if(gf->meshStatistics.status == GFace::DONE) continue;
    }
    // mesh still pending, failed, ...
    if(ge->getNumMeshElements() == 0) tags.push_back(ge->tag());
  }
  if(!tags.empty()) {
    std::stringstream msg;
    for(auto t : tags) msg << " " << t;
    Msg::Warning("No elements in %s%s",
                 (dim == 3) ? "volume" :
                 (dim == 2) ? "surface" :
                              "curve",
                 msg.str().c_str());
  }
}

static void Mesh0D(GModel *m)
{
  m->getFields()->initialize();

  for(auto it = m->firstVertex(); it != m->lastVertex(); ++it) {
    GVertex *gv = *it;
    if(gv->mesh_vertices.empty())
      gv->mesh_vertices.push_back(new MVertex(gv->x(), gv->y(), gv->z(), gv));
    if(gv->points.empty())
      gv->points.push_back(new MPoint(gv->mesh_vertices.back()));
  }
  for(auto it = m->firstVertex(); it != m->lastVertex(); ++it) {
    GVertex *gv = *it;
    if(gv->getMeshMaster() != gv) {
      if(gv->correspondingVertices.empty()) {
        GVertex *master = dynamic_cast<GVertex *>(gv->getMeshMaster());
        if(master)
          gv->correspondingVertices[gv->mesh_vertices[0]] =
            master->mesh_vertices[0];
      }
    }
  }
}

// the stages of the current mesh generation and their wall and CPU times
static std::vector<std::pair<std::string, std::pair<double, double> > >
  meshStageTimes;
static int generateMeshDepth = 0;

void AddMeshStageTime(const std::string &stage, double wall, double cpu)
{
  for(auto &s : meshStageTimes) {
    if(s.first == stage) {
      s.second.first += wall;
      s.second.second += cpu;
      return;
    }
  }
  meshStageTimes.push_back(std::make_pair(stage, std::make_pair(wall, cpu)));
}

// the wall and CPU times since (wall, cpu) minus those of the stages added
// since the first ones, as a stage of its own
static void addRemainingStageTime(const std::string &stage, std::size_t first,
                                  double wall, double cpu)
{
  double w = TimeOfDay() - wall, c = Cpu() - cpu;
  for(std::size_t i = first; i < meshStageTimes.size(); i++) {
    w -= meshStageTimes[i].second.first;
    c -= meshStageTimes[i].second.second;
  }
  AddMeshStageTime(stage, std::max(w, 0.), std::max(c, 0.));
}

static std::size_t countTrihedra(GModel *m)
{
  std::size_t n = 0;
  for(auto it = m->firstRegion(); it != m->lastRegion(); ++it)
    n += (*it)->trihedra.size();
  return n;
}

// the minimum SICN of the volume elements of a hex-dominant mesh, by type,
// and the times of the stages of its generation
static void PrintHexDominantMeshQuality(GModel *m, double wall, double cpu)
{
  std::vector<MElement *> elements[4]; // hexahedra, prisms, pyramids, tets
  for(auto it = m->firstRegion(); it != m->lastRegion(); ++it) {
    GRegion *gr = *it;
    elements[0].insert(elements[0].end(), gr->hexahedra.begin(),
                       gr->hexahedra.end());
    for(auto &t : gr->thexahedra) // the THex with the hexahedra
      elements[0].insert(elements[0].end(), t.second.begin(), t.second.end());
    elements[1].insert(elements[1].end(), gr->prisms.begin(), gr->prisms.end());
    elements[2].insert(elements[2].end(), gr->pyramids.begin(),
                       gr->pyramids.end());
    elements[3].insert(elements[3].end(), gr->tetrahedra.begin(),
                       gr->tetrahedra.end());
  }
  if(elements[0].empty()) return;
  const char *names[4] = {"hexahedra", "prisms", "pyramids", "tetrahedra"};
  Msg::Info("Quality (minimum SICN):");
  for(int k = 0; k < 4; k++) {
    const std::vector<MElement *> &e = elements[k];
    if(e.empty()) continue;
    double qmin = 1., sum = 0.;
    long bad = 0;
#pragma omp parallel for reduction(min : qmin) reduction(+ : sum, bad)
    for(long i = 0; i < (long)e.size(); i++) {
      const double q = e[i]->minSICNShapeMeasure();
      qmin = std::min(qmin, q);
      sum += q;
      bad += q < 0.1;
    }
    Msg::Info("  %-10s %9zu   min %.3f   mean %.3f   %ld below 0.1", names[k],
              e.size(), qmin, sum / e.size(), bad);
  }
  const std::size_t nbTrihedra = countTrihedra(m);
  if(nbTrihedra) Msg::Info("  %-10s %9zu", "trihedra", nbTrihedra);
  std::size_t nbTHex = 0;
  for(MElement *e : elements[0]) nbTHex += e->getType() == TYPE_THEX;
  if(nbTHex) Msg::Info("  %-10s %9zu   (of the hexahedra)", "THex", nbTHex);
  Msg::Info("Timings:                    Wall (s)    CPU (s)");
  for(auto &s : meshStageTimes)
    Msg::Info("  %-24s %9.2f  %9.2f", s.first.c_str(), s.second.first,
              s.second.second);
  Msg::Info("  %-24s %9.2f  %9.2f", "total", TimeOfDay() - wall, Cpu() - cpu);
}

static void Mesh1D(GModel *m)
{
  if(CTX::instance()->abortOnError && Msg::GetErrorCount()) return;

  m->getFields()->initialize();
  std::size_t maxVertexBefore, maxElementBefore;
  m->getMaxMeshNumbersInUse(maxVertexBefore, maxElementBefore);

  Msg::StatusBar(true, "Meshing 1D...");
  double t1 = Cpu(), w1 = TimeOfDay();

  int nthreads = CTX::instance()->numThreads;
  if(CTX::instance()->mesh.maxNumThreads1D > 0)
    nthreads = CTX::instance()->mesh.maxNumThreads1D;
  if(!nthreads) nthreads = Msg::GetMaxThreads();

  // boundary layers are not yet thread-safe
  if(m->getFields()->getNumBoundaryLayerFields()) nthreads = 1;

  for(auto it = m->firstEdge(); it != m->lastEdge(); ++it) {
    // (extruded meshes are meshed in sequence: copies and lateral entities
    // read the meshes of their sources, which another thread can be making)
    if((*it)->meshAttributes.extrude &&
       (*it)->meshAttributes.extrude->mesh.ExtrudeMesh)
      nthreads = 1;
  }

  std::vector<GEdge *> temp;
  for(auto it = m->firstEdge(); it != m->lastEdge(); ++it) {
    (*it)->meshStatistics.status = GEdge::PENDING;
    temp.push_back(*it);
  }

  int nIter = 0, nTot = m->getNumEdges();
  Msg::StartProgressMeter(nTot);

  while(1) {
    if(CTX::instance()->abortOnError && Msg::GetErrorCount()) {
      Msg::Warning("Aborted 1D meshing");
      break;
    }

    int nPending = 0;
    bool exceptions = false;
#pragma omp parallel for schedule(dynamic) num_threads(nthreads)
    for(size_t K = 0; K < temp.size(); K++) {
      if(exceptions) continue;
      int localPending = 0;
      GEdge *ed = temp[K];
      if(ed->meshStatistics.status == GEdge::PENDING) {
        try { // OpenMP forbids leaving block via exception
          ed->mesh(true);
        } catch(...) {
          exceptions = true;
        }
#pragma omp atomic capture
        {
          ++nPending;
          localPending = nPending;
        }
      }
      if(!nIter) Msg::ProgressMeter(localPending, false, "Meshing 1D...");
    }
    if(exceptions) throw std::runtime_error(Msg::GetLastError());
    if(!nPending) break;
    if(nIter++ > CTX::instance()->mesh.maxRetries) break;
  }

  Msg::StopProgressMeter();

  // numbered as the threads created them: renumber canonically
  m->renumberMeshCanonically(maxVertexBefore, maxElementBefore, true);
  CheckEmptyMesh(m, 1);
  double t2 = Cpu(), w2 = TimeOfDay();
  CTX::instance()->mesh.timer[0] = w2 - w1;
  Msg::StatusBar(true, "Done meshing 1D (Wall %gs, CPU %gs)",
                 CTX::instance()->mesh.timer[0], t2 - t1);
}

static void PrintMesh2dStatistics(GModel *m)
{
  FILE *statreport = nullptr;
  if(CTX::instance()->createAppendMeshStatReport == 1)
    statreport = Fopen(CTX::instance()->meshStatReportFileName.c_str(), "w");
  else if(CTX::instance()->createAppendMeshStatReport == 2)
    statreport = Fopen(CTX::instance()->meshStatReportFileName.c_str(), "a");
  else
    return;

  if(!statreport) {
    Msg::Error("Could not open file '%s'",
               CTX::instance()->meshStatReportFileName.c_str());
    return;
  }

  double worst = 1, best = 0, avg = 0;
  double e_long = 0, e_short = 1.e22, e_avg = 0;
  int nTotT = 0, nTotE = 0, nTotGoodLength = 0, nTotGoodQuality = 0;
  int nUnmeshed = 0, numFaces = 0;

  if(CTX::instance()->createAppendMeshStatReport == 1) {
    fprintf(statreport, "2D stats\tname\t\t#faces\t\t#fail\t\t"
                        "#t\t\tQavg\t\tQbest\t\tQworst\t\t#Q>90\t\t#Q>90/#t\t"
                        "#e\t\ttau\t\t#Egood\t\t#Egood/#e\tCPU\n");
    if(m->empty()) {
      fclose(statreport);
      return;
    }
  }

  for(auto it = m->firstFace(); it != m->lastFace(); ++it) {
    if((*it)->geomType() != GEntity::DiscreteSurface) {
      worst = std::min((*it)->meshStatistics.worst_element_shape, worst);
      best = std::max((*it)->meshStatistics.best_element_shape, best);
      avg += (*it)->meshStatistics.average_element_shape *
             (*it)->meshStatistics.nbTriangle;
      e_avg += (*it)->meshStatistics.efficiency_index;
      e_long = std::max((*it)->meshStatistics.longest_edge_length, e_long);
      e_short = std::min((*it)->meshStatistics.smallest_edge_length, e_short);
      if((*it)->meshStatistics.status == GFace::FAILED ||
         (*it)->meshStatistics.status == GFace::PENDING)
        nUnmeshed++;
      nTotT += (*it)->meshStatistics.nbTriangle;
      nTotE += (*it)->meshStatistics.nbEdge;
      nTotGoodLength += (*it)->meshStatistics.nbGoodLength;
      nTotGoodQuality += (*it)->meshStatistics.nbGoodQuality;
      numFaces++;
    }
  }

  Msg::Info("Efficiency index for surface mesh tau=%g ",
            100 * exp(e_avg / (double)nTotE));

  fprintf(statreport, "\t%16s\t%d\t\t%d\t\t", m->getName().c_str(), numFaces,
          nUnmeshed);
  fprintf(statreport, "%d\t\t%8.7f\t%8.7f\t%8.7f\t%d\t\t%8.7f\t", nTotT,
          avg / (double)nTotT, best, worst, nTotGoodQuality,
          (double)nTotGoodQuality / nTotT);
  fprintf(statreport, "%d\t\t%8.7f\t%d\t\t%8.7f\t%8.1f\n", nTotE,
          exp(e_avg / (double)nTotE), nTotGoodLength,
          (double)nTotGoodLength / nTotE, CTX::instance()->mesh.timer[1]);
  fclose(statreport);
}

// The surfaces meshed by their own algorithm (transfinite or extruded) instead
// of as copies of their master have no periodic node correspondence: find it
// by matching the nodes through the periodic transformation
static void MatchPeriodicNodes(GModel *m)
{
  double tol = -1.;
  for(GFace *gf : m->getFaces()) {
    GEntity *master = gf->getMeshMaster();
    if(master == gf || gf->affineTransform.size() != 16 ||
       !gf->correspondingVertices.empty() || !gf->getNumMeshElements())
      continue;
    if(tol < 0)
      tol = CTX::instance()->geom.matchMeshTolerance * m->bounds().diag();
    if(!gf->updateCorrespondingVertices(tol))
      Msg::Warning("Mesh of surface %d does not match the mesh of its periodic "
                   "master surface %d: no periodic node correspondence",
                   gf->tag(), master->tag());
  }
}

// Is the surface recombined into quadrangles only (Mesh.RecombinationAlgorithm
// 2 or 3)? It is then meshed on one node out of two of its curves, recombined
// and subdivided (quadMeshRemoveHalfOfOneDMesh).
static bool fullQuadRecombination(GFace *gf)
{
  return (CTX::instance()->mesh.recombineAll || gf->meshAttributes.recombine) &&
         (CTX::instance()->mesh.algoRecombine == 2 ||
          CTX::instance()->mesh.algoRecombine == 3) &&
         gf->meshAttributes.method == MESH_UNSTRUCTURED &&
         !(gf->meshAttributes.extrude &&
           gf->meshAttributes.extrude->mesh.ExtrudeMesh);
}

// Is a surface going to be meshed with the packing of parallelograms? The
// algorithm can be selected for the whole model or surface by surface.
static bool packingOfParallelogramsIsUsed(GModel *m)
{
  for(GFace *gf : m->getFaces()) {
    if(gf->getMeshingAlgo() != ALGO_2D_PACK_PRLGRMS ||
       gf->meshAttributes.method != MESH_UNSTRUCTURED)
      continue;
    if(gf->meshAttributes.extrude && gf->meshAttributes.extrude->mesh.ExtrudeMesh)
      continue;
    if(CTX::instance()->mesh.meshOnlyVisible && !gf->getVisibility()) continue;
    return true;
  }
  return false;
}

static void Mesh2D(GModel *m)
{
  if(CTX::instance()->abortOnError && Msg::GetErrorCount()) return;

  m->getFields()->initialize();
  std::size_t maxVertexBefore, maxElementBefore;
  m->getMaxMeshNumbersInUse(maxVertexBefore, maxElementBefore);

  Msg::StatusBar(true, "Meshing 2D...");
  double t1 = Cpu(), w1 = TimeOfDay();

  int nthreads = CTX::instance()->numThreads;
  if(CTX::instance()->mesh.maxNumThreads2D > 0)
    nthreads = CTX::instance()->mesh.maxNumThreads2D;
  if(!nthreads) nthreads = Msg::GetMaxThreads();

  // boundary layers are not yet thread-safe
  if(m->getFields()->getNumBoundaryLayerFields()) nthreads = 1;

  for(auto it = m->firstFace(); it != m->lastFace(); ++it) {
    // Frontal-Delaunay for quads and co are not yet thread-safe; PACK is
    // on CAD surfaces (the packing only reads the guiding field), not yet on
    // discrete ones
    if((*it)->getMeshingAlgo() == ALGO_2D_FRONTAL_QUAD ||
       ((*it)->getMeshingAlgo() == ALGO_2D_PACK_PRLGRMS &&
        (*it)->geomType() == GEntity::DiscreteSurface) ||
       (*it)->getMeshingAlgo() == ALGO_2D_PACK_PRLGRMS_CSTR)
      nthreads = 1;

#if defined(HAVE_QUADMESHINGTOOLS)
    // Compound surfaces can compute a fresh cross field inside GFace::mesh.
    // PETSc/MUMPS must run on the host thread that initialized MPI.
    if(crossFieldHeatSolverUsesMumps() && !(*it)->compound.empty() &&
       (*it)->getMeshingAlgo() == ALGO_2D_PACK_PRLGRMS)
      nthreads = 1;
#endif

    // Periodic meshing is not yet thread-safe
    if((*it)->getMeshMaster() != *it) nthreads = 1;

    // a surface recombined into quadrangles only is meshed on one node out
    // of two of its curves, which it changes while it is meshed
    if(fullQuadRecombination(*it)) nthreads = 1;

    // the quad patterns are loaded and applied serially
    if((*it)->getMeshingAlgo() == ALGO_2D_PACK_PRLGRMS &&
       CTX::instance()->mesh.packPatterns)
      nthreads = 1;

    // (extruded meshes are not thread-safe: see Mesh1D)
    if((*it)->meshAttributes.extrude &&
       (*it)->meshAttributes.extrude->mesh.ExtrudeMesh)
      nthreads = 1;
  }

  for(auto it = m->firstFace(); it != m->lastFace(); ++it) {
    (*it)->meshStatistics.status = GFace::PENDING;
    (*it)->meshStatistics.nbRefineAllEdges = 0;
  }

  // boundary layers are special: their generation (including vertices and curve
  // meshes) is global as it depends on a smooth normal field generated from the
  // surface mesh of the source surfaces
  if(!Mesh2DWithBoundaryLayers(m)) {
    // (not the discrete surfaces made for the compounds in a previous pass:
    // they are meshed by the compounds)
    std::set<GFace *> compounds;
    for(auto it = m->firstFace(); it != m->lastFace(); ++it)
      if((*it)->compoundSurface) compounds.insert((*it)->compoundSurface);
    std::set<GFace *, GEntityPtrLessThan> f;
    for(auto it = m->firstFace(); it != m->lastFace(); ++it)
      if(!compounds.count(*it)) f.insert(*it);

    int nIter = 0, nTot = m->getNumFaces();

    Msg::StartProgressMeter(nTot);

    while(1) {
      if(CTX::instance()->abortOnError && Msg::GetErrorCount()) {
        Msg::Warning("Aborted 2D meshing");
        break;
      }

      int nPending = 0;
      bool exceptions = false;
      // the members of a compound are meshed serially: the one that does the
      // compound job reads and replaces the meshes of the others
      std::vector<GFace *> temp, members;
      for(GFace *gf : f) (gf->compound.empty() ? temp : members).push_back(gf);
      if(nthreads > 1) {
        // start with the most expensive surfaces, so that a large one does not
        // end up alone on one thread at the end; the cost grows as the square
        // of the number of boundary elements
        std::vector<std::pair<std::size_t, GFace *>> cost;
        for(GFace *gf : temp) {
          std::size_t n = 0;
          for(GEdge *ge : gf->edges()) n += ge->lines.size();
          for(GEdge *ge : gf->embeddedEdges()) n += ge->lines.size();
          cost.push_back({n, gf});
        }
        std::stable_sort(cost.begin(), cost.end(),
                         [](const std::pair<std::size_t, GFace *> &a,
                            const std::pair<std::size_t, GFace *> &b) {
                           return a.first > b.first;
                         });
        for(std::size_t i = 0; i < cost.size(); i++) temp[i] = cost[i].second;
      }
      auto meshOne = [&](GFace *gf) {
        if(exceptions) return;
        int localPending = 0;
        if(gf->meshStatistics.status == GFace::PENDING) {
          backgroundMesh::current()->unset();
          try { // OpenMP forbids leaving block via exception
            gf->mesh(true);
          } catch(...) {
            exceptions = true;
          }
#pragma omp atomic capture
          {
            ++nPending;
            localPending = nPending;
          }
        }
        if(!nIter) Msg::ProgressMeter(localPending, false, "Meshing 2D...");
      };
#pragma omp parallel for schedule(dynamic) num_threads(nthreads)
      for(size_t K = 0; K < temp.size(); K++) meshOne(temp[K]);
      for(GFace *gf : members) meshOne(gf);
      if(exceptions) throw std::runtime_error(Msg::GetLastError());
      if(!nPending) break;
      // iter == 2 is for meshing re-parametrized surfaces; after that, we
      // serialize (self-intersections of 1D meshes are not thread safe)! The
      // surfaces left for the serial passes get one at least, whatever the
      // number of retries
      const bool last = (nIter > CTX::instance()->mesh.maxRetries);
      if(last && nthreads == 1) break;
      if(last || nIter > 2) nthreads = 1;
      nIter++;
    }

    Msg::StopProgressMeter();
  }
  MatchPeriodicNodes(m);
  m->renumberMeshCanonically(maxVertexBefore, maxElementBefore, true);

  CheckEmptyMesh(m, 2);

  double t2 = Cpu(), w2 = TimeOfDay();
  CTX::instance()->mesh.timer[1] = w2 - w1;
  Msg::StatusBar(true, "Done meshing 2D (Wall %gs, CPU %gs)",
                 CTX::instance()->mesh.timer[1], t2 - t1);
  PrintMesh2dStatistics(m);
}

static void FindConnectedRegions(const std::vector<GRegion *> &del,
                                 std::vector<std::vector<GRegion *>> &connected)
{
  std::vector<GRegion *> delaunay = del;

  const std::size_t nbVolumes = delaunay.size();
  if(!nbVolumes) return;
  while(delaunay.size()) {
    std::set<GRegion *> oneDomain;
    std::stack<GRegion *> _stack;
    GRegion *r = delaunay[0];
    _stack.push(r);
    while(!_stack.empty()) {
      r = _stack.top();
      _stack.pop();
      oneDomain.insert(r);
      std::vector<GFace *> faces = r->faces();
      for(auto it = faces.begin(); it != faces.end(); ++it) {
        GFace *gf = *it;
        GRegion *other =
          (gf->getRegion(0) == r) ? gf->getRegion(1) : gf->getRegion(0);
        if(other != nullptr && oneDomain.find(other) == oneDomain.end())
          _stack.push(other);
      }
    }
    std::vector<GRegion *> temp1, temp2;
    for(std::size_t i = 0; i < delaunay.size(); i++) {
      r = delaunay[i];
      if(oneDomain.find(r) == oneDomain.end())
        temp1.push_back(r);
      else
        temp2.push_back(r);
    }
    connected.push_back(temp2);
    delaunay = temp1;
  }
  Msg::Info("3D Meshing %d volume%s with %d connected component%s", nbVolumes,
            nbVolumes > 1 ? "s" : "", connected.size(),
            connected.size() > 1 ? "s" : "");
}

static void Mesh3D(GModel *m)
{
  if(CTX::instance()->abortOnError && Msg::GetErrorCount()) return;

  m->getFields()->initialize();

  Msg::StatusBar(true, "Meshing 3D...");
  double t1 = Cpu(), w1 = TimeOfDay();

  if(m->getNumRegions()) {
    Msg::StartProgressMeter(1);
    Msg::ProgressMeter(0, false, "Meshing 3D...");
  }

  // mesh the extruded volumes first
  std::for_each(m->firstRegion(), m->lastRegion(), meshGRegionExtruded());

  // then subdivide if necessary (unfortunately the subdivision is a
  // global operation, which can require changing the surface mesh!)
  SubdivideExtrudedMesh(m);

  // then mesh all the non-delaunay regions (front3D with netgen)
  std::vector<GRegion *> delaunay;
  std::for_each(m->firstRegion(), m->lastRegion(), meshGRegion(delaunay));

  // and finally mesh the delaunay regions (again, this is global; but
  // we mesh each connected part separately for performance and mesh
  // quality reasons)
  std::vector<std::vector<GRegion *>> connected;
  FindConnectedRegions(delaunay, connected);

  // remove quads elements for volumes that are recombined, except on the
  // surfaces shared with a volume already meshed (e.g. extruded with hexahedra
  // or prisms), which the tetrahedra must then join with pyramids
  for(std::size_t i = 0; i < connected.size(); i++) {
    for(std::size_t j = 0; j < connected[i].size(); j++) {
      GRegion *gr = connected[i][j];
      if(CTX::instance()->mesh.recombine3DAll ||
         gr->meshAttributes.recombine3D) {
        std::vector<GFace *> f = gr->faces();
        for(auto it = f.begin(); it != f.end(); ++it) {
          GRegion *other =
            ((*it)->getRegion(0) == gr) ? (*it)->getRegion(1) :
                                          (*it)->getRegion(0);
          if(other && other != gr && other->getNumMeshElements()) continue;
          quadsToTriangles(*it, 1000000);
        }
      }
    }
  }

  bool hexDominant = false;

  for(std::size_t i = 0; i < connected.size(); i++) {
    if(CTX::instance()->abortOnError && Msg::GetErrorCount()) {
      Msg::Warning("Aborted 3D meshing");
      break;
    }

#if defined(HAVE_DOMHEX) && defined(HAVE_HXT)
    // the flat filler tetrahedralizes its regions itself
    const bool fillerAlone = CTX::instance()->mesh.hexDominant();
#else
    const bool fillerAlone = false;
#endif
    if(!fillerAlone) MeshDelaunayVolume(connected[i]);

#if defined(HAVE_DOMHEX) && defined(HAVE_HXT)
    // additional code for experimental hex mesh - will eventually be replaced
    // by new HXT-based code
    for(std::size_t j = 0; j < connected[i].size(); j++) {
      GRegion *gr = connected[i][j];
      if(!CTX::instance()->mesh.hexDominant()) continue;
      CombineFrames frames;
      fillRegionFlat(gr, &frames);
      if(CTX::instance()->mesh.recombine3DAll ||
         gr->meshAttributes.recombine3D) {
        hexDominant = true;
        meshCombine3D(gr, &frames);
        const double tSmoothing = TimeOfDay(), cSmoothing = Cpu();
        RelocateVertices(gr, CTX::instance()->mesh.recombine3DSmoothing, 1.e-2,
                         0, true);
        AddMeshStageTime("smoothing", TimeOfDay() - tSmoothing,
                         Cpu() - cSmoothing);
        if(CTX::instance()->mesh.recombine3DSmoothing > 0)
          Msg::Info("Region %d: vertices relocated (%d passes, Wall %gs)",
                    gr->tag(), CTX::instance()->mesh.recombine3DSmoothing + 2,
                    TimeOfDay() - tSmoothing);
      }
    }
#endif
  }

  if(hexDominant) {
    const double tTrihedra = TimeOfDay(), cTrihedra = Cpu();
    MakeHybridHexTetMeshConformalThroughTriHedron(m);
    AddMeshStageTime("trihedra", TimeOfDay() - tTrihedra, Cpu() - cTrihedra);
    Msg::Info("%zu trihedra on the unmatched quadrangular faces (Wall %gs)",
              countTrihedra(m), TimeOfDay() - tTrihedra);
  }

  // ensure that all volume Jacobians are positive
  m->setAllVolumesPositive();

  // the hexahedra behind the trihedra become THex (keeping their orientation)
  if(CTX::instance()->mesh.recombine3DTHex && countTrihedra(m)) {
    const double tTHex = TimeOfDay(), cTHex = Cpu();
    CreateTHex(m);
    AddMeshStageTime("THex", TimeOfDay() - tTHex, Cpu() - cTHex);
  }

  if(Msg::GetVerbosity() > 98)
    std::for_each(m->firstRegion(), m->lastRegion(),
                  EmbeddedCompatibilityTest());

  if(m->getNumRegions()) {
    Msg::ProgressMeter(1, false, "Meshing 3D...");
    Msg::StopProgressMeter();
  }

  CheckEmptyMesh(m, 3);
  double t2 = Cpu(), w2 = TimeOfDay();
  CTX::instance()->mesh.timer[2] = w2 - w1;
  Msg::StatusBar(true, "Done meshing 3D (Wall %gs, CPU %gs)",
                 CTX::instance()->mesh.timer[2], t2 - t1);
}

// A 3D mesh would keep nodes that a change of the 2D mesh deletes (a
// recombination, a quad topology optimization), and would not match the new 2D
// mesh: it is deleted, as when meshing in 2D again
static void deleteVolumeMeshBefore(GModel *m, const char *what)
{
  for(auto it = m->firstRegion(); it != m->lastRegion(); ++it) {
    if((*it)->getNumMeshElements()) {
      Msg::Warning("Deleting the 3D mesh, which %s would invalidate", what);
      std::for_each(m->firstRegion(), m->lastRegion(), deMeshGRegion());
      return;
    }
  }
}

void MeshHighOrder(GModel *m, int order, bool linear, bool incomplete,
                   bool onlyVisible)
{
  SetOrderN(m, order, linear, incomplete, onlyVisible);

  if(CTX::instance()->mesh.hoOptimize == 2 ||
     CTX::instance()->mesh.hoOptimize == 3)
    OptimizeMesh(m, "HighOrderElastic");

  if(CTX::instance()->mesh.hoOptimize == 1 ||
     CTX::instance()->mesh.hoOptimize == 2)
    OptimizeMesh(m, "HighOrder");

  if(CTX::instance()->mesh.hoOptimize == 4)
    OptimizeMesh(m, "HighOrderFastCurving");
}

void OptimizeMesh(GModel *m, const std::string &how, bool force, int niter,
                  double quality)
{
  if(CTX::instance()->abortOnError && Msg::GetErrorCount()) return;

  // the methods of the former quasi-structured quad mesher
  if(how == "QuadQuasiStructured" || how == "QuadCavityRemeshing") {
    Msg::Error("Mesh optimization method '%s' is not available anymore",
               how.c_str());
    return;
  }

  if(how != "" && how != "Gmsh" && how != "Optimize" && how != "Optimize2D" &&
     how != "MesquiteImprove3D" && how != "MesquiteImprove2D" &&
     how != "UntangleTris" && how != "UntangleTets" && how != "Netgen" &&
     how != "HighOrder" && how != "HighOrderElastic" &&
     how != "HighOrderFastCurving" && how != "Laplace2D" &&
     how != "Relocate2D" && how != "Relocate3D" &&
     how != "OptimizeQuads" &&
     how != "UntangleMeshGeometry" && how != "HXT" && how != "HXT_FlipOnly") {
    Msg::Error("Unknown mesh optimization method '%s'", how.c_str());
    return;
  }

  if(how == "" || how == "Gmsh" || how == "Optimize")
    Msg::StatusBar(true, "Optimizing mesh...");
  else
    Msg::StatusBar(true, "Optimizing mesh (%s)...", how.c_str());
  double t1 = Cpu(), w1 = TimeOfDay();

  // the methods other than the high-order ones handle first order elements
  // (some silently made the mesh linear or tangled it): optimize the first
  // order mesh, then recreate the high-order elements
  int order = 1;
  if(how.compare(0, 9, "HighOrder")) {
    std::vector<GEntity *> entities;
    m->getEntities(entities);
    for(auto ge : entities) {
      if(!force && ge->isFullyDiscrete()) continue;
      for(std::size_t i = 0; i < ge->getNumMeshElements(); i++)
        order = std::max(order, ge->getMeshElement(i)->getPolynomialOrder());
    }
    if(order > 1) {
      Msg::Info("Optimizing the first order mesh, then recreating the order "
                "%d elements",
                order);
      SetOrder1(m, false, !force);
    }
  }

  if(how == "" || how == "Gmsh" || how == "Optimize") {
    for(auto it = m->firstRegion(); it != m->lastRegion(); it++) {
      optimizeMeshGRegion opt;
      opt(*it, force);
    }
    m->setAllVolumesPositive();
  }
  else if(how == "Optimize2D") {
    for(GFace *gf : m->getFaces()) {
      if(gf->geomType() == GFace::Plane) { PolyMeshDelaunayize(gf->tag()); }
      else {
        Msg::Debug("- Surface %i: not planar, do not apply Edge Swaps",
                   gf->tag());
      }
    }
  }
  else if(how == "UntangleTets") {
    double timeMax = 100.;
    int nIterWinslow = 10;
    for(GRegion *gr : m->getRegions()) {
      untangleGRegionMeshConstrained(gr, nIterWinslow, timeMax);
    }
    m->setAllVolumesPositive();
  }
  else if(how == "UntangleTris") {
    for(GFace *gf : m->getFaces()) untangleGFaceMeshConstrained(gf);
  }
  else if(how == "OptimizeQuads") {
#if defined(HAVE_QUADMESHINGTOOLS)
    deleteVolumeMeshBefore(m, "optimizing the quadrangles");
    QuadOpt::optimizeQuads(
      m, std::vector<GFace *>(m->firstFace(), m->lastFace()));
#else
    Msg::Error("%s requires QUADMESHINGTOOLS", how.c_str());
#endif
  }
  else if(how == "MesquiteImprove2D") {
    for(auto it = m->firstFace(); it != m->lastFace(); it++) {
      mesquiteImprove(*it);
    }
  }
  else if(how == "MesquiteImprove3D") {
    for(auto it = m->firstRegion(); it != m->lastRegion(); it++) {
      mesquiteImprove(*it);
    }
    m->setAllVolumesPositive();
  }
  else if(how == "Netgen") {
    for(auto it = m->firstRegion(); it != m->lastRegion(); it++) {
      optimizeMeshGRegionNetgen opt;
      opt(*it, force);
    }
    m->setAllVolumesPositive();
  }
  else if(how == "HighOrder") {
#if defined(HAVE_OPTHOM)
    OptHomParameters p;
    p.nbLayers = CTX::instance()->mesh.hoNLayers;
    p.BARRIER_MIN = CTX::instance()->mesh.hoThresholdMin;
    p.BARRIER_MAX = CTX::instance()->mesh.hoThresholdMax;
    p.itMax = CTX::instance()->mesh.hoIterMax;
    p.optPassMax = CTX::instance()->mesh.hoPassMax;
    p.fixBndNodes = CTX::instance()->mesh.hoFixBndNodes;
    p.dim = m->getDim();
    p.optPrimSurfMesh = CTX::instance()->mesh.hoPrimSurfMesh;
    p.optCAD = CTX::instance()->mesh.hoDistCAD;
    HighOrderMeshOptimizer(m, p);
#else
    Msg::Error("High-order mesh optimization requires the OPTHOM module");
#endif
  }
  else if(how == "HighOrderElastic") {
#if defined(HAVE_OPTHOM)
    HighOrderMeshElasticAnalogy(m, false);
#else
    Msg::Error("High-order mesh optimization requires the OPTHOM module");
#endif
  }
  else if(how == "HighOrderFastCurving") {
#if defined(HAVE_OPTHOM)
    FastCurvingParameters p;
    p.dim = m->getMeshDim();
    p.thickness = false;
    p.curveOuterBL =
      (FastCurvingParameters::OUTERBLCURVE)CTX::instance()->mesh.hoCurveOuterBL;
    p.maxNumLayers = CTX::instance()->mesh.hoNLayers;
    p.maxRho = CTX::instance()->mesh.hoMaxRho;
    p.maxAngle = CTX::instance()->mesh.hoMaxAngle;
    p.maxAngleInner = CTX::instance()->mesh.hoMaxInnerAngle;
    HighOrderMeshFastCurving(m, p, false);
#else
    Msg::Error("High-order mesh optimization requires the OPTHOM module");
#endif
  }
  else if(how == "Laplace2D" || how == "Relocate2D") {
    // both move the nodes in the parametric plane of the surfaces
    std::vector<int> skipped;
    for(auto it = m->firstFace(); it != m->lastFace(); ++it) {
      GFace *gf = *it;
      if(!gf->haveParametrization()) {
        if(gf->getNumMeshElements()) skipped.push_back(gf->tag());
        continue;
      }
      if(how == "Laplace2D")
        laplaceSmoothing(gf, niter);
      else
        RelocateVertices(gf, niter);
    }
    if(skipped.size())
      Msg::Warning("%s skipped %zu surface(s) without parametrization (e.g. "
                   "surface %d): create one with createGeometry() first",
                   how.c_str(), skipped.size(), skipped[0]);
  }
  else if(how == "Relocate3D") {
    for(auto it = m->firstRegion(); it != m->lastRegion(); ++it) {
      GRegion *gr = *it;
      RelocateVertices(gr, niter);
    }
  }
  else if(how == "UntangleMeshGeometry") {
    int nIterWinslow = 10;
    for(GFace *gf : m->getFaces()) {
      if(CTX::instance()->mesh.meshOnlyVisible && !gf->getVisibility())
        continue;
      if(gf->geomType() == GFace::Plane) { untangleGFaceMeshConstrained(gf); }
      else {
        Msg::Debug("- Surface %i: not planar, do not apply Winslow untangling",
                   gf->tag());
      }
    }
    for(GRegion *gr : m->getRegions()) {
      if(CTX::instance()->mesh.meshOnlyVisible && !gr->getVisibility())
        continue;
      double timeMax = 100.;
      untangleGRegionMeshConstrained(gr, nIterWinslow, timeMax);
    }
  }
  else if(how == "HXT" || how =="HXT_FlipOnly") {
#ifndef HAVE_HXT
    Msg::Error("Optimizing using HXT requires the HXT module");
#else
    if(how == "HXT_FlipOnly")
      optimizeMeshHXT(m, quality, true);
    else
      optimizeMeshHXT(m, quality, false);
#endif
  }


  if(Msg::GetVerbosity() > 98)
    std::for_each(m->firstRegion(), m->lastRegion(),
                  EmbeddedCompatibilityTest());

  // elements were deleted or replaced
  m->destroyMeshCaches();

  if(order > 1)
    MeshHighOrder(m, order, CTX::instance()->mesh.secondOrderLinear,
                  CTX::instance()->mesh.secondOrderIncomplete,
                  CTX::instance()->mesh.meshOnlyVisible);

  double t2 = Cpu(), w2 = TimeOfDay();
  Msg::StatusBar(true, "Done optimizing mesh (Wall %gs, CPU %gs)", w2 - w1,
                 t2 - t1);
}

void AdaptMesh(GModel *m)
{
  if(CTX::instance()->abortOnError && Msg::GetErrorCount()) return;

  Msg::StatusBar(true, "Adapting 3D mesh...");
  double t1 = Cpu(), w1 = TimeOfDay();

  for(int i = 0; i < 10; i++)
    std::for_each(m->firstRegion(), m->lastRegion(), adaptMeshGRegion());

  // elements were deleted or replaced
  m->destroyMeshCaches();

  double t2 = Cpu(), w2 = TimeOfDay();
  Msg::StatusBar(true, "Done adaptating 3D mesh (Wall %gs, CPU %gs)", w2 - w1,
                 t2 - t1);
}

void RecombineMesh(GModel *m)
{
  if(CTX::instance()->abortOnError && Msg::GetErrorCount()) return;

  Msg::StatusBar(true, "Recombining 2D mesh...");
  double t1 = Cpu(), w1 = TimeOfDay();

  deleteVolumeMeshBefore(m, "recombining the 2D mesh");

  for(auto it = m->firstFace(); it != m->lastFace(); ++it) {
    GFace *gf = *it;
    if(CTX::instance()->mesh.algoRecombine == 4) {
      meshGFaceQuadrangulateBipartiteLabelling(gf->tag());
    }
    else {
      bool blossom = (CTX::instance()->mesh.algoRecombine == 1 ||
                      CTX::instance()->mesh.algoRecombine == 3);
      int topo = CTX::instance()->mesh.recombineOptimizeTopology;
      int repos = CTX::instance()->mesh.recombineNodeRepositioning;
      double minqual = CTX::instance()->mesh.recombineMinimumQuality;
      recombineIntoQuads(gf, blossom, topo, repos, minqual);
    }
  }

  // elements were deleted or replaced
  m->destroyMeshCaches();

  double t2 = Cpu(), w2 = TimeOfDay();
  Msg::StatusBar(true, "Done recombining 2D mesh (Wall %gs, CPU %gs)", w2 - w1,
                 t2 - t1);
}

static SPoint3 transform(MVertex *vsource, const std::vector<double> &tfo)
{
  double ps[4] = {vsource->x(), vsource->y(), vsource->z(), 1.};
  double res[4] = {0., 0., 0., 0.};
  int idx = 0;
  for(int i = 0; i < 4; i++)
    for(int j = 0; j < 4; j++) res[i] += tfo[idx++] * ps[j];

  return SPoint3(res[0], res[1], res[2]);
}

static void relocateSlaveVertices(GFace *slave,
                                  std::map<MVertex *, MVertex *> &vertS2M,
                                  bool useClosestPoint)
{
  for(auto vit = vertS2M.begin(); vit != vertS2M.end(); ++vit) {
    MFaceVertex *v = dynamic_cast<MFaceVertex *>(vit->first);
    if(v && v->onWhat() == slave) {
      SPoint3 p = transform(vit->second, slave->affineTransform);
      SPoint2 p2;
      if(useClosestPoint) {
        double guess[2];
        v->getParameter(0, guess[0]);
        v->getParameter(1, guess[1]);
        GPoint pp = slave->closestPoint(p, guess);
        p2.setPosition(pp.u(), pp.v());
      }
      else {
        p2 = slave->parFromPoint(p);
      }
      GPoint gp = slave->point(p2);
      v->setXYZ(gp.x(), gp.y(), gp.z());
      v->setParameter(0, gp.u());
      v->setParameter(1, gp.v());
    }
  }
}

static void relocateSlaveVertices(GEdge *slave,
                                  std::map<MVertex *, MVertex *> &vertS2M,
                                  bool useClosestPoint)
{
  for(auto vit = vertS2M.begin(); vit != vertS2M.end(); ++vit) {
    MEdgeVertex *v = dynamic_cast<MEdgeVertex *>(vit->first);
    if(v && v->onWhat() == slave) {
      SPoint3 p = transform(vit->second, slave->affineTransform);
      double u;
      if(useClosestPoint) {
        v->getParameter(0, u);
        GPoint pp = slave->closestPoint(p, u);
        u = pp.u();
      }
      else {
        u = slave->parFromPoint(p);
      }
      GPoint gp = slave->point(u);
      v->setXYZ(gp.x(), gp.y(), gp.z());
      v->setParameter(0, u);
    }
  }
}

static void relocateSlaveVertices(std::vector<GEntity *> &entities,
                                  bool useClosestPoint)
{
  // a master can be the slave of another entity (e.g. a corner curve of a
  // domain periodic in two directions): relocate the slaves in the order of
  // their depth in such chains, so that each one is relocated after its
  // master, and not in the order of the masters in memory
  std::vector<std::pair<int, GEntity *>> slaves;
  for(std::size_t i = 0; i < entities.size(); ++i) {
    if(entities[i]->dim() == 0) continue;
    int depth = 0;
    for(GEntity *e = entities[i]; e->getMeshMaster() != e && depth <= 100;
        e = e->getMeshMaster())
      depth++;
    if(depth) slaves.push_back(std::make_pair(depth, entities[i]));
  }
  std::stable_sort(
    slaves.begin(), slaves.end(),
    [](const std::pair<int, GEntity *> &a, const std::pair<int, GEntity *> &b) {
      return a.first < b.first;
    });

  for(auto &s : slaves) {
    GEntity *slaveEntity = s.second, *masterEntity = s.second->getMeshMaster();
    if(masterEntity->dim() == 2) {
      GFace *master = dynamic_cast<GFace *>(masterEntity);
      GFace *slave = dynamic_cast<GFace *>(slaveEntity);
      if(slave->affineTransform.size() < 16) continue;
      Msg::Info("Relocating nodes of slave surface %i using master %i%s",
                slave->tag(), master->tag(),
                useClosestPoint ? " (using closest point)" : "");
      relocateSlaveVertices(slave, slave->correspondingVertices,
                            useClosestPoint);
      relocateSlaveVertices(slave, slave->correspondingHighOrderVertices,
                            useClosestPoint);
    }
    else if(masterEntity->dim() == 1) {
      GEdge *master = dynamic_cast<GEdge *>(masterEntity);
      GEdge *slave = dynamic_cast<GEdge *>(slaveEntity);
      if(slave->affineTransform.size() < 16) continue;
      Msg::Info("Relocating nodes of slave curve %i using master %i%s",
                slave->tag(), master->tag(),
                useClosestPoint ? " (using closest point)" : "");
      relocateSlaveVertices(slave, slave->correspondingVertices,
                            useClosestPoint);
      relocateSlaveVertices(slave, slave->correspondingHighOrderVertices,
                            useClosestPoint);
    }
  }
}

// the image of a node by an affine transformation
static SPoint3 transformed(MVertex *v, const std::vector<double> &tfo)
{
  if(tfo.size() != 16) return v->point();
  double src[4] = {v->x(), v->y(), v->z(), 1}, xyz[3] = {0, 0, 0};
  for(int i = 0; i < 3; i++)
    for(int j = 0; j < 4; j++) xyz[i] += tfo[4 * i + j] * src[j];
  return SPoint3(xyz[0], xyz[1], xyz[2]);
}

void FixPeriodicMesh(GModel *m)
{
  if(CTX::instance()->abortOnError && Msg::GetErrorCount()) return;

  for(auto it = m->firstEdge(); it != m->lastEdge(); ++it) {
    GEdge *tgt = *it;

    // non complete periodic info (e.g. through extrusion)
    if(tgt->vertexCounterparts.empty()) continue;

    GEdge *src = dynamic_cast<GEdge *>(tgt->getMeshMaster());

    if(src != nullptr && src != tgt) {
      std::map<MVertex *, MVertex *> &v2v = tgt->correspondingVertices;
      std::map<MVertex *, MVertex *> &p2p = tgt->correspondingHighOrderVertices;
      p2p.clear();

      Msg::Info("Reconstructing periodicity for curve connection %d - %d",
                tgt->tag(), src->tag());

      std::map<MEdge, MLine *, MEdgeLessThan> srcEdges;
      for(std::size_t i = 0; i < src->getNumMeshElements(); i++) {
        MLine *srcLine = dynamic_cast<MLine *>(src->getMeshElement(i));
        if(!srcLine) {
          Msg::Error("Master element %d is not a line",
                     src->getMeshElement(i)->getNum());
          return;
        }
        srcEdges[MEdge(srcLine->getVertex(0), srcLine->getVertex(1))] = srcLine;
      }

      for(std::size_t i = 0; i < tgt->getNumMeshElements(); ++i) {
        MLine *tgtLine = dynamic_cast<MLine *>(tgt->getMeshElement(i));
        MVertex *vtcs[2];
        if(!tgtLine) {
          Msg::Error("Slave element %d is not a line",
                     tgt->getMeshElement(i)->getNum());
          return;
        }
        for(int iVtx = 0; iVtx < 2; iVtx++) {
          MVertex *vtx = tgtLine->getVertex(iVtx);
          auto tIter = v2v.find(vtx);
          if(tIter == v2v.end()) {
            Msg::Error("Cannot find periodic counterpart of node %d"
                       " of curve %d on curve %d",
                       vtx->getNum(), tgt->tag(), src->tag());
            return;
          }
          else
            vtcs[iVtx] = tIter->second;
        }

        auto srcIter = srcEdges.find(MEdge(vtcs[0], vtcs[1]));
        if(srcIter == srcEdges.end()) {
          Msg::Error("Can't find periodic counterpart of mesh edge %d-%d "
                     "on curve %d, connected to mesh edge %d-%d on curve %d",
                     tgtLine->getVertex(0)->getNum(),
                     tgtLine->getVertex(1)->getNum(), tgt->tag(),
                     vtcs[0]->getNum(), vtcs[1]->getNum(), src->tag());
          return;
        }
        else {
          MLine *srcLine = srcIter->second;
          // The counterpart edge can run in the opposite direction. Its
          // interior high-order nodes must then be paired in reverse order.
          const bool reversed = srcLine->getVertex(0) != vtcs[0];
          const std::size_t numVertices = tgtLine->getNumVertices();
          for(std::size_t i = 2; i < numVertices; i++)
          p2p[tgtLine->getVertex(i)] =
          srcLine->getVertex(reversed ? numVertices + 1 - i : i);
        }
      }
    }
  }

  if(CTX::instance()->mesh.hoPeriodic) {
    std::vector<GEntity *> modelEdges(m->firstEdge(), m->lastEdge());
    relocateSlaveVertices(modelEdges, CTX::instance()->mesh.hoPeriodic > 1);
  }

  for(auto it = m->firstFace(); it != m->lastFace(); ++it) {
    GFace *tgt = *it;

    // non complete periodic info (e.g. through extrusion)
    if(tgt->vertexCounterparts.empty()) continue;

    GFace *src = dynamic_cast<GFace *>(tgt->getMeshMaster());
    if(src != nullptr && src != tgt) {
      Msg::Info("Reconstructing periodicity for surface connection %d - %d",
                tgt->tag(), src->tag());

      std::map<MVertex *, MVertex *> &v2v = tgt->correspondingVertices;
      std::map<MVertex *, MVertex *> &p2p = tgt->correspondingHighOrderVertices;
      p2p.clear();

      if(tgt->getNumMeshElements() && v2v.empty()) {
        Msg::Info("No periodic vertices in surface %d (maybe due to a "
                  "structured mesh constraint on the target surface)",
                  tgt->tag());
        continue;
      }

      std::map<MFace, MElement *, MFaceLessThan> srcFaces;

      for(std::size_t i = 0; i < src->getNumMeshElements(); ++i) {
        MElement *srcElmt = src->getMeshElement(i);
        int nbVtcs = 0;
        if(dynamic_cast<MTriangle *>(srcElmt)) nbVtcs = 3;
        if(dynamic_cast<MQuadrangle *>(srcElmt)) nbVtcs = 4;
        std::vector<MVertex *> vtcs;
        vtcs.reserve(nbVtcs);
        for(int iVtx = 0; iVtx < nbVtcs; iVtx++) {
          vtcs.push_back(srcElmt->getVertex(iVtx));
        }
        srcFaces[MFace(vtcs)] = srcElmt;
      }

      for(std::size_t i = 0; i < tgt->getNumMeshElements(); ++i) {
        MElement *tgtElmt = tgt->getMeshElement(i);
        int nbVtcs = 0;
        if(dynamic_cast<MTriangle *>(tgtElmt)) nbVtcs = 3;
        if(dynamic_cast<MQuadrangle *>(tgtElmt)) nbVtcs = 4;
        std::vector<MVertex *> vtcs;
        for(int iVtx = 0; iVtx < nbVtcs; iVtx++) {
          MVertex *vtx = tgtElmt->getVertex(iVtx);

          auto tIter = v2v.find(vtx);
          if(tIter == v2v.end()) {
            Msg::Error("Cannot find periodic counterpart of node %d "
                       "of surface %d on surface %d",
                       vtx->getNum(), tgt->tag(), src->tag());
            return;
          }
          else
            vtcs.push_back(tIter->second);
        }

        MFace tgtFace(vtcs);
        auto srcIter = srcFaces.find(tgtFace);
        if(srcIter == srcFaces.end()) {
          std::ostringstream faceDef;
          for(int iVtx = 0; iVtx < nbVtcs; iVtx++)
            faceDef << vtcs[iVtx]->getNum() << " ";
          Msg::Error("Cannot find periodic counterpart of mesh face %s in "
                     "surface %d on surface %d",
                     faceDef.str().c_str(), tgt->tag(), src->tag());
          return;
        }
        else {
          MElement *srcElmt = srcIter->second;
          // Warning: this check is made in case the source and target surface
          // meshes are oriented differently (e.g. to be consistent with the
          // underlying orientation of the geometrical surfaces)
          bool revert = dot(tgtFace.normal(), srcIter->first.normal()) < 0;
          if(revert) srcElmt->reverse();
          bool sameCorners = true;
          for(int iVtx = 0; iVtx < nbVtcs; iVtx++)
            if(srcElmt->getVertex(iVtx) != vtcs[iVtx]) sameCorners = false;
          if(sameCorners) {
            for(std::size_t j = nbVtcs; j < srcElmt->getNumVertices(); j++)
              p2p[tgtElmt->getVertex(j)] = srcElmt->getVertex(j);
          }
          else {
            // the meshes were generated independently (e.g. transfinite or
            // extruded): match the high-order nodes through the transformation
            const std::vector<double> &tfo = tgt->affineTransform;
            for(std::size_t j = nbVtcs; j < tgtElmt->getNumVertices(); j++) {
              MVertex *best = nullptr;
              double dmin = 0.;
              for(std::size_t k = nbVtcs; k < srcElmt->getNumVertices(); k++) {
                double d = transformed(srcElmt->getVertex(k), tfo)
                             .distance(tgtElmt->getVertex(j)->point());
                if(!best || d < dmin) {
                  best = srcElmt->getVertex(k);
                  dmin = d;
                }
              }
              if(best) p2p[tgtElmt->getVertex(j)] = best;
            }
          }
          if(revert) srcElmt->reverse();
        }
      }
    }
  }

  if(CTX::instance()->mesh.hoPeriodic) {
    std::vector<GEntity *> modelFaces(m->firstFace(), m->lastFace());
    relocateSlaveVertices(modelFaces, CTX::instance()->mesh.hoPeriodic > 1);
  }
}

// #include <google/profiler.h>

// Mesh the extruded curves again, after their sources (a copy can be the
// source of another one)
static void meshExtrudedCurvesAgain(GModel *m)
{
  std::vector<GEdge *> todo;
  for(GEdge *ge : m->getEdges()) {
    if(!ge->meshAttributes.extrude ||
       !ge->meshAttributes.extrude->mesh.ExtrudeMesh)
      continue;
    ge->meshStatistics.status = GEdge::PENDING;
    todo.push_back(ge);
  }
  for(std::size_t pass = 0; pass <= todo.size() && !todo.empty(); pass++) {
    std::vector<GEdge *> left;
    for(GEdge *ge : todo) {
      meshGEdge mge;
      mge(ge);
      if(ge->meshStatistics.status != GEdge::DONE) left.push_back(ge);
    }
    todo.swap(left);
  }
}

// The curves of a surface recombined into quadrangles only need an even
// number of elements each: those the user did not constrain are meshed again
// with one more; the masters, then their periodic copies, then the extruded
// ones (the copies of their sources). True if a curve was meshed again.
static bool makeCurveMeshesEven(GModel *m)
{
  bool any = false;
  auto extruded = [](GEdge *ge) {
    return ge->meshAttributes.extrude &&
           ge->meshAttributes.extrude->mesh.ExtrudeMesh;
  };
  for(int pass = 0; pass < 10; pass++) {
    bool changed = false;
    for(GEdge *ge : m->getEdges()) {
      bool needed = false;
      for(GFace *gf : ge->faces())
        if(fullQuadRecombination(gf)) needed = true;
      if(!needed || ge->isMeshDegenerated() || extruded(ge)) continue;
      GEdge *master = dynamic_cast<GEdge *>(ge->getMeshMaster());
      if(pass == 0 && master == ge) {
        if(ge->lines.size() % 2 == 0 ||
           ge->meshAttributes.method == MESH_TRANSFINITE)
          continue;
        meshGEdge mge;
        mge.ForceNumberOfSubdivisions = (int)ge->lines.size() + 1;
        mge(ge);
        changed = true;
      }
      else if(pass && master && master != ge &&
              ge->lines.size() != master->lines.size()) {
        meshGEdge mge;
        mge(ge);
        changed = true;
      }
    }
    if(changed) any = true;
    if(pass && !changed) break;
  }
  if(any) meshExtrudedCurvesAgain(m);
  return any;
}

static bool quantize1DIfNeeded(GModel *m)
{
  if(CTX::instance()->mesh.algoRecombine == 2 ||
     CTX::instance()->mesh.algoRecombine == 3) {
    makeCurveMeshesEven(m);
    return true;
  }

  if(CTX::instance()->mesh.recombineAll) {
    std::vector<int> C;
    std::vector<int> N;
    quantizeCurvesForEvenSurfaceSubdivision(C, N);

    // the masters, then their periodic copies (and the copies of copies),
    // then the extruded curves (the copies of their sources)
    bool any = false;
    for(int pass = 0; pass < 10; pass++) {
      bool changed = false;
      for(std::size_t i = 0; i < C.size(); i++) {
        GEdge *ge = m->getEdgeByTag(C[i]);
        if(!ge || (int)ge->lines.size() == N[i]) continue;
        if(ge->meshAttributes.extrude &&
           ge->meshAttributes.extrude->mesh.ExtrudeMesh)
          continue;
        if((pass == 0) != (ge->getMeshMaster() == ge)) continue;
        Msg::Debug("Remeshing Curve %d for Even Quantization", C[i]);
        meshGEdge mge;
        mge.ForceNumberOfSubdivisions = N[i];
        mge(ge);
        changed = true;
      }
      if(changed) any = true;
      if(pass && !changed) break;
    }
    if(any) meshExtrudedCurvesAgain(m);
    //    for(auto it = m->firstFace(); it != m->lastFace(); ++it) {
    //      auto ed = (*it)->edges();
    //      int count = 0;
    //      printf("Face %d ",(*it)->tag());
    //      for (auto e : ed){
    //	size_t x = e->lines.size();
    //	count += x;
    //	printf("(%d,%d) ",e->tag(),x);
    //      }
    //      printf("--> count %d\n",count);
    //    }
  }
  return true;
}

// With PACK, the boundary loops of discrete surfaces must stay polygons: a
// closed curve gets at least 3 segments, two curves sharing both their
// endpoints at least 2 each (OCCFace imposes the same minima on its wires).
// Restored after the generation.
class PackDiscreteLoops {
  std::map<GEdge *, int> _minimumSegments;
  void require(GEdge *edge, int minimum)
  {
    if(edge->meshAttributes.minimumMeshSegments >= minimum) return;
    _minimumSegments.emplace(edge, edge->meshAttributes.minimumMeshSegments);
    edge->meshAttributes.minimumMeshSegments = minimum;
  }

public:
  PackDiscreteLoops(GModel *model)
  {
    if(!model) return;
    for(GFace *face : model->getFaces()) {
      if(face->geomType() != GEntity::DiscreteSurface ||
         face->getMeshingAlgo() != ALGO_2D_PACK_PRLGRMS)
        continue;
      std::map<std::pair<int, int>, std::set<GEdge *>> edgesByEndpoints;
      for(GEdge *edge : face->edges()) {
        GVertex *first = edge->getBeginVertex();
        GVertex *second = edge->getEndVertex();
        if(!first || !second) continue;
        if(first == second)
          require(edge, 3);
        else
          edgesByEndpoints[std::minmax(first->tag(), second->tag())].insert(
            edge);
      }
      for(const auto &entry : edgesByEndpoints)
        if(entry.second.size() == 2)
          for(GEdge *edge : entry.second) require(edge, 2);
    }
  }
  ~PackDiscreteLoops()
  {
    for(const auto &entry : _minimumSegments)
      entry.first->meshAttributes.minimumMeshSegments = entry.second;
  }
};

// true if the meshing steps leave the mesh of the entity as it is
// (Mesh.MeshOnlyVisible, Mesh.MeshOnlyEmpty)
static bool keepsItsMesh(GEntity *ge)
{
  return ge->isFullyDiscrete() ||
         (CTX::instance()->mesh.meshOnlyVisible && !ge->getVisibility()) ||
         (CTX::instance()->mesh.meshOnlyEmpty && ge->getNumMeshElements());
}

// deletes the meshes of the surfaces (if dim == 1) and of the volumes that will
// be meshed again from dimension dim, or whose boundary will be
static void deleteMeshesMeshedAgain(GModel *m, int dim)
{
  std::set<GFace *> keptFaces;
  for(auto it = m->firstFace(); it != m->lastFace(); ++it) {
    GFace *gf = *it;
    bool keep = keepsItsMesh(gf);
    if(keep && dim == 1) {
      for(GEdge *ge : gf->edges()) keep = keep && keepsItsMesh(ge);
      for(GEdge *ge : gf->getEmbeddedEdges()) keep = keep && keepsItsMesh(ge);
    }
    if(keep)
      keptFaces.insert(gf);
    else if(dim == 1)
      deMeshGFace()(gf);
  }
  for(auto it = m->firstRegion(); it != m->lastRegion(); ++it) {
    GRegion *gr = *it;
    bool keep = keepsItsMesh(gr);
    for(GFace *gf : gr->faces()) keep = keep && keptFaces.count(gf);
    for(GFace *gf : gr->embeddedFaces()) keep = keep && keptFaces.count(gf);
    if(dim == 1)
      for(GEdge *ge : gr->embeddedEdges()) keep = keep && keepsItsMesh(ge);
    if(!keep) deMeshGRegion()(gr);
  }
}

bool GenerateMesh(GModel *m, int ask, bool nested)
{
  // ProfilerStart("gmsh.prof");
  if(!nested && modelBusy()) return false;
  // released however this ends, e.g. by an exception thrown by Msg::Error
  modelLock lock;

  // the stage times of the outermost generation (the background mesh of the
  // quad meshers is generated inside)
  if(!generateMeshDepth) meshStageTimes.clear();
  struct DepthGuard {
    DepthGuard() { generateMeshDepth++; }
    ~DepthGuard() { generateMeshDepth--; }
  } depthGuard;
  const double wallStart = TimeOfDay(), cpuStart = Cpu();

  Msg::ResetErrorCounter();

  m->clearLastMeshEntityError();
  m->clearLastMeshVertexError();

  // Initialize pseudo random mesh generator with the same seed
  srand(CTX::instance()->mesh.randomSeed);

  PackDiscreteLoops packDiscreteLoops(m);

  // Change any high order elements back into first order ones (but skip
  // discrete entities)
  SetOrder1(m, false, true);
  FixPeriodicMesh(m);

  // The packing of parallelograms needs a guiding field (a scaled cross
  // field), computed on a triangulation of the model
  if(ask >= 1 && ask <= 3 && packingOfParallelogramsIsUsed(m)) {
    FieldManager *fields = m->getFields();
    const int old = m->getMeshStatus(false);
    const bool exists = backgroundMeshAndGuidingFieldExists(m);
    // a direction field given by the user is used as is
    const bool given =
      fields->getDirectionField() && fields->getGuidingField() <= 0;
    // the field of a previous call is only used to go on with the mesh whose
    // curves were sized with it; any other request for curves or surfaces is
    // a new mesh, with a new field (the geometry, the options or the surfaces
    // to mesh may have changed)
    const bool reuse = exists && old == 1 && ask >= 2;
    // nothing to do if only the volumes are left to mesh
    const bool needed = (ask <= 2 || old < 2);
    if(!given && !reuse && needed) {
      if(old >= 1 && CTX::instance()->mesh.meshOnlyEmpty)
        Msg::Warning("The guiding field of the packing of parallelograms is "
                     "computed on a new triangulation of the model: the "
                     "existing mesh is not kept (Mesh.MeshOnlyEmpty)");
      // an existing triangulation is used, unless it was made with a
      // previous guiding field
      const bool overwriteGModelMesh = fields->getGuidingField() > 0;
      const std::size_t first = meshStageTimes.size();
      const double w = TimeOfDay(), c = Cpu();
      if(BuildBackgroundMeshAndGuidingField(m, overwriteGModelMesh, true,
                                           true) != 0) {
        Msg::Error("Could not build background guiding field; meshing aborted");
        return false;
      }
      addRemainingStageTime("guiding field", first, w, c);
    }
  }

  // dimension of previous/existing mesh
  int old = m->getMeshStatus(false);

  // 1D mesh
  if(ask == 1 || (ask > 1 && old < 1)) {
    const double w = TimeOfDay(), c = Cpu();
    deleteMeshesMeshedAgain(m, 1);
    Mesh0D(m);
    Mesh1D(m);
    quantize1DIfNeeded(m);
    if(generateMeshDepth == 1)
      AddMeshStageTime("1D mesh", TimeOfDay() - w, Cpu() - c);
  }

  // 2D mesh
  if(ask == 2 || (ask > 2 && old < 2)) {
    const double w = TimeOfDay(), c = Cpu();
    deleteMeshesMeshedAgain(m, 2);
    // (the curves may have been meshed before the recombination into
    // quadrangles only was asked for; the surfaces, which are all meshed
    // again, must not keep the nodes of the curves that change)
    if((CTX::instance()->mesh.algoRecombine == 2 ||
        CTX::instance()->mesh.algoRecombine == 3) &&
       !CTX::instance()->mesh.meshOnlyEmpty &&
       !CTX::instance()->mesh.meshOnlyVisible && makeCurveMeshesEven(m))
      std::for_each(m->firstFace(), m->lastFace(), deMeshGFace());
    Mesh2D(m);
    if(generateMeshDepth == 1)
      AddMeshStageTime("2D mesh", TimeOfDay() - w, Cpu() - c);
  }

  if(m->getMeshStatus() >= 2 && CTX::instance()->mesh.optimizePyramids < 0.) {
    // make sure surface mesh is correctly oriented before meshing in 3D if we
    // push points along the normals to create pyramids
    std::for_each(m->firstFace(), m->lastFace(), orientMeshGFace());
  }

  // 3D mesh
  if(ask == 3) {
    const std::size_t first = meshStageTimes.size();
    const double w = TimeOfDay(), c = Cpu();
    Mesh3D(m);
    if(generateMeshDepth == 1 && meshStageTimes.size() > first)
      addRemainingStageTime("3D, other", first, w, c);
  }

  // Orient the line and surface meshes so that they match the orientation of
  // the geometrical entities and/or the user orientation constraints
  if(m->getMeshStatus() >= 1)
    std::for_each(m->firstEdge(), m->lastEdge(), orientMeshGEdge());
  if(m->getMeshStatus() >= 2) {
    std::for_each(m->firstFace(), m->lastFace(), orientMeshGFace());
    for(GRegion *gr : m->getRegions())
      if(gr->meshAttributes.outwardOrientation)
        gr->orientSurfaceMeshesOutwards();
  }

  // Optimize quality of 3D tet mesh
  const double wallOptimize = TimeOfDay(), cpuOptimize = Cpu();
  if(m->getMeshStatus() == 3 &&
     CTX::instance()->mesh.algo3d != ALGO_3D_INITIAL_ONLY &&
     CTX::instance()->mesh.algo3d != ALGO_3D_HXT) {
    for(int i = 0; i < std::max(CTX::instance()->mesh.optimize,
                                CTX::instance()->mesh.optimizeNetgen);
        i++) {
      // pdel3d optimizes its meshes itself
      if(CTX::instance()->mesh.optimize > i &&
         CTX::instance()->mesh.algo3d != ALGO_3D_PDEL3D)
        OptimizeMesh(m);
      if(CTX::instance()->mesh.optimizeNetgen > i) OptimizeMesh(m, "Netgen");
    }
  }

  if(generateMeshDepth == 1 && m->getMeshStatus() == 3 &&
     CTX::instance()->mesh.recombine3DAll) {
    AddMeshStageTime("tet optimization", TimeOfDay() - wallOptimize,
                     Cpu() - cpuOptimize);
    PrintHexDominantMeshQuality(m, wallStart, cpuStart);
  }

  // Subdivide into quads or hexas
  if(m->getMeshStatus() == 2 && CTX::instance()->mesh.algoSubdivide == 1)
    RefineMesh(m, CTX::instance()->mesh.secondOrderLinear, true, false, true);
  else if(m->getMeshStatus() == 3 && CTX::instance()->mesh.algoSubdivide == 2)
    RefineMesh(m, CTX::instance()->mesh.secondOrderLinear, false, true, true);
  else if(m->getMeshStatus() >= 2 && CTX::instance()->mesh.algoSubdivide == 3)
    BarycentricRefineMesh(m);

  if(m->getMeshStatus() && CTX::instance()->mesh.order > 1) {
    MeshHighOrder(m, CTX::instance()->mesh.order,
                  CTX::instance()->mesh.secondOrderLinear,
                  CTX::instance()->mesh.secondOrderIncomplete,
                  CTX::instance()->mesh.meshOnlyVisible);
  }

  // make sure periodic meshes are actually periodic and store periodic node
  // correspondences
  FixPeriodicMesh(m);

  Msg::Info("%d nodes %d elements", m->getNumMeshVertices(),
            m->getNumMeshElements());

  GetQualityFast(m, m->getMeshStatus(), CTX::instance()->mesh.minQuality,
                 CTX::instance()->mesh.avgQuality);
  Msg::Debug("ICN mesh quality: min=%g avg=%g",
             CTX::instance()->mesh.minQuality,
             CTX::instance()->mesh.avgQuality);

  Msg::PrintErrorCounter("Mesh generation error summary");

  if(backgroundMeshAndGuidingFieldExists(m)) {
    removeAllMeshEntitiesThatHaveSmallEdges();
  }

  // ProfilerStop();
  return true;
}
