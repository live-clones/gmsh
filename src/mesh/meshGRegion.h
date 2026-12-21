// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef MESH_GREGION_H
#define MESH_GREGION_H

#include <list>
#include <vector>
#include <map>
#include <utility>
#include "MFace.h"

class GModel;
class GRegion;
class GFace;
class GEdge;
class GVertex;
class MVertex;
class MLine;
class MTriangle;

// Create the mesh of the region
class meshGRegion {
public:
  std::vector<GRegion *> &delaunay;
  meshGRegion(std::vector<GRegion *> &d) : delaunay(d) {}
  void operator()(GRegion *);
};

class meshGRegionExtruded {
public:
  void operator()(GRegion *);
};


// Optimize the mesh of the region using gmsh's algo
class optimizeMeshGRegion {
public:
  void operator()(GRegion *, bool always = false);
};

// Optimize the mesh of the region using netgen's algo
class optimizeMeshGRegionNetgen {
public:
  void operator()(GRegion *, bool always = false);
};

// destroy the mesh of the region
class deMeshGRegion {
public:
  void operator()(GRegion *);
};

void MeshDelaunayVolume(std::vector<GRegion *> &delaunay);

// Warn if the surface mesh bounding the volume is open, i.e. has edges in a
// single element, with the curves they are on: no tetrahedron can be told to
// be inside such a volume. Returns the number of such edges.
std::size_t warnIfBoundaryIsOpen(GRegion *gr);

// The boundary recovery works on a single region: this gives regions[0] the
// surfaces and embedded entities of the whole group of connected regions
// (compound surfaces replacing their members when they are not reclassified),
// and restores its own lists on destruction
class regionGroupBoundary {
private:
  GRegion *_gr;
  std::vector<GFace *> _faces;
  std::vector<GEdge *> _embEdges;
  std::vector<GVertex *> _embVertices;

public:
  std::vector<GFace *> allFaces;
  regionGroupBoundary(std::vector<GRegion *> &regions);
  ~regionGroupBoundary();
  GRegion *region() const { return _gr; }
};
bool CreateAnEmptyVolumeMesh(GRegion *gr);
int MeshTransfiniteVolume(GRegion *gr);

// automatic transfinite constraints on the 4-sided surfaces of the entities in
// dimTags (all the entities if it is empty) and on the 6-sided volumes all of
// whose surfaces get them
void MeshSetTransfiniteAutomatic(
  GModel *m, const std::vector<std::pair<int, int>> &dimTags,
  double cornerAngle = 2.35, bool recombine = true);
int SubdivideExtrudedMesh(GModel *m);
void carveHole(GRegion *gr, int num, double distance,
               std::vector<int> &surfaces);

typedef std::map<MFace, GFace *, MFaceLessThan> fs_cont;
typedef std::multimap<MVertex *, std::pair<MLine *, GEdge *> > es_cont;
GFace *findInFaceSearchStructure(MVertex *p1, MVertex *p2, MVertex *p3,
                                 const fs_cont &search);
GFace *findInFaceSearchStructure(const MFace &f, const fs_cont &search);
GEdge *findInEdgeSearchStructure(MVertex *p1, MVertex *p2,
                                 const es_cont &search);
// (duplicates, if given, receives the pairs of surfaces with a mesh element on
// the same nodes, e.g. the copies of a surface between two volumes that were
// not fragmented; the last surface is the one kept in search)
bool buildFaceSearchStructure(
  GModel *model, fs_cont &search, bool onlyTriangles = false,
  std::map<GFace *, GFace *> *duplicates = nullptr);
bool buildEdgeSearchStructure(GModel *model, es_cont &search);

// Orientation of the boundary mesh of a region: inward[gf] is 1 when the
// normals of the elements of surface gf (as their nodes order them) point into
// gr, -1 when they point out of it. The surfaces of each closed shell of the
// boundary are oriented consistently through their shared edges, and the shell
// enclosing the largest volume is the outer one. Returns false when the
// boundary cannot be oriented (inconsistent or non-manifold meshes)
bool orientRegionBoundary(GRegion *gr, std::map<GFace *, int> &inward);

// hybrid mesh recovery structure
class splitQuadRecovery {
private:
  std::map<MFace, MVertex *, MFaceLessThan> _quad;
  std::map<MFace, GFace *, MFaceLessThan> _tri;
  std::map<GFace *, int> _inward;
  bool _pyramids;

public:
  splitQuadRecovery(bool pyramids = true) : _pyramids(pyramids) {}
  void add(const MFace &f, MVertex *v, GFace *gf);
  std::map<MFace, GFace *, MFaceLessThan> &getTri() { return _tri; }
  std::map<MFace, MVertex *, MFaceLessThan> &getQuad() { return _quad; }
  // builds the pyramids on the split quadrangles of the given volumes, meshed
  // by Delaunay
  int buildPyramids(const std::vector<GRegion *> &regions);
  bool doWeCreatePyramids() const { return _pyramids; }
  // orients the boundary of a volume, to push the apices of its pyramids into
  // it (see orientRegionBoundary()); to be called for each volume of a group
  void orientPyramids(GRegion *gr);
  // 1 when the normals of the quadrangles of gf point into the volume, -1 when
  // they point out of it (unknown without orientation)
  int inward(GFace *gf, int unknown) const
  {
    auto it = _inward.find(gf);
    return it == _inward.end() ? unknown : it->second;
  }
};

// the apex of the pyramid on quadrangle mf, pushed into the volume (inward: see
// splitQuadRecovery::inward())
SPoint3 pyramidApex(const MFace &mf, int inward);

// adapt the mesh of a region
class adaptMeshGRegion {
public:
  void operator()(GRegion *);
};

#endif
