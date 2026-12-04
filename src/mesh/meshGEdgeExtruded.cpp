// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <algorithm>
#include <set>
#include "GModel.h"
#include "MLine.h"
#include "ExtrudeParams.h"
#include "GmshMessage.h"

static void createElements(GEdge *ge)
{
  // create elements
  for(std::size_t i = 0; i < ge->mesh_vertices.size() + 1; i++) {
    MVertex *v0 = (i == 0) ? ge->getBeginVertex()->mesh_vertices[0] :
                             ge->mesh_vertices[i - 1];
    MVertex *v1 = (i == ge->mesh_vertices.size()) ?
                    ge->getEndVertex()->mesh_vertices[0] :
                    ge->mesh_vertices[i];
    MLine *newElem = new MLine(v0, v1);
    ge->lines.push_back(newElem);
  }
}

static void extrudeMesh(GVertex *from, GEdge *to)
{
  ExtrudeParams *ep = to->meshAttributes.extrude;

  MVertex *v = from->mesh_vertices[0];
  for(int j = 0; j < ep->mesh.NbLayer; j++) {
    for(int k = 0; k < ep->mesh.NbElmLayer[j]; k++) {
      double x = v->x(), y = v->y(), z = v->z();
      ep->Extrude(j, k + 1, x, y, z);
      if(j != ep->mesh.NbLayer - 1 || k != ep->mesh.NbElmLayer[j] - 1) {
        Range<double> r = to->parBounds(0);
        double t = r.low() + ep->u(j, k + 1) * (r.high() - r.low());
        // (a sweep need not follow the parametrization of the curve)
        if(ep->geo.Type == SWEEP) t = to->parFromPoint(SPoint3(x, y, z));
        MEdgeVertex *newv = new MEdgeVertex(x, y, z, to, t);
        to->mesh_vertices.push_back(newv);
      }
    }
  }
  // the nodes are stored from the begin point of the curve (it can be the end
  // of the extrusion, e.g. for automatic extrusions)
  if(to->getBeginVertex() != from && to->getEndVertex() == from)
    std::reverse(to->mesh_vertices.begin(), to->mesh_vertices.end());
  createElements(to);
}

// the nodes of a copy by a sweep, at points p, in the direction of curve to:
// the images of the ends of a closed curve are the same point, so the
// direction is given by the parameters of the nodes
static void addSweptCopy(GEdge *to, std::vector<SPoint3> &p)
{
  std::vector<double> u(p.size());
  for(std::size_t i = 0; i < p.size(); i++) u[i] = to->parFromPoint(p[i]);
  if(p.size() > 1 && u.front() > u.back()) {
    std::reverse(p.begin(), p.end());
    std::reverse(u.begin(), u.end());
  }
  for(std::size_t i = 0; i < p.size(); i++)
    to->mesh_vertices.push_back(
      new MEdgeVertex(p[i].x(), p[i].y(), p[i].z(), to, u[i]));
}

static void copyMesh(GEdge *from, GEdge *to)
{
  ExtrudeParams *ep = to->meshAttributes.extrude;

  int direction = (ep->geo.Source > 0) ? 1 : -1;
  if(ep->geo.Type == SWEEP && from->getBeginVertex() &&
     !from->getBeginVertex()->mesh_vertices.empty()) {
    // the copy goes the way the start of its source is taken to
    MVertex *v = from->getBeginVertex()->mesh_vertices[0];
    double x = v->x(), y = v->y(), z = v->z();
    ep->Extrude(ep->mesh.NbLayer - 1, ep->mesh.NbElmLayer[ep->mesh.NbLayer - 1],
                x, y, z);
    SPoint3 p(x, y, z);
    direction = (p.distance(to->getBeginVertex()->xyz()) <=
                 p.distance(to->getEndVertex()->xyz())) ?
                  1 :
                  -1;
  }

  Range<double> u_bounds = from->parBounds(0);
  double u_min = u_bounds.low();
  double u_max = u_bounds.high();

#if 0
  // old version, which directly uses nodes; this can lead to unexpected results
  // if the nodes in from->mesh_vertices.size() are not sorted, which can happen
  // e.g. if createTopology() has been called
  for(std::size_t i = 0; i < from->mesh_vertices.size(); i++) {
    int index = (direction < 0) ? (from->mesh_vertices.size() - 1 - i) : i;
    MVertex *v = from->mesh_vertices[index];
    double x = v->x(), y = v->y(), z = v->z();
    ep->Extrude(ep->mesh.NbLayer - 1, ep->mesh.NbElmLayer[ep->mesh.NbLayer - 1],
                x, y, z);
    double u;
    v->getParameter(0, u);
    double newu = (direction > 0) ? u : (u_max - u + u_min);
    MEdgeVertex *newv = new MEdgeVertex(x, y, z, to, newu);
    to->mesh_vertices.push_back(newv);
  }
#else
  // so it's better to go back to the elements, which are assumed to be stored
  // in the correct order
  std::vector<SPoint3> swept;
  for(int i = 0; i < (int)from->lines.size() - 1; i++) {
    int index = (direction < 0) ? (from->lines.size() - i - 2) : i;
    MVertex *v = from->lines[index]->getVertex(1);
    double x = v->x(), y = v->y(), z = v->z();
    ep->Extrude(ep->mesh.NbLayer - 1, ep->mesh.NbElmLayer[ep->mesh.NbLayer - 1],
                x, y, z);
    double u;
    v->getParameter(0, u);
    double newu = (direction > 0) ? u : (u_max - u + u_min);
    // (a sweep need not keep the parametrization of the curve)
    if(ep->geo.Type == SWEEP) {
      swept.push_back(SPoint3(x, y, z));
      continue;
    }
    MEdgeVertex *newv = new MEdgeVertex(x, y, z, to, newu);
    to->mesh_vertices.push_back(newv);
  }
  if(ep->geo.Type == SWEEP) addSweptCopy(to, swept);
#endif

  createElements(to);
}

// the copy of the mesh of a chain of curves (signed tags, in order): their
// nodes and the nodes of the points between them, in order
static void copyChainMesh(const std::vector<GEdge *> &chain,
                          const std::vector<int> &signs, GEdge *to)
{
  ExtrudeParams *ep = to->meshAttributes.extrude;
  std::vector<MVertex *> nodes;
  for(std::size_t c = 0; c < chain.size(); c++) {
    GEdge *e = chain[c];
    std::vector<MVertex *> n;
    for(int i = 0; i < (int)e->lines.size() - 1; i++)
      n.push_back(e->lines[i]->getVertex(1));
    if(signs[c] < 0) std::reverse(n.begin(), n.end());
    nodes.insert(nodes.end(), n.begin(), n.end());
    if(c + 1 < chain.size()) {
      GVertex *v = (signs[c] > 0) ? e->getEndVertex() : e->getBeginVertex();
      if(v && !v->mesh_vertices.empty()) nodes.push_back(v->mesh_vertices[0]);
    }
  }
  // the copy goes the way the start of the chain is taken to
  GVertex *start =
    (signs[0] > 0) ? chain[0]->getBeginVertex() : chain[0]->getEndVertex();
  if(start && !start->mesh_vertices.empty()) {
    MVertex *v = start->mesh_vertices[0];
    double x = v->x(), y = v->y(), z = v->z();
    ep->Extrude(ep->mesh.NbLayer - 1, ep->mesh.NbElmLayer[ep->mesh.NbLayer - 1],
                x, y, z);
    SPoint3 p(x, y, z);
    if(p.distance(to->getEndVertex()->xyz()) <
       p.distance(to->getBeginVertex()->xyz()))
      std::reverse(nodes.begin(), nodes.end());
  }
  std::vector<SPoint3> p;
  for(auto v : nodes) {
    double x = v->x(), y = v->y(), z = v->z();
    ep->Extrude(ep->mesh.NbLayer - 1, ep->mesh.NbElmLayer[ep->mesh.NbLayer - 1],
                x, y, z);
    p.push_back(SPoint3(x, y, z));
  }
  addSweptCopy(to, p);
  createElements(to);
}

bool extrudableMesh(GEntity *from)
{
  const char *what = (from->dim() == 1) ? "curve" : "surface";
  if(from->getNumMeshElements() &&
     from->getMeshElement(0)->getPolynomialOrder() > 1) {
    Msg::Error("Cannot extrude the high-order mesh of %s %d: make it first "
               "order before the extrusion (SetOrder 1), and set the order of "
               "the extruded mesh afterwards",
               what, from->tag());
    return false;
  }
  if(from->dim() == 1 && !from->getNumMeshElements() &&
     from->mesh_vertices.size()) {
    Msg::Error("Cannot extrude the mesh of curve %d: it has nodes but no "
               "elements (the mesh was saved without the elements of its "
               "curves, see Mesh.SaveAll)",
               from->tag());
    return false;
  }
  return true;
}

int MeshExtrudedCurve(GEdge *ge)
{
  ExtrudeParams *ep = ge->meshAttributes.extrude;

  if(!ep || !ep->mesh.ExtrudeMesh) return 0;

  if(!ge->getBeginVertex() || !ge->getEndVertex()) {
    Msg::Error("Cannot extrude curve %d with no begin or end point", ge->tag());
    return 0;
  }

  Msg::Info("Meshing curve %d (Extruded)", ge->tag());

  if(ep->geo.Mode == EXTRUDED_ENTITY) {
    // curve is extruded from a point
    GVertex *from = ge->model()->getVertexByTag(std::abs(ep->geo.Source));
    if(!from) {
      Msg::Error("Unknown source point %d for extrusion", ep->geo.Source);
      return 0;
    }
    extrudeMesh(from, ge);
  }
  else if(!ep->geo.chain.empty()) {
    // curve is a copy of a chain of curves
    std::vector<GEdge *> chain;
    std::vector<int> signs;
    for(auto t : ep->geo.chain) {
      GEdge *from = ge->model()->getEdgeByTag(std::abs(t));
      if(!from) {
        Msg::Error("Unknown source curve %d for extrusion", t);
        return 0;
      }
      if(from->geomType() != GEntity::DiscreteCurve &&
         from->meshStatistics.status != GEdge::DONE)
        return 1; // cannot mesh this curve yet: will do it later
      if(!extrudableMesh(from)) return 0;
      chain.push_back(from);
      signs.push_back(t > 0 ? 1 : -1);
    }
    copyChainMesh(chain, signs, ge);
  }
  else {
    GEdge *from = ge->model()->getEdgeByTag(std::abs(ep->geo.Source));
    // curve is a copy of another curve (the "top" of the extrusion)
    if(!from) {
      Msg::Error("Unknown source curve %d for extrusion", ep->geo.Source);
      return 0;
    }
    else if(from->geomType() != GEntity::DiscreteCurve &&
            from->meshStatistics.status != GEdge::DONE) {
      // cannot mesh this edge yet: will do it later
      return 1;
    }
    else if(!extrudableMesh(from)) {
      return 0;
    }
    else if(ge->getMeshMaster() != ge) {
      GEdge *gef = dynamic_cast<GEdge *>(ge->getMeshMaster());
      if(gef->meshStatistics.status != GEdge::DONE) {
        // there is a periodicity constraint, and the source has not been
        // meshed: will do it later
        return 1;
      }
    }

    copyMesh(from, ge);
    if(ge->getMeshMaster() == from) {
      // explicit periodic constraint, to store node correspondence
      ge->setMeshMaster(from, ge->affineTransform);
    }
  }

  ge->meshStatistics.status = GEdge::DONE;
  return 1;
}
