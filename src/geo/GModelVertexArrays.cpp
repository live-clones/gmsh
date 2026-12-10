// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <cmath>
#include <map>
#include <unordered_map>
#include "GModelVertexArrays.h"
#include "GmshMessage.h"
#include "GmshDefines.h"
#include "GModel.h"
#include "MLine.h"
#include "MTriangle.h"
#include "MQuadrangle.h"
#include "MTetrahedron.h"
#include "MHexahedron.h"
#include "MTHexahedron.h"
#include "MPrism.h"
#include "MPyramid.h"
#include "MTrihedron.h"
#include "MPolygon.h"
#include "MPolyhedron.h"
#include "Context.h"
#include "OwnerCache.h"
#include "ElementSpheres.h"
#include "FaceMatcher.h"
#include "VertexArray.h"
#include "OS.h"
#include "SmoothData.h"
#include "Iso.h"
#include <set>

// the edges of an element that are drawn, a bit each, and whether it is curved
// (an element with more edges, or whose edges are not drawn one to one, has no
// mask)
enum {
  MAX_MASKED_EDGES = 14,
  EDGES_CURVED = 1 << 14,
  EDGES_NOT_MASKED = 0xffff
};

static const double curvedRepTol = 1.e-5;

// The colour of a selected entity: the cursor merely resting on one is not
// the same as having chosen it, so what is hovered is drawn in the highlight
// colour instead (Geometry.Color.HighlightTwo, which nothing else uses).
unsigned int getSelectionColor(GEntity *e)
{
  return (e && e->getSelection() == GEntity::SelectHover) ?
           CTX::instance()->color.geom.highlight[2] :
           CTX::instance()->color.geom.selection;
}

// (what is merged across entities and kept takes the colour an entity has
// unselected: a selected one is drawn again on top, and the selection
// changes without anything being rebuilt)
unsigned int getColorByEntity(GEntity *e, bool withSelection)
{
  if(withSelection && e->getSelection()) { return getSelectionColor(e); }
  else if(e->useColor()) { // forced from a script
    return e->getColor();
  }
  else if(CTX::instance()->mesh.colorCarousel == 1) { // by elementary entity
    return CTX::instance()->color.mesh.carousel[abs(e->tag() % 20)];
  }
  else if(CTX::instance()->mesh.colorCarousel == 2) { // by physical entity
    int np = e->physicals.size();
    int p = np ? e->physicals[np - 1] : 0;
    return CTX::instance()->color.mesh.carousel[abs(p % 20)];
  }
  else {
    return CTX::instance()->color.fg;
  }
}

// The colour of the elements of an entity. It is that of the entity unless
// elements are coloured by type or by partition, so that it is worked out once
// and not for each element. (The entity is the one the elements are drawn
// for: looking for it through the nodes, as was done, gave the foreground
// colour to the elements that only have nodes on the boundary.)
class elementColor {
private:
  int _carousel;
  unsigned int _entity, _selection;
  const CTX *_ctx;

public:
  elementColor(GEntity *e)
    : _carousel(CTX::instance()->mesh.colorCarousel),
      _entity(getColorByEntity(e, true)),
      _selection(CTX::instance()->color.geom.selection), _ctx(CTX::instance())
  {
  }
  unsigned int operator()(MElement *ele) const
  {
    if(ele->getVisibility() > 1) return _selection;
    if(_carousel == 0) { // by element type
      switch(ele->getType()) {
      case TYPE_LIN: return _ctx->color.mesh.line;
      case TYPE_TRI: return _ctx->color.mesh.triangle;
      case TYPE_QUA: return _ctx->color.mesh.quadrangle;
      case TYPE_TET: return _ctx->color.mesh.tetrahedron;
      case TYPE_HEX:
      case TYPE_THEX: return _ctx->color.mesh.hexahedron;
      case TYPE_PRI: return _ctx->color.mesh.prism;
      case TYPE_PYR: return _ctx->color.mesh.pyramid;
      case TYPE_TRIH: return _ctx->color.mesh.trihedron;
      case TYPE_POLYG: return _ctx->color.mesh.polygon;
      case TYPE_POLYH: return _ctx->color.mesh.polyhedron;
      default: return _ctx->color.mesh.node;
      }
    }
    if(_carousel == 3) // by partition
      return _ctx->color.mesh.carousel[std::abs(ele->getPartition() % 20)];
    return _entity; // by elementary or physical entity
  }
};

// the nodes of an element, as the clipping planes are asked about them (see
// ClipPlanes.h)
static auto nodesOf(MElement *ele)
{
  return [ele](int j, int k) {
    MVertex *v = ele->getVertex(j);
    return k == 0 ? v->x() : k == 1 ? v->y() : v->z();
  };
}

bool isElementVisible(MElement *ele)
{
  if(!ele->getVisibility()) return false;
  // (CTX::instance() is not inlined across translation units: once only)
  CTX *ctx = CTX::instance();
  if(ctx->mesh.qualitySup) {
    double q;
    if(ctx->mesh.qualityType == 3)
      q = ele->distoShapeMeasure();
    else if(ctx->mesh.qualityType == 2)
      q = ele->gammaShapeMeasure();
    else if(ctx->mesh.qualityType == 1)
      q = ele->minSIGEShapeMeasure();
    else
      q = ele->minSICNShapeMeasure();
    if(q < ctx->mesh.qualityInf || q > ctx->mesh.qualitySup) return false;
  }
  if(ctx->mesh.radiusSup) {
    double r = ele->maxEdge();
    if(r < ctx->mesh.radiusInf || r > ctx->mesh.radiusSup) return false;
  }
  // nothing about the clipping planes here: OpenGL applies them, and what
  // they add is built into va_clip_*
  return true;
}

template <class T> static bool areOnlySomeElementsVisible(std::vector<T *> &elements)
{
  bool visible = false, hidden = false;
  for(std::size_t i = 0; i < elements.size(); i++) {
    bool v = isElementVisible(elements[i]);
    if(v) visible = true;
    else hidden = true;
    if(hidden && visible) return true;
  }
  return false;
}

template <class T> static bool areSomeElementsCurved(std::vector<T *> &elements)
{
  for(std::size_t i = 0; i < elements.size(); i++)
    if(elements[i]->getPolynomialOrder() > 1) return true;
  return false;
}

// is the element drawn with its curved representation?
static bool isCurved(MElement *ele)
{
  return (ele->getPolynomialOrder() > 1) &&
         (ele->maxDistToStraight() > curvedRepTol * ele->getInnerRadius());
}

// Mesh.Explode: the n points of an element moved towards its barycentre pc
// (or away from it) by the factor
static void explodeAbout(const SPoint3 &pc, double factor, int n, double *x,
                         double *y, double *z)
{
  if(factor == 1.) return;
  for(int k = 0; k < n; k++) {
    x[k] = pc[0] + factor * (x[k] - pc[0]);
    y[k] = pc[1] + factor * (y[k] - pc[1]);
    z[k] = pc[2] + factor * (z[k] - pc[2]);
  }
}

template <class T>
static void addSmoothNormals(GEntity *e, std::vector<T *> &elements)
{
  for(std::size_t i = 0; i < elements.size(); i++) {
    MElement *ele = elements[i];
    const bool curved = isCurved(ele);
    SPoint3 pc(0., 0., 0.);
    if(CTX::instance()->mesh.explode != 1.) pc = ele->barycenter();
    for(int j = 0; j < ele->getNumFacesRep(curved); j++) {
      double x[3], y[3], z[3];
      SVector3 n[3];
      ele->getFaceRep(curved, j, x, y, z, n);
      explodeAbout(pc, CTX::instance()->mesh.explode, 3, x, y, z);
      for(int k = 0; k < 3; k++) {
        e->model()->normals->add(x[k], y[k], z[k], n[k][0], n[k][1], n[k][2]);
      }
    }
  }
}

// same for the edges: only those of the boundary faces are drawn
static bool removeInteriorEdges()
{
  return CTX::instance()->mesh.drawSkinEdgesOnly ? true : false;
}

// drop the faces interior to a 3D mesh (shared by two elements of the same
// entity) when only the skin is asked for
static bool removeInteriorFaces()
{
  return CTX::instance()->mesh.drawSkinOnly ? true : false;
}

// number of face representations per topological face, or 0 if they do not map
// onto each other
static int repPerFace(MElement *ele, bool curved)
{
  // the triangles of a polytope are not grouped face by face, as many per face
  // (fans of faces of different sizes, or the boundary of its given simplices)
  if(ele->getType() == TYPE_POLYG || ele->getType() == TYPE_POLYH) return 0;
  int numRep = ele->getNumFacesRep(curved), numFaces = ele->getNumFaces();
  if(numFaces <= 0 || numRep <= 0 || numRep % numFaces) return 0;
  return numRep / numFaces;
}

// The skin of a set of 3D elements: their faces that no other element of the
// set shares, in the order of the elements, and apart the elements whose
// faces cannot be told from what draws them, which are drawn whole.
struct meshSkin {
  std::vector<std::pair<MElement *, int> > faces;
  std::vector<MElement *> whole;
};

// The faces (the edges, if in 2D) of a set of elements that no other element
// of the set shares, as (index of the element, face), in the order of the
// elements; the elements with a 0 in `use', if given, are left out. Each
// thread matches its share of the faces, in a table of its own (see
// FaceMatcher.h).
void findBoundaryOfElements(const std::vector<MElement *> &elements,
                            bool in2D, const std::vector<std::uint8_t> *use,
                            std::vector<std::pair<std::uint32_t, int> > &left)
{
  left.clear();
  std::size_t num = elements.size();
  int nthreads = CTX::instance()->numThreadsFor(num, 1000);
  std::vector<std::vector<std::pair<std::uint32_t, int> > > found(nthreads);
#pragma omp parallel for schedule(static, 1) num_threads(nthreads)
  for(int t = 0; t < nthreads; t++) {
    FaceMatcher<std::uintptr_t, std::uint32_t> matcher;
    std::vector<MVertex *> fv;
    std::vector<std::uintptr_t> many;
    for(std::size_t i = 0; i < num; i++) {
      if(use && !(*use)[i]) continue;
      MElement *ele = elements[i];
      // (the faces of an element are hashed together, then added)
      int nf = in2D ? ele->getNumEdges() : ele->getNumFaces();
      if(nf > 255) continue; // (faces are numbered on 8 bits in the matcher)
      bool polyhedron = !in2D && ele->getType() == TYPE_POLYH;
      std::uint64_t hash[8];
      for(int j0 = 0; j0 < nf; j0 += 8) {
        int n = std::min(nf - j0, 8);
        for(int j = 0; j < n; j++) {
          std::uintptr_t k[4] = {0, 0, 0, 0}, *kk = k;
          int nc;
          if(polyhedron) { // (a face can have any number of corners)
            ele->getFaceVertices(j0 + j, fv);
            nc = (int)fv.size();
            many.resize(nc);
            for(int c = 0; c < nc; c++) many[c] = (std::uintptr_t)fv[c];
            kk = many.data();
          }
          else {
            MVertex *v[4];
            nc = in2D ? ele->getEdgeCorners(j0 + j, v) :
                        ele->getFaceCorners(j0 + j, v);
            for(int c = 0; c < nc; c++) k[c] = (std::uintptr_t)v[c];
          }
          hash[j] = (nc >= 2 && matcher.share(kk, nc, nthreads) == t) ?
                      matcher.hashOf(kk, nc, 0) :
                      0;
        }
        for(int j = 0; j < n; j++)
          if(hash[j]) matcher.add(hash[j], (std::uint32_t)i, j0 + j);
      }
    }
    matcher.forEachLeft([&](std::uint32_t i, int j) {
      found[t].push_back(std::make_pair(i, j));
    });
  }
  for(auto &f : found) left.insert(left.end(), f.begin(), f.end());
  std::sort(left.begin(), left.end());
}

static void findSkin(const std::vector<MElement *> &elements, meshSkin &skin)
{
  skin.faces.clear();
  skin.whole.clear();
  std::size_t num = elements.size();
  if(num >= 0xffffffffu) { // (they are numbered on 32 bits)
    skin.whole = elements;
    return;
  }

  // (what decides it is not cheap for curved elements: once, not per thread)
  std::vector<std::uint8_t> mapped(num);
  int nthreads = CTX::instance()->numThreadsFor(num, 1000);
#pragma omp parallel for schedule(static) num_threads(nthreads)
  for(std::size_t i = 0; i < num; i++)
    mapped[i] = repPerFace(elements[i], isCurved(elements[i])) ? 1 : 0;
  for(std::size_t i = 0; i < num; i++)
    if(!mapped[i]) skin.whole.push_back(elements[i]);

  std::vector<std::pair<std::uint32_t, int> > left;
  findBoundaryOfElements(elements, false, &mapped, left);
  skin.faces.reserve(left.size());
  for(auto &f : left)
    skin.faces.push_back(std::make_pair(elements[f.first], f.second));
}

// add the section a clipping plane cuts out of an element, moved slightly
// towards the kept side so that the plane does not clip it away (the other
// planes still do)
static void addCapInArray(VertexArray *va, MElement *ele, unsigned int *col)
{
  if(ele->getType() == TYPE_POLYH) {
    // a polyhedron need not be convex and can have any number of edges: its
    // section is the union of those of its tetrahedra
    MPolyhedron *p = static_cast<MPolyhedron *>(ele);
    for(int i = 0; i < p->getNumTetrahedra(); i++) {
      MTetrahedron t = p->getTetrahedron(i);
      addCapInArray(va, &t, col);
    }
    return;
  }
  // a THex is cut as its hexahedron (its diagonals are not looked at)
  if(ele->getType() == TYPE_THEX) {
    THexAsHexahedron h = static_cast<MTHexahedron *>(ele)->getHexahedron();
    addCapInArray(va, &h, col);
    return;
  }

  int nv = ele->getNumPrimaryVertices();
  int ne = ele->getNumEdges();
  if(nv < 4 || ne < 6 || ne > 12) return; // not a convex 3D element we can cut

  for(int c = 0; c < 6; c++) {
    if(!(CTX::instance()->mesh.clip & (1 << c))) continue;
    double *pl = CTX::instance()->clipPlane[c];
    int neg = 0, pos = 0;
    for(int i = 0; i < nv; i++) {
      MVertex *v = ele->getVertex(i);
      if(clipPlanes::eval(c, v->x(), v->y(), v->z()) < 0.)
        neg++;
      else
        pos++;
    }
    if(!neg || !pos) continue; // the plane does not cut this element

    double n[3] = {pl[0], pl[1], pl[2]};
    double len = sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
    if(len < 1.e-15) continue;
    for(int i = 0; i < 3; i++) n[i] /= len;

    double xp[12], yp[12], zp[12];
    int nb = 0;
    for(int j = 0; j < ne && nb < 12; j++) {
      MEdge ed = ele->getEdge(j);
      MVertex *a = ed.getVertex(0), *b = ed.getVertex(1);
      double da = clipPlanes::eval(c, a->x(), a->y(), a->z());
      double db = clipPlanes::eval(c, b->x(), b->y(), b->z());
      if((da < 0. && db < 0.) || (da >= 0. && db >= 0.)) continue;
      double t = (da == db) ? 0. : da / (da - db);
      double x = a->x() + t * (b->x() - a->x());
      double y = a->y() + t * (b->y() - a->y());
      double z = a->z() + t * (b->z() - a->z());
      // a plane through a corner crosses every edge that meets there
      bool same = false;
      for(int k = 0; k < nb; k++)
        if(fabs(x - xp[k]) < 1.e-12 && fabs(y - yp[k]) < 1.e-12 &&
           fabs(z - zp[k]) < 1.e-12) {
          same = true;
          break;
        }
      if(same) continue;
      xp[nb] = x;
      yp[nb] = y;
      zp[nb] = z;
      nb++;
    }
    if(nb < 3) continue;

    OrderPolygonInPlane(nb, n, xp, yp, zp, nullptr);

    double eps = 1.e-5 * CTX::instance()->lc;
    for(int i = 0; i < nb; i++) {
      xp[i] += eps * n[0];
      yp[i] += eps * n[1];
      zp[i] += eps * n[2];
    }

    SVector3 nn[3] = {SVector3(n[0], n[1], n[2]), SVector3(n[0], n[1], n[2]),
                      SVector3(n[0], n[1], n[2])};
    for(int j = 2; j < nb; j++) {
      double x[3] = {xp[0], xp[j - 1], xp[j]};
      double y[3] = {yp[0], yp[j - 1], yp[j]};
      double z[3] = {zp[0], zp[j - 1], zp[j]};
      va->add(x, y, z, nn, col, false);
    }
  }
}

// does a plane cut through this element? Those are the elements whole
// element mode draws whole, and the only ones whose faces can lie between
// what is kept and what is removed.
static bool elementIsCut(MElement *ele)
{
  if(ele->getDim() < 3 && CTX::instance()->clipOnlyVolume) return false;
  return clipPlanes::cuts(CTX::instance()->mesh.clip,
                          (int)ele->getNumVertices(), nodesOf(ele));
}

// is this element kept by whole element mode?
bool elementIsKept(MElement *ele)
{
  return clipPlanes::keeps(CTX::instance()->mesh.clip, ele->getDim(),
                           (int)ele->getNumVertices(), nodesOf(ele));
}

// the elements a plane cuts, to be drawn whole while OpenGL clips the rest
template <class T>
static void gatherCutElements(std::vector<T *> &elements,
                              std::vector<T *> &cut)
{
  for(std::size_t i = 0; i < elements.size(); i++) {
    if(!isElementVisible(elements[i])) continue;
    // an element cut by one plane can be entirely beyond another
    if(!elementIsKept(elements[i])) continue;
    if(!elementIsCut(elements[i])) continue;
    cut.push_back(elements[i]);
  }
}

// one line of what represents the edges of an element (or one triangle of what
// represents its faces), exploded about pc and with the smoothed normals of a
// surface if asked
static void addEdgeRep(GEntity *e, VertexArray *va, MElement *ele, bool curved,
                       int j, const SPoint3 &pc, unsigned int *col,
                       bool unique)
{
  double x[2], y[2], z[2];
  SVector3 n[2];
  ele->getEdgeRep(curved, j, x, y, z, n);
  explodeAbout(pc, CTX::instance()->mesh.explode, 2, x, y, z);
  if(e->dim() == 2 && CTX::instance()->mesh.smoothNormals)
    for(int k = 0; k < 2; k++)
      e->model()->normals->get(x[k], y[k], z[k], n[k][0], n[k][1], n[k][2]);
  va->add(x, y, z, n, col, unique);
}

static void addFaceRep(GEntity *e, VertexArray *va, MElement *ele, bool curved,
                       int j, const SPoint3 &pc, unsigned int *col)
{
  double x[3], y[3], z[3];
  SVector3 n[3];
  ele->getFaceRep(curved, j, x, y, z, n);
  explodeAbout(pc, CTX::instance()->mesh.explode, 3, x, y, z);
  if(e->dim() == 2 && CTX::instance()->mesh.smoothNormals)
    for(int k = 0; k < 3; k++)
      e->model()->normals->get(x[k], y[k], z[k], n[k][0], n[k][1], n[k][2]);
  va->add(x, y, z, n, col, false);
}

// An array for each thread that fills `va`, put together in the order of the
// threads at the end, which with a static schedule is the order of a serial
// run (one thread fills `va` itself). The threads share the filter of `va`,
// which also lives across the calls made for each type of element.
class arraysPerThread {
private:
  VertexArray *_va;
  std::vector<VertexArray *> _own;

public:
  arraysPerThread(VertexArray *va, bool used, int nthreads, int numVertices,
                  std::size_t numElements)
    : _va(va), _own(nthreads, va)
  {
    if(nthreads == 1 || !used) return;
    UniqueElementFilter *filter = va->getUniqueFilter(true);
    for(auto &own : _own) {
      own = new VertexArray(numVertices, numElements / nthreads + 100);
      own->setUniqueFilter(filter);
    }
  }
  VertexArray *mine() { return _own[_own.size() == 1 ? 0 : Msg::GetThreadNum()]; }
  ~arraysPerThread()
  {
    for(auto own : _own) {
      if(own == _va) continue;
      _va->merge(own);
      delete own;
    }
  }
};

// The edges each element is the first to meet, a bit each (see
// MAX_MASKED_EDGES), found in a loop that does nothing else: the table of the
// filter does not fit in the caches, and its misses overlap far better than
// when edges are drawn between them. With a topology an edge is told by its
// two nodes rather than by its coordinates: cheaper, exact, and what
// represents it need not be asked for.
template <class T>
static void findNewEdges(std::vector<T *> &elements, UniqueElementFilter *filter,
                         const elementColor &color, int nthreads,
                         std::vector<std::uint16_t> &mask)
{
  long int numIn = 0, numKept = 0;
  mask.assign(elements.size(), 0);
  // size the tables up front: growing them by successive doublings costs about
  // as much as the lookups themselves
  filter->reserve(2 * elements.size());
#pragma omp parallel for schedule(static) num_threads(nthreads) \
  reduction(+ : numIn, numKept)
  for(std::size_t i = 0; i < elements.size(); i++) {
    MElement *ele = elements[i];
    if(!isElementVisible(ele) || ele->getDim() < 1) continue;
    const bool curved = isCurved(ele);
    int numRep = ele->getNumEdgesRep(curved);
    // the representation of a curved edge is subdivided, and does not map
    // one to one onto the topological edges: left to the coordinates
    if(numRep != ele->getNumEdges() || numRep > MAX_MASKED_EDGES) {
      mask[i] = EDGES_NOT_MASKED;
      continue;
    }
    // (the edges are hashed together, then looked up)
    unsigned int c = color(ele);
    std::uint64_t hash[MAX_MASKED_EDGES];
    for(int j = 0; j < numRep; j++) {
      MVertex *ev[2];
      ele->getEdgeCorners(j, ev);
      hash[j] = filter->hashOf(c, ev[0], ev[1]);
      filter->prefetch(hash[j]);
    }
    std::uint16_t m = curved ? EDGES_CURVED : 0;
    for(int j = 0; j < numRep; j++) {
      numIn += 2;
      if(filter->isDuplicate(hash[j])) continue;
      numKept += 2;
      m |= (std::uint16_t)(1 << j);
    }
    mask[i] = m;
  }
  VertexArray::statUniqueIn += numIn;
  VertexArray::statUniqueKept += numKept;
}

// The edges and the faces of the elements of an entity. vaL and vaT are where
// the lines and triangles go: the entity's own arrays, or the ones holding
// what the clipping planes add. The caller can keep the edges each element
// draws (newEdges): they are not looked for again while they are there.
template <class T>
static void addElementsInArrays(GEntity *e, VertexArray *vaL, VertexArray *vaT,
                                std::vector<T *> &elements, bool edges,
                                bool faces,
                                std::vector<std::uint16_t> *newEdges = nullptr)
{
  int nthreads = CTX::instance()->numThreadsFor(elements.size(), 1000);
  const double explode = CTX::instance()->mesh.explode;
  const elementColor color(e);

  // an edge shared by several elements is drawn once (the filter finds
  // nothing when the elements are exploded)
  const bool uniqueEdges = e->dim() > 1 && explode == 1. &&
                           CTX::instance()->mesh.drawUniqueEdges;
  UniqueElementFilter *filter =
    (uniqueEdges && edges) ? vaL->getUniqueFilter(nthreads > 1) : nullptr;
  std::vector<std::uint16_t> local;
  std::vector<std::uint16_t> &mask = newEdges ? *newEdges : local;
  if(filter && mask.size() != elements.size())
    findNewEdges(elements, filter, color, nthreads, mask);
  const bool masked = (filter && mask.size() == elements.size());

  arraysPerThread lines(vaL, edges, nthreads, 2, 6 * elements.size());
  arraysPerThread triangles(vaT, faces, nthreads, 3, 4 * elements.size());

#pragma omp parallel for schedule(static) num_threads(nthreads)
  for(std::size_t i = 0; i < elements.size(); i++) {
    // none of its edges is its own to draw (nothing of it is even read)
    if(masked && !faces && !(mask[i] & ~EDGES_CURVED)) continue;

    MElement *ele = elements[i];
    if(!isElementVisible(ele) || ele->getDim() < 1) continue;

    unsigned int c = color(ele);
    unsigned int col[4] = {c, c, c, c};
    // (what decides it is not cheap, and the mask has it)
    const bool known = masked && mask[i] != EDGES_NOT_MASKED;
    const bool curved = known ? (mask[i] & EDGES_CURVED) != 0 : isCurved(ele);
    SPoint3 pc(0., 0., 0.);
    if(explode != 1.) pc = ele->barycenter();

    if(edges) {
      // an edge that is not in a mask is told from the others by its
      // coordinates
      bool unique = uniqueEdges && !known;
      int numRep = ele->getNumEdgesRep(curved);
      for(int j = 0; j < numRep; j++)
        if(!known || (mask[i] & (1 << j)))
          addEdgeRep(e, lines.mine(), ele, curved, j, pc, col, unique);
    }
    if(faces) {
      int numRep = ele->getNumFacesRep(curved);
      for(int j = 0; j < numRep; j++)
        addFaceRep(e, triangles.mine(), ele, curved, j, pc, col);
    }
  }
}

// the faces of a skin, each drawn by what represents it in its element
static void addSkinInArray(GEntity *e, VertexArray *va, const meshSkin &skin)
{
  const elementColor color(e);
  const double explode = CTX::instance()->mesh.explode;
  MElement *last = nullptr;
  bool curved = false;
  int perFace = 0;
  unsigned int col[4];
  SPoint3 pc(0., 0., 0.);
  for(auto &f : skin.faces) {
    MElement *ele = f.first;
    if(ele != last) {
      last = ele;
      curved = isCurved(ele);
      perFace = repPerFace(ele, curved);
      col[0] = col[1] = col[2] = col[3] = color(ele);
      if(explode != 1.) pc = ele->barycenter();
    }
    for(int j = f.second * perFace; j < (f.second + 1) * perFace; j++)
      addFaceRep(e, va, ele, curved, j, pc, col);
  }
}

// the edges of the faces of a skin, each once
static void addSkinEdgesInArray(GEntity *e, VertexArray *va,
                                const meshSkin &skin)
{
  const double explode = CTX::instance()->mesh.explode;
  const elementColor color(e);
  UniqueElementFilter *filter =
    (CTX::instance()->mesh.drawUniqueEdges && explode == 1.) ?
      va->getUniqueFilter(false) : nullptr;
  MElement *last = nullptr;
  bool curved = false;
  int numEdges = 0, perEdge = 0;
  unsigned int c = 0;
  SPoint3 pc(0., 0., 0.);
  for(auto &f : skin.faces) {
    MElement *ele = f.first;
    if(ele != last) {
      last = ele;
      curved = isCurved(ele);
      numEdges = ele->getNumEdges();
      int numRep = ele->getNumEdgesRep(curved);
      // how many segments draw an edge (0: they do not map onto the edges,
      // which are then drawn straight)
      perEdge = (numEdges > 0 && numRep % numEdges == 0) ? numRep / numEdges : 0;
      c = color(ele);
      if(explode != 1.) pc = ele->barycenter();
    }
    MVertex *fv[4];
    int nc = ele->getFaceCorners(f.second, fv);
    unsigned int col[4] = {c, c, c, c};
    for(int j = 0; j < numEdges; j++) {
      // the edges of the element that join two corners of the face
      MVertex *ev[2];
      ele->getEdgeCorners(j, ev);
      int in = 0;
      for(int k = 0; k < nc; k++)
        if(fv[k] == ev[0] || fv[k] == ev[1]) in++;
      if(in != 2) continue;
      if(filter && filter->isDuplicate(filter->hashOf(c, ev[0], ev[1])))
        continue;
      for(int r = 0; r < perEdge; r++)
        addEdgeRep(e, va, ele, curved, j * perEdge + r, pc, col, false);
      if(!perEdge) { // straight from one end to the other
        double x[2] = {ev[0]->x(), ev[1]->x()}, y[2] = {ev[0]->y(), ev[1]->y()};
        double z[2] = {ev[0]->z(), ev[1]->z()};
        SVector3 n[2];
        explodeAbout(pc, explode, 2, x, y, z);
        va->add(x, y, z, n, col, false);
      }
    }
  }
}

// What is kept for a volume from one filling of its arrays to the next, as
// long as its mesh stays (CTX::meshChanged(), not the options that change the
// way it is drawn) along with the options choosing the elements: its skin,
// and the spheres around its elements, built when the planes first need them.
static std::vector<double> regionKey(GRegion *r)
{
  CTX *ctx = CTX::instance();
  std::vector<double> k = {
    (double)ctx->meshContentStamp,  (double)ctx->entityVisibilityStamp,
    (double)ctx->mesh.tetrahedra,   (double)ctx->mesh.hexahedra,
    (double)ctx->mesh.prisms,       (double)ctx->mesh.pyramids,
    (double)ctx->mesh.trihedra,     (double)ctx->mesh.polyhedra,
    ctx->mesh.qualitySup,           ctx->mesh.qualityInf,
    (double)ctx->mesh.qualityType,  ctx->mesh.radiusSup,
    ctx->mesh.radiusInf,            (double)r->getNumMeshElements()};
  return k;
}

struct regionSkin {
  std::vector<double> key;
  meshSkin skin;
};
static OwnerCache<regionSkin> _regionSkin;

// the edges each element draws, for each of the lists of elements of a volume
// (they also depend on the colours, which tell edges apart)
struct regionEdges {
  std::vector<double> key;
  std::vector<std::vector<std::uint16_t> > masks;
};
static OwnerCache<regionEdges> _regionEdges;

struct regionSpheres {
  std::vector<double> key;
  elementSpheres spheres;
};
static OwnerCache<regionSpheres> _regionSpheres;

class initMeshGEdge {
private:
  std::size_t _estimateNumLines(GEdge *e)
  {
    std::size_t num = 0;
    if(CTX::instance()->mesh.lines) {
      num += e->lines.size();
      if(areSomeElementsCurved(e->lines)) num *= 2;
    }
    return num + 100;
  }

public:
  void operator()(GEdge *e)
  {
    e->deleteVertexArrays();
    if(!e->getVisibility()) return;
    e->setOnlySomeElementsVisible(areOnlySomeElementsVisible(e->lines));

    if(CTX::instance()->mesh.lines) {
      e->va_lines = new VertexArray(2, _estimateNumLines(e));
      addElementsInArrays(e, e->va_lines, e->va_triangles, e->lines, CTX::instance()->mesh.lines, false);
      e->va_lines->finalize();
    }
  }
};

class initSmoothNormalsGFace {
public:
  void operator()(GFace *f)
  {
    addSmoothNormals(f, f->triangles);
    addSmoothNormals(f, f->quadrangles);
    addSmoothNormals(f, f->polygons);
  }
};

// The element lists of a surface or a volume, each passed to f when its own
// option shows it, always in the same order: what goes into an array in
// which order decides what is drawn over what, and what a pick returns.
template <class F> static void forShownFaceElements(GFace *f, F fun)
{
  CTX *c = CTX::instance();
  if(c->mesh.triangles) fun(f->triangles);
  if(c->mesh.quadrangles) fun(f->quadrangles);
  if(c->mesh.polygons) fun(f->polygons);
}

template <class F> static void forShownRegionElements(GRegion *r, F fun)
{
  CTX *c = CTX::instance();
  if(c->mesh.tetrahedra) fun(r->tetrahedra);
  if(c->mesh.hexahedra) fun(r->hexahedra);
  if(c->mesh.hexahedra)
    for(auto &t : r->thexahedra) fun(t.second);
  if(c->mesh.prisms) fun(r->prisms);
  if(c->mesh.pyramids) fun(r->pyramids);
  if(c->mesh.trihedra) fun(r->trihedra);
  if(c->mesh.polyhedra) fun(r->polyhedra);
}

class initMeshGFace {
private:
  bool _curved;
  std::size_t _estimateNumLines(GFace *f)
  {
    std::size_t num = 0;
    if(CTX::instance()->mesh.surfaceEdges) {
      num += (3 * f->triangles.size() + 4 * f->quadrangles.size() +
              4 * f->polygons.size()) /
             2;
      if(CTX::instance()->mesh.explode != 1.) num *= 2;
      if(_curved) num *= 2;
    }
    return num + 100;
  }
  std::size_t _estimateNumTriangles(GFace *f)
  {
    std::size_t num = 0;
    if(CTX::instance()->mesh.surfaceFaces) {
      num += (f->triangles.size() + 2 * f->quadrangles.size() +
              2 * f->polygons.size());
      if(_curved) num *= 4;
    }
    return num + 100;
  }

public:
  void operator()(GFace *f)
  {
    f->deleteVertexArrays();
    if(!f->getVisibility()) return;
    f->setOnlySomeElementsVisible(areOnlySomeElementsVisible(f->triangles) ||
                                  areOnlySomeElementsVisible(f->quadrangles) ||
                                  areOnlySomeElementsVisible(f->polygons));

    bool edg = CTX::instance()->mesh.surfaceEdges;
    bool fac = CTX::instance()->mesh.surfaceFaces;
    if(edg || fac) {
      _curved = (areSomeElementsCurved(f->triangles) ||
                 areSomeElementsCurved(f->quadrangles));
      f->va_lines = new VertexArray(2, edg ? _estimateNumLines(f) : 100);
      f->va_triangles =
        new VertexArray(3, fac ? _estimateNumTriangles(f) : 100);
      forShownFaceElements(f, [&](auto &els) {
        addElementsInArrays(f, f->va_lines, f->va_triangles, els, edg, fac);
      });
      f->va_lines->finalize();
      f->va_triangles->finalize();
    }
  }
};

// the skin of the partitions of a volume taken together (Mesh.DrawSkinOnly =
// 2), the faces between them left out, and the share of each partition
struct partitionsSkin {
  std::vector<double> key;
  std::map<GRegion *, meshSkin> skins;
};
static OwnerCache<partitionsSkin> _partitionsSkin; // (for their parent)

static const meshSkin &getPartitionsSkin(GRegion *r, GEntity *parent)
{
  partitionsSkin &kept = _partitionsSkin[parent];
  // (the partitions may change with the regions of the model)
  std::vector<double> key = regionKey(r);
  key.back() = r->model()->getNumRegions();
  if(kept.key != key) {
    double t1 = TimeOfDay();
    std::vector<MElement *> shown;
    std::unordered_map<MElement *, GRegion *> owner;
    for(auto it = r->model()->firstRegion(); it != r->model()->lastRegion();
        ++it) {
      GRegion *g = *it;
      if(g->getParentEntity() != parent) continue;
      forShownRegionElements(g, [&](auto &els) {
        for(auto e : els) {
          if(!isElementVisible(e) || e->getDim() != 3) continue;
          shown.push_back(e);
          owner[e] = g;
        }
      });
    }
    meshSkin all;
    findSkin(shown, all);
    kept.skins.clear();
    for(auto &f : all.faces) kept.skins[owner[f.first]].faces.push_back(f);
    for(auto e : all.whole) kept.skins[owner[e]].whole.push_back(e);
    kept.key = key;
    Msg::Debug("Found the skin of the partitions of volume %d in %g s",
               parent->tag(), TimeOfDay() - t1);
  }
  static const meshSkin none;
  auto it = kept.skins.find(r);
  return it == kept.skins.end() ? none : it->second;
}

// the skin of a volume, found from all its element types together and kept
static const meshSkin &getSkin(GRegion *r)
{
  GEntity *parent =
    (CTX::instance()->mesh.drawSkinOnly == 2) ? r->getParentEntity() : nullptr;
  if(parent) return getPartitionsSkin(r, parent);
  regionSkin &kept = _regionSkin[r];
  std::vector<double> key = regionKey(r);
  if(kept.key != key) {
    double t1 = TimeOfDay();
    std::vector<MElement *> shown;
    forShownRegionElements(r, [&](auto &els) {
      for(auto e : els)
        if(isElementVisible(e) && e->getDim() == 3) shown.push_back(e);
    });
    findSkin(shown, kept.skin);
    kept.key = key;
    Msg::Debug("Found the skin of volume %d in %g s", r->tag(),
               TimeOfDay() - t1);
  }
  return kept.skin;
}

class initMeshGRegion {
private:
  bool _curved;
  std::size_t _estimateNumLines(GRegion *r)
  {
    std::size_t num = 0;
    if(CTX::instance()->mesh.volumeEdges) {
      // suppose edge shared by 4 elements on averge (pessmistic)
      std::size_t numLP = 0;
      for(std::size_t i = 0; i < r->polyhedra.size(); i++)
        numLP += 2 * r->polyhedra[i]->getNumEdges();
      num += (12 * r->tetrahedra.size() +
              24 * (r->hexahedra.size() +
                    r->getNumMeshElementsByType(TYPE_THEX)) +
              18 * r->prisms.size() + 16 * r->pyramids.size() +
              10 * r->trihedra.size() + numLP) /
             4;
      if(CTX::instance()->mesh.explode != 1.) num *= 4;
      if(_curved) num *= 2;
    }
    return num + 100;
  }
  std::size_t _estimateNumTriangles(GRegion *r)
  {
    std::size_t num = 0;
    if(CTX::instance()->mesh.volumeFaces) {
      std::size_t numFP = 0;
      for(std::size_t i = 0; i < r->polyhedra.size(); i++)
        numFP += r->polyhedra[i]->getNumFaces();
      num += (4 * r->tetrahedra.size() +
              12 * (r->hexahedra.size() +
                    r->getNumMeshElementsByType(TYPE_THEX)) +
              8 * r->prisms.size() + 6 * r->pyramids.size() +
              4 * r->trihedra.size() + numFP) /
             2;
      if(CTX::instance()->mesh.explode != 1.) num *= 2;
      if(_curved) num *= 4;
    }
    return num + 100;
  }

public:
  std::size_t _estimateNumCaps(GRegion *r)
  {
    // the cut elements form a surface: about the 2/3 power of the elements
    std::size_t n = r->getNumMeshElements();
    return (int)(2. * pow((double)n, 2. / 3.)) + 100;
  }

  // the elements with their edges (the ones each element draws are kept from
  // one filling to the next), and with their faces if asked
  void addEdges(GRegion *r, bool edg, bool faces)
  {
    CTX *ctx = CTX::instance();
    regionEdges &kept = _regionEdges[r];
    std::vector<double> key = regionKey(r);
    key.push_back(ctx->mesh.colorCarousel);
    key.push_back(ctx->mesh.drawUniqueEdges);
    key.push_back(ctx->mesh.explode);
    key.push_back(ctx->entityColorsStamp);
    if(kept.key != key || !edg) kept.masks.clear();
    kept.key = key;
    std::size_t num = 0;
    forShownRegionElements(r, [&](auto &els) {
      if(kept.masks.size() <= num) kept.masks.resize(num + 1);
      addElementsInArrays(r, r->va_lines, r->va_triangles, els, edg, faces,
                          &kept.masks[num]);
      num++;
    });
  }

  void operator()(GRegion *r)
  {
    r->deleteVertexArrays();
    if(!r->getVisibility()) return;
    bool someTHex = false;
    for(auto &t : r->thexahedra)
      someTHex = someTHex || areOnlySomeElementsVisible(t.second);
    r->setOnlySomeElementsVisible(areOnlySomeElementsVisible(r->tetrahedra) ||
                                  areOnlySomeElementsVisible(r->hexahedra) ||
                                  areOnlySomeElementsVisible(r->prisms) ||
                                  areOnlySomeElementsVisible(r->pyramids) ||
                                  areOnlySomeElementsVisible(r->trihedra) ||
                                  areOnlySomeElementsVisible(r->polyhedra) ||
                                  someTHex);

    bool edg = CTX::instance()->mesh.volumeEdges;
    bool fac = CTX::instance()->mesh.volumeFaces;
    if(edg || fac) {
      _curved = (areSomeElementsCurved(r->tetrahedra) ||
                 areSomeElementsCurved(r->hexahedra) ||
                 areSomeElementsCurved(r->prisms) ||
                 areSomeElementsCurved(r->pyramids) ||
                 areSomeElementsCurved(r->trihedra));

      bool skinFaces = fac && removeInteriorFaces();
      bool skinEdges = edg && removeInteriorEdges();
      if(skinFaces || skinEdges) {
        // the skin, found from all the element types before any is drawn
        const meshSkin &found = getSkin(r);
        // (what comes from the skin is known: a few times its faces)
        std::size_t ns = found.faces.size();
        r->va_lines = new VertexArray(
          2, !edg ? 100 : skinEdges ? 2 * ns + 100 : _estimateNumLines(r));
        r->va_triangles = new VertexArray(
          3, !fac ? 100 : skinFaces ? 2 * ns + 100 : _estimateNumTriangles(r));
        // what is not taken from the skin is taken from all the elements
        if((edg && !skinEdges) || (fac && !skinFaces))
          addEdges(r, edg && !skinEdges, fac && !skinFaces);
        if(skinEdges) addSkinEdgesInArray(r, r->va_lines, found);
        if(skinFaces) addSkinInArray(r, r->va_triangles, found);
        // (not const: the elements are only read)
        std::vector<MElement *> whole(found.whole);
        addElementsInArrays(r, r->va_lines, r->va_triangles, whole,
                            skinEdges, skinFaces);
      }
      else {
        r->va_lines = new VertexArray(2, edg ? _estimateNumLines(r) : 100);
        r->va_triangles =
          new VertexArray(3, fac ? _estimateNumTriangles(r) : 100);
        addEdges(r, edg, fac);
      }
      r->va_lines->finalize();
      r->va_triangles->finalize();
    }
  }
};

// what each model's clip arrays were last built for: only what changes them
// without marking the mesh as changed (the planes and the clipping options);
// everything else changes the mesh (CTX::meshChanged()), and drawMesh()
// then invalidates them
static OwnerCache<std::vector<double> > _clipToken;

static std::vector<double> clipToken()
{
  CTX *ctx = CTX::instance();
  std::vector<double> t;
  ctx->addClipToKey(t, ctx->mesh.clip);
  return t;
}

void GModel::invalidateClipVertexArrays() { _clipToken.erase(this); }

// The elements of one entity that a plane cuts, drawn whole into its clip
// arrays
template <class T>
static void addCutElements(GEntity *e, std::vector<T *> &elements, bool edges,
                           bool faces)
{
  std::vector<T *> cut;
  gatherCutElements(elements, cut);
  if(cut.empty()) return;
  addElementsInArrays(e, e->va_clip_lines, e->va_clip_triangles, cut, edges,
                      faces);
}

// The spheres around the elements of a volume, numbered as
// forShownRegionElements() goes through them (none around the elements that
// are not drawn), if there are enough of them to be worth their memory
static const elementSpheres *getSpheres(GRegion *r)
{
  std::size_t num = 0;
  forShownRegionElements(r, [&](auto &els) { num += els.size(); });
  if(num < 50000) return nullptr;
  regionSpheres &kept = _regionSpheres[r];
  std::vector<double> key = regionKey(r);
  if(kept.key == key && kept.spheres.size() == num) return &kept.spheres;
  double t1 = TimeOfDay();
  kept.key = key;
  kept.spheres.assign(num);
  std::size_t first = 0;
  forShownRegionElements(r, [&](auto &els) {
    int nthreads = CTX::instance()->numThreadsFor(els.size(), 1000);
#pragma omp parallel for schedule(static) num_threads(nthreads)
    for(std::size_t i = 0; i < els.size(); i++) {
      MElement *ele = els[i];
      if(ele->getDim() != 3 || !isElementVisible(ele)) continue;
      kept.spheres.set(first + i, 3, (int)ele->getNumVertices(), nodesOf(ele));
    }
    first += els.size();
  });
  Msg::Debug("Bounded the elements of volume %d in %g s (%g MB)", r->tag(),
             TimeOfDay() - t1, kept.spheres.getMemoryInMB());
  return &kept.spheres;
}

// the elements of a volume that are drawn and that a plane may cut
// (the spheres are gone through by several threads, each with its share of
// the elements, put together in order)
static void gatherCloseElements(GRegion *r, const elementSpheres *spheres,
                                const activePlanes &planes,
                                std::vector<MElement *> &close)
{
  std::size_t first = 0;
  forShownRegionElements(r, [&](auto &els) {
    int nthreads = CTX::instance()->numThreadsFor(els.size(), 100000);
    std::vector<std::vector<MElement *> > found(nthreads);
#pragma omp parallel for schedule(static, 1) num_threads(nthreads)
    for(int t = 0; t < nthreads; t++) {
      std::size_t i0 = els.size() * t / nthreads;
      std::size_t i1 = els.size() * (t + 1) / nthreads;
      for(std::size_t i = i0; i < i1; i++) {
        if(spheres) {
          if(!spheres->drawn(first + i) ||
             planes.gap(spheres->sphere(first + i)) > 0.)
            continue;
        }
        else if(els[i]->getDim() != 3 || !isElementVisible(els[i]))
          continue;
        found[t].push_back(els[i]);
      }
    }
    for(int t = 0; t < nthreads; t++)
      close.insert(close.end(), found[t].begin(), found[t].end());
    first += els.size();
  });
}

void getElementsNearClipPlanes(GRegion *r, std::vector<MElement *> &elements)
{
  gatherCloseElements(r, getSpheres(r),
                      activePlanes(CTX::instance()->mesh.clip), elements);
}

// What the planes add to a volume: the section they cut, or the elements
// they cut drawn whole. Only the elements close enough to a plane are looked
// at, when there are spheres to tell.
static void fillCutRegion(GRegion *r, bool caps, std::size_t est)
{
  CTX *ctx = CTX::instance();
  const elementSpheres *spheres = getSpheres(r);
  activePlanes planes(ctx->mesh.clip);

  // the elements a plane may cut
  std::vector<MElement *> close;
  gatherCloseElements(r, spheres, planes, close);

  if(caps) {
    r->va_clip_triangles = new VertexArray(3, est);
    const elementColor color(r);
    for(auto ele : close) {
      unsigned int c = color(ele);
      unsigned int col[4] = {c, c, c, c};
      addCapInArray(r->va_clip_triangles, ele, col);
    }
    r->va_clip_triangles->finalize();
    return;
  }

  // whole element mode: the cut elements, drawn whole
  bool edg = ctx->mesh.volumeEdges, fac = ctx->mesh.volumeFaces;
  if(!edg && !fac) return;
  r->va_clip_lines = new VertexArray(2, edg ? 6 * est : 100);
  r->va_clip_triangles = new VertexArray(3, fac ? 4 * est : 100);
  std::vector<MElement *> cut;
  gatherCutElements(close, cut);
  bool skinFaces = fac && removeInteriorFaces();
  bool skinEdges = edg && removeInteriorEdges();
  if(skinFaces || skinEdges) {
    // Only the boundary of what is kept is drawn: a face between two kept
    // elements is interior, one facing a removed element is not. It is found
    // from the cut elements alone. A face two of them share is interior. The
    // element on the other side of any other face is not cut, so that it is
    // wholly kept or wholly removed, and the face tells which: removed if
    // the corners of the face are all beyond one of the planes. And there is
    // no element on the other side of a face of the skin of the volume.
    meshSkin skin, ofCut;
    findSkin(cut, skin);
    const meshSkin &whole = getSkin(r);
    std::vector<std::pair<MElement *, int> > outer;
    {
      std::set<MElement *> isCut(cut.begin(), cut.end());
      for(auto &f : whole.faces)
        if(isCut.count(f.first)) outer.push_back(f);
      std::sort(outer.begin(), outer.end());
    }
    bool onlyCut = ctx->clipOnlyDrawIntersectingVolume;
    for(auto &f : skin.faces) {
      bool drawn = onlyCut || std::binary_search(outer.begin(), outer.end(), f);
      if(!drawn) {
        MVertex *fv[4];
        int nc = f.first->getFaceCorners(f.second, fv);
        drawn = clipPlanes::removesAll(ctx->mesh.clip, nc, [&](int j, int k) {
          return k == 0 ? fv[j]->x() : k == 1 ? fv[j]->y() : fv[j]->z();
        });
      }
      if(drawn) ofCut.faces.push_back(f);
    }
    ofCut.whole = skin.whole;
    if((edg && !skinEdges) || (fac && !skinFaces))
      addElementsInArrays(r, r->va_clip_lines, r->va_clip_triangles, cut,
                          edg && !skinEdges, fac && !skinFaces);
    if(skinEdges) addSkinEdgesInArray(r, r->va_clip_lines, ofCut);
    if(skinFaces) addSkinInArray(r, r->va_clip_triangles, ofCut);
    addElementsInArrays(r, r->va_clip_lines, r->va_clip_triangles, ofCut.whole,
                        skinEdges, skinFaces);
  }
  else
    addElementsInArrays(r, r->va_clip_lines, r->va_clip_triangles, cut, edg,
                        fac);
  r->va_clip_lines->finalize();
  r->va_clip_triangles->finalize();
}

// What the planes cut out of a curve or a surface. There is no interior to
// hide here, so the elements go in as they are.
static void fillCutEntity(GEntity *e, bool edges, bool faces,
                          std::size_t est)
{
  e->va_clip_lines = new VertexArray(2, edges ? 6 * est : 100);
  e->va_clip_triangles = new VertexArray(3, faces ? 4 * est : 100);
  if(e->dim() == 1) {
    addCutElements(e, ((GEdge *)e)->lines, edges, false);
  }
  else if(e->dim() == 2) {
    GFace *f = (GFace *)e;
    forShownFaceElements(
      f, [&](auto &els) { addCutElements(e, els, edges, faces); });
  }
  e->va_clip_lines->finalize();
  e->va_clip_triangles->finalize();
}

bool GModel::fillClipVertexArrays()
{
  std::vector<double> tok = clipToken();
  std::vector<double> *found = _clipToken.find(this);
  if(found && *found == tok) return false;
  _clipToken[this] = tok;

  CTX *ctx = CTX::instance();
  // The caps are worth computing only where the mesh is drawn as a surface,
  // and only when the planes are applied by OpenGL: in whole element mode the
  // elements a plane cuts are removed entire and there is no hole to fill.
  bool caps = ctx->clipCapping && !ctx->clipWholeElements && ctx->mesh.clip &&
              (ctx->mesh.volumeFaces || ctx->mesh.surfaceFaces);
  bool whole = ctx->clipWholeElements && ctx->mesh.clip;
  double t1 = TimeOfDay();
  std::size_t n = 0;
  for(auto it = firstEdge(); it != lastEdge(); it++)
    (*it)->deleteClipVertexArrays();
  for(auto it = firstFace(); it != lastFace(); it++)
    (*it)->deleteClipVertexArrays();
  for(auto it = firstRegion(); it != lastRegion(); it++) {
    GRegion *r = *it;
    r->deleteClipVertexArrays();
    if(!r->getVisibility() || (!caps && !whole)) continue;
    // the cut elements form a surface: about the 2/3 power of the elements
    std::size_t ne = r->getNumMeshElements();
    std::size_t est = (std::size_t)(2. * pow((double)ne, 2. / 3.)) + 100;

    fillCutRegion(r, caps, est);
    if(r->va_clip_lines) n += r->va_clip_lines->getNumVertices();
    if(r->va_clip_triangles) n += r->va_clip_triangles->getNumVertices();
  }

  // curves and surfaces get their cut elements back too, unless only the
  // volume is clipped (they are then drawn whole with the planes off)
  if(whole && !ctx->clipOnlyVolume) {
    if(ctx->mesh.lines) {
      for(auto it = firstEdge(); it != lastEdge(); it++) {
        GEdge *e = *it;
        if(!e->getVisibility() || e->lines.empty()) continue;
        fillCutEntity(e, true, false,
                      (int)(2. * pow((double)e->lines.size(), 2. / 3.)) + 100);
        n += e->va_clip_lines->getNumVertices();
      }
    }
    bool edg = ctx->mesh.surfaceEdges, fac = ctx->mesh.surfaceFaces;
    if(edg || fac) {
      for(auto it = firstFace(); it != lastFace(); it++) {
        GFace *f = *it;
        if(!f->getVisibility() || !f->getNumMeshElements()) continue;
        std::size_t ne = f->getNumMeshElements();
        fillCutEntity(f, edg, fac,
                      (int)(2. * pow((double)ne, 2. / 3.)) + 100);
        n += f->va_clip_lines->getNumVertices() +
             f->va_clip_triangles->getNumVertices();
      }
    }
  }

  if(n)
    Msg::Debug("What the clipping planes add: %lu vertices in %g s",
               (unsigned long)n, TimeOfDay() - t1);
  return true;
}

bool GModel::fillVertexArrays()
{
  // the dimensions whose mesh changed since the arrays were filled; a model
  // hidden meanwhile is brought up to date when it is shown again
  CTX *ctx = CTX::instance();
  if(!getVisibility()) return false;
  // hidden entities get no arrays: showing one again (the API does not flag
  // the mesh as the visibility window does) needs them filled
  bool visibility = (ctx->entityVisibilityStamp != visibilityStampBuilt);
  visibilityStampBuilt = ctx->entityVisibilityStamp;
  bool changed[4];
  bool any = false;
  for(int d = 0; d < 4; d++) {
    changed[d] = visibility || (ctx->mesh.stamp[d] != meshStampBuilt[d]);
    if(changed[d]) any = true;
    meshStampBuilt[d] = ctx->mesh.stamp[d];
  }
  if(!any) return false;

  Msg::Debug("Mesh has changed: reinitializing vertex arrays");

  double tStart = TimeOfDay();
  int status = getMeshStatus();

  if(status >= 1 && changed[1])
    std::for_each(firstEdge(), lastEdge(), initMeshGEdge());

  if(status >= 2 && changed[2]) {
    if(normals) delete normals;
    normals = new smooth_normals(CTX::instance()->mesh.angleSmoothNormals);
    if(CTX::instance()->mesh.smoothNormals)
      std::for_each(firstFace(), lastFace(), initSmoothNormalsGFace());
    std::for_each(firstFace(), lastFace(), initMeshGFace());
  }

  if(status >= 3 && changed[3])
    std::for_each(firstRegion(), lastRegion(), initMeshGRegion());

  Msg::Debug("Vertex arrays built in %g s", TimeOfDay() - tStart);
  VertexArray::printStats();
  return true;
}
