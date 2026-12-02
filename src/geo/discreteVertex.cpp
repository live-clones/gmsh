// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <vector>
#include "GmshConfig.h"
#include "GmshMessage.h"
#include "discreteVertex.h"
#include "discreteEdge.h"
#include "MPoint.h"
#include "GModelIO_GEO.h"
#include "Geo.h"
#include "GmshDefines.h"
#include "Context.h"

discreteVertex::discreteVertex(GModel *m, int num, double x, double y, double z,
                               bool geo)
  : GVertex(m, num), _hasPosition(true), _position{x, y, z}
{
  if(!geo) return;
  Vertex *v = CreateVertex(num, x, y, z, 0, 0);
  Tree_Add(m->getGEOInternals()->Points, &v);
}

discreteVertex::discreteVertex(GModel *m)
  : GVertex(m, 0), _hasPosition(false), _position{0., 0., 0.}
{
  // used for temporary discrete vertices, that should not lead to the creation
  // of the corresponding entity in GEO internals
}

discreteVertex::~discreteVertex() {}

// the point of the GEO internals with the tag of the vertex, looked up each
// time: the internals can be deleted and created again from the model (see
// GModel::exportDiscreteGEOInternals), which frees their points
Vertex *discreteVertex::_geoPoint() const
{
  GEO_Internals *internals = model()->getGEOInternals();
  if(!internals || !internals->Points) return nullptr;
  Vertex C, *pc = &C;
  pc->Num = tag();
  if(Tree_Query(internals->Points, &pc)) return pc;
  return nullptr;
}

GPoint discreteVertex::point() const { return GPoint(x(), y(), z(), this); }

void discreteVertex::setPosition(GPoint &p)
{
  CTX::instance()->geomChanged();
  Vertex *v = _geoPoint();
  if(v) {
    v->Pos.X = p.x();
    v->Pos.Y = p.y();
    v->Pos.Z = p.z();
  }
  _hasPosition = true;
  _position[0] = p.x();
  _position[1] = p.y();
  _position[2] = p.z();
  if(mesh_vertices.size()) {
    mesh_vertices[0]->x() = p.x();
    mesh_vertices[0]->y() = p.y();
    mesh_vertices[0]->z() = p.z();
  }
}

double discreteVertex::_coordinate(int i) const
{
  if(mesh_vertices.size()) return mesh_vertices[0]->point()[i];
  Vertex *v = _geoPoint();
  if(v) return i == 0 ? v->Pos.X : (i == 1 ? v->Pos.Y : v->Pos.Z);
  if(_hasPosition) return _position[i];
  Msg::Warning("No coordinate in discrete point %d", tag());
  return 0.;
}

double discreteVertex::x() const { return _coordinate(0); }

double discreteVertex::y() const { return _coordinate(1); }

double discreteVertex::z() const { return _coordinate(2); }

SPoint2 discreteVertex::reparamOnFace(const GFace *gf, int dir) const
{
  const std::vector<GEdge *> &l = gf->edges();
  GEdge *edge = nullptr;
  for(GEdge *ge : l_edges) {
    if(std::find(l.begin(), l.end(), ge) == l.end()) continue;
    // (a discrete curve without parameters on the surface, e.g. of a merged
    // mesh, has no geometry to compute them from)
    discreteEdge *de = dynamic_cast<discreteEdge *>(ge);
    if(de && !de->hasReparamOnFace(gf)) continue;
    if(!edge || ge->isSeam(gf)) edge = ge;
  }
  if(edge) {
    const Range<double> range = edge->parBounds(0);
    if(edge->getBeginVertex() == this)
      return edge->reparamOnFace(gf, range.low(), dir);
    if(edge->getEndVertex() == this)
      return edge->reparamOnFace(gf, range.high(), dir);
  }
  return GVertex::reparamOnFace(gf, dir);
}
