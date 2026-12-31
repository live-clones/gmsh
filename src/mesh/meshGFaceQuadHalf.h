// Gmsh - Copyright (C) 1997-2027 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef MESH_GFACE_QUAD_HALF_H
#define MESH_GFACE_QUAD_HALF_H

#include <map>
#include <vector>
#include "MEdge.h"

class GFace;
class GEdge;
class MVertex;
class MLine;
class SPoint2;

// For full-quad recombination: coarsen the 1D mesh of the boundary of a face
// by removing one node out of two (remembering the removed middle nodes),
// mesh and recombine on that half mesh, then subdivide the quadrangles and
// restore the original 1D mesh. The constructor performs the coarsening (and
// does nothing at all if the settings do not call for it); recombine() does
// the recombination of the mesh made on the half mesh, subdivide() the
// subdivision and the restoration. Between the two and after them the surface
// has a valid mesh, which can be optimized. The surfaces sharing a curve
// cannot be meshed at the same time.
class quadMeshRemoveHalfOfOneDMesh {
private:
  GFace *_gf;
  bool _plain; // a curve cannot be halved: plain recombination
  std::map<GEdge *, std::vector<MLine *>> _backup;
  std::map<GEdge *, std::vector<MVertex *>> _backupv;
  std::map<MEdge, MVertex *, MEdgeLessThan> _middle;
  // the positions of the middle nodes on their curves (shared with the other
  // surfaces of the curves): put back when the curves are restored
  std::vector<std::pair<MVertex *, SPoint3>> _positions;
  MVertex *_newVertex(double x, double y, double z, const SPoint2 &uv);
  void _updateCurves();
  void _subdivide();
  void _restore();

public:
  quadMeshRemoveHalfOfOneDMesh(GFace *gf, bool periodic);
  // is the surface meshed on the half mesh?
  bool active() const { return !_backup.empty(); }
  void recombine();
  void subdivide();
};

#endif
