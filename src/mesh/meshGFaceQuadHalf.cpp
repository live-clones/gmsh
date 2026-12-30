// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <algorithm>
#include "GModel.h"
#include "GFace.h"
#include "GEdge.h"
#include "MVertex.h"
#include "MLine.h"
#include "MTriangle.h"
#include "MQuadrangle.h"
#include "Context.h"
#include "meshGFace.h"
#include "meshGFaceQuadHalf.h"
#include "meshGFaceOptimize.h"

// A node of the subdivision, at the given point (the middle of an edge or of
// an element). On a plane it is where it should be, with the given parameters;
// on a curved surface it is projected: the average of the parameters of the
// nodes around it is not a parameter of that point, and is far from it when
// the nodes are on both sides of the seam of a periodic surface.
MVertex *quadMeshRemoveHalfOfOneDMesh::_newVertex(double x, double y, double z,
                                                 const SPoint2 &uv)
{
  if(_gf->geomType() != GEntity::Plane) {
    double guess[2] = {uv.x(), uv.y()};
    GPoint gp = _gf->closestPoint(SPoint3(x, y, z), guess);
    if(gp.succeeded())
      return new MFaceVertex(gp.x(), gp.y(), gp.z(), _gf, gp.u(), gp.v());
  }
  return new MFaceVertex(x, y, z, _gf, uv.x(), uv.y());
}

// The mesher splits the lines of the curves whose edges it cannot recover: on
// these curves the original 1D mesh is replaced by the split half mesh, with a
// node in the middle of each line
void quadMeshRemoveHalfOfOneDMesh::_updateCurves()
{
  for(auto &b : _backup) {
    GEdge *ge = b.first;
    bool split = false;
    for(MLine *l : ge->lines) {
      MEdge e = l->getEdge(0);
      if(_middle.count(e)) continue;
      _middle[e] = midNode(ge, l->getVertex(0), l->getVertex(1));
      split = true;
    }
    if(!split) continue;
    for(MLine *l : b.second) delete l;
    b.second.clear();
    std::vector<MVertex *> &nodes = _backupv[ge];
    nodes.clear();
    for(MLine *l : ge->lines) {
      MVertex *v = _middle[l->getEdge(0)];
      if(!nodes.empty()) nodes.push_back(l->getVertex(0));
      nodes.push_back(v);
      b.second.push_back(new MLine(l->getVertex(0), v));
      b.second.push_back(new MLine(v, l->getVertex(1)));
    }
  }
}

void quadMeshRemoveHalfOfOneDMesh::_subdivide()
{
  std::vector<MQuadrangle *> qnew;
  std::map<MEdge, MVertex *, MEdgeLessThan> eds;
  for(std::size_t i = 0; i < _gf->triangles.size(); i++) {
    MVertex *v[3];
    SPoint2 m[3];
    for(int j = 0; j < 3; j++) {
      MEdge E = _gf->triangles[i]->getEdge(j);
      SPoint2 p1, p2;
      reparamMeshEdgeOnFace(E.getVertex(0), E.getVertex(1), _gf, p1, p2);
      auto it = _middle.find(E);
      auto it2 = eds.find(E);
      m[j] = p1;
      if(it == _middle.end() && it2 == eds.end()) {
        double XX = 0.5 * (E.getVertex(0)->x() + E.getVertex(1)->x());
        double YY = 0.5 * (E.getVertex(0)->y() + E.getVertex(1)->y());
        double ZZ = 0.5 * (E.getVertex(0)->z() + E.getVertex(1)->z());
        v[j] = _newVertex(XX, YY, ZZ, (p1 + p2) * 0.5);
        _gf->mesh_vertices.push_back(v[j]);
        eds[E] = v[j];
      }
      else if(it == _middle.end()) {
        v[j] = it2->second;
      }
      else {
        v[j] = it->second;
        v[j]->onWhat()->mesh_vertices.push_back(v[j]);
        if(!CTX::instance()->mesh.secondOrderLinear) {
          // re-push middle vertex on the curve (this can of course lead to an
          // invalid mesh)
          double u = 0.;
          if(v[j]->getParameter(0, u) && v[j]->onWhat()->dim() == 1) {
            GEdge *ge = static_cast<GEdge *>(v[j]->onWhat());
            GPoint p = ge->point(u);
            v[j]->x() = p.x();
            v[j]->y() = p.y();
            v[j]->z() = p.z();
          }
        }
      }
    }
    double XX = (v[0]->x() + v[1]->x() + v[2]->x()) * (1. / 3.);
    double YY = (v[0]->y() + v[1]->y() + v[2]->y()) * (1. / 3.);
    double ZZ = (v[0]->z() + v[1]->z() + v[2]->z()) * (1. / 3.);
    MVertex *vmid = _newVertex(XX, YY, ZZ, (m[0] + m[1] + m[2]) * (1. / 3.));
    _gf->mesh_vertices.push_back(vmid);
    qnew.push_back(
      new MQuadrangle(_gf->triangles[i]->getVertex(0), v[0], vmid, v[2]));
    qnew.push_back(
      new MQuadrangle(_gf->triangles[i]->getVertex(1), v[1], vmid, v[0]));
    qnew.push_back(
      new MQuadrangle(_gf->triangles[i]->getVertex(2), v[2], vmid, v[1]));
    delete _gf->triangles[i];
  }
  _gf->triangles.clear();
  for(std::size_t i = 0; i < _gf->quadrangles.size(); i++) {
    MVertex *v[4];
    SPoint2 m[4];
    for(int j = 0; j < 4; j++) {
      MEdge E = _gf->quadrangles[i]->getEdge(j);
      SPoint2 p1, p2;
      reparamMeshEdgeOnFace(E.getVertex(0), E.getVertex(1), _gf, p1, p2);
      auto it = _middle.find(E);
      auto it2 = eds.find(E);
      m[j] = p1;
      if(it == _middle.end() && it2 == eds.end()) {
        double XX = 0.5 * (E.getVertex(0)->x() + E.getVertex(1)->x());
        double YY = 0.5 * (E.getVertex(0)->y() + E.getVertex(1)->y());
        double ZZ = 0.5 * (E.getVertex(0)->z() + E.getVertex(1)->z());
        v[j] = _newVertex(XX, YY, ZZ, (p1 + p2) * 0.5);
        _gf->mesh_vertices.push_back(v[j]);
        eds[E] = v[j];
      }
      else if(it == _middle.end()) {
        v[j] = it2->second;
      }
      else {
        v[j] = it->second;
        v[j]->onWhat()->mesh_vertices.push_back(v[j]);
        if(!CTX::instance()->mesh.secondOrderLinear) {
          // re-push middle vertex on the curve (this can of course lead to an
          // invalid mesh)
          double u = 0.;
          if(v[j]->getParameter(0, u) && v[j]->onWhat()->dim() == 1) {
            GEdge *ge = static_cast<GEdge *>(v[j]->onWhat());
            GPoint p = ge->point(u);
            v[j]->x() = p.x();
            v[j]->y() = p.y();
            v[j]->z() = p.z();
          }
        }
      }
    }
    double XX = 0.25 * (v[0]->x() + v[1]->x() + v[2]->x() + v[3]->x());
    double YY = 0.25 * (v[0]->y() + v[1]->y() + v[2]->y() + v[3]->y());
    double ZZ = 0.25 * (v[0]->z() + v[1]->z() + v[2]->z() + v[3]->z());
    MVertex *vmid = _newVertex(XX, YY, ZZ, (m[0] + m[1] + m[2] + m[3]) * 0.25);
    _gf->mesh_vertices.push_back(vmid);
    qnew.push_back(
      new MQuadrangle(_gf->quadrangles[i]->getVertex(0), v[0], vmid, v[3]));
    qnew.push_back(
      new MQuadrangle(_gf->quadrangles[i]->getVertex(1), v[1], vmid, v[0]));
    qnew.push_back(
      new MQuadrangle(_gf->quadrangles[i]->getVertex(2), v[2], vmid, v[1]));
    qnew.push_back(
      new MQuadrangle(_gf->quadrangles[i]->getVertex(3), v[3], vmid, v[2]));
    delete _gf->quadrangles[i];
  }
  _gf->quadrangles = qnew;
}

void quadMeshRemoveHalfOfOneDMesh::_restore()
{
  for(auto &b : _backup) {
    GEdge *ge = b.first;
    for(MLine *l : ge->lines) delete l;
    ge->lines = b.second;
    ge->mesh_vertices = _backupv[ge];
  }
  for(auto &p : _positions) {
    p.first->x() = p.second.x();
    p.first->y() = p.second.y();
    p.first->z() = p.second.z();
  }
  _positions.clear();
}

// remove one point every two and remember middle points
quadMeshRemoveHalfOfOneDMesh::quadMeshRemoveHalfOfOneDMesh(GFace *gf,
                                                           bool periodic)
  : _gf(gf), _plain(false)
{
  // only do it if a full recombination has to (and can) be done
  if(!CTX::instance()->mesh.recombineAll && !gf->meshAttributes.recombine)
    return;
  if(CTX::instance()->mesh.algoRecombine < 2 ||
     CTX::instance()->mesh.algoRecombine == 4)
    return;

  if(gf->compound.size()) return;
  // (each curve once: a seam is twice in the boundary of a periodic surface)
  std::vector<GEdge *> edges;
  for(GEdge *ge : gf->embeddedEdges())
    if(std::find(edges.begin(), edges.end(), ge) == edges.end())
      edges.push_back(ge);
  for(GEdge *ge : gf->edges())
    if(std::find(edges.begin(), edges.end(), ge) == edges.end())
      edges.push_back(ge);
  // every curve must have an even number of elements (the unconstrained ones
  // were meshed so): otherwise the surface is recombined as it is, without
  // subdivision
  for(GEdge *ge : edges) {
    if(ge->isMeshDegenerated() || ge->lines.size() % 2 == 0) continue;
    Msg::Warning("Surface %d cannot be recombined into quadrangles only: "
                 "curve %d has an odd number of elements (%lu)",
                 gf->tag(), ge->tag(), ge->lines.size());
    _plain = true;
    return;
  }
  auto ite = edges.begin();
  while(ite != edges.end()) {
    if(!(*ite)->isMeshDegenerated()) {
      std::vector<MLine *> temp;
      _backupv[*ite] = (*ite)->mesh_vertices;
      (*ite)->mesh_vertices.clear();
      for(std::size_t i = 0; i < (*ite)->lines.size(); i += 2) {
        if(i + 1 >= (*ite)->lines.size()) {
          Msg::Error("1D mesh of MEdge %d cannot be divided by 2 --  %lu lines",
                     (*ite)->tag(), (*ite)->lines.size());
          break;
        }
        MVertex *v1 = (*ite)->lines[i]->getVertex(0);
        MVertex *v2 = (*ite)->lines[i]->getVertex(1);
        MVertex *v3 = (*ite)->lines[i + 1]->getVertex(1);
        _positions.push_back(std::make_pair(v2, v2->point()));
        v2->x() = 0.5 * (v1->x() + v3->x());
        v2->y() = 0.5 * (v1->y() + v3->y());
        v2->z() = 0.5 * (v1->z() + v3->z());
        temp.push_back(new MLine(v1, v3));
        if(v1->onWhat() == *ite &&
           std::find((*ite)->mesh_vertices.begin(), (*ite)->mesh_vertices.end(),
                     v1) == (*ite)->mesh_vertices.end()) {
          (*ite)->mesh_vertices.push_back(v1);
        }
        _middle[MEdge(v1, v3)] = v2;
      }
      _backup[*ite] = (*ite)->lines;
      (*ite)->lines = temp;
    }
    ++ite;
  }
  // the surface is meshed at twice the size (on the surface, not through
  // the global factor, which the other surfaces read)
  _gf->meshAttributes.meshSizeFactor *= 2.;
}

void quadMeshRemoveHalfOfOneDMesh::recombine()
{
  bool blossom = (CTX::instance()->mesh.algoRecombine == 3);
  int topo = CTX::instance()->mesh.recombineOptimizeTopology;
  int repos = CTX::instance()->mesh.recombineNodeRepositioning;
  if(_plain) {
    recombineIntoQuads(_gf, blossom, topo, repos,
                       CTX::instance()->mesh.recombineMinimumQuality);
    computeElementShapes(_gf, _gf->meshStatistics.worst_element_shape,
                         _gf->meshStatistics.average_element_shape,
                         _gf->meshStatistics.best_element_shape,
                         _gf->meshStatistics.nbTriangle,
                         _gf->meshStatistics.nbGoodQuality);
    return;
  }
  if(!active()) return;
  _gf->meshAttributes.meshSizeFactor /= 2.;
  // (Blossom pairs all the triangles: the triangles left by the simple
  // algorithm are subdivided as well)
  if(blossom && _gf->triangles.size() % 2) {
    Msg::Info("Odd number of triangles (%lu) on the half mesh of surface %d: "
              "using the simple recombination",
              _gf->triangles.size(), _gf->tag());
    blossom = false;
  }
  recombineIntoQuads(_gf, blossom, topo, repos, 0.1);
}

void quadMeshRemoveHalfOfOneDMesh::subdivide()
{
  if(!active()) return;
  bool blossom = (CTX::instance()->mesh.algoRecombine == 3);
  int topo = CTX::instance()->mesh.recombineOptimizeTopology;
  int repos = CTX::instance()->mesh.recombineNodeRepositioning;
  _updateCurves();
  _subdivide();
  _restore();
  _backup.clear();
  // (no quadrangle is split back into triangles here: the bad ones go to the
  // quad optimizer first, see meshGFace)
  recombineIntoQuads(_gf, blossom, topo, repos, 0.);
  computeElementShapes(_gf, _gf->meshStatistics.worst_element_shape,
                       _gf->meshStatistics.average_element_shape,
                       _gf->meshStatistics.best_element_shape,
                       _gf->meshStatistics.nbTriangle,
                       _gf->meshStatistics.nbGoodQuality);
}
