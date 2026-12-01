// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.
//
// Contributor(s):
//   Boris Martin

#ifndef OVERLAP_ENTITIES_H
#define OVERLAP_ENTITIES_H

#include "partitionVertex.h"
#include "partitionEdge.h"
#include "partitionFace.h"
#include "partitionRegion.h"
#include "SBoundingBox3d.h"

#include <unordered_map>
#include <unordered_set>

#include "EntityTraits.h"
#include "MElement.h"

/*
  Overlap entities
 */

class overlapFace : public discreteFace {
private:
  partitionFace *_covered = nullptr;
  int _partition;

public:
  overlapFace(GModel *model, partitionFace *covered, int partition)
    : discreteFace(model, model->getMaxElementaryNumber(2) + 1),
      _covered(covered), _partition(partition)
  {
  }

  virtual GeomType geomType() const override { return OverlapSurface; }
  int owningPartition() const { return _partition; }
  partitionFace *getCovered() const
  {
    if(!_covered) Msg::Error("No covered entity");
    return _covered;
  }

  virtual ~overlapFace() { deleteMesh(); }
  virtual void deleteMesh() override
  {
    // Do not free elements, they are owned by the partitioned entities
    this->triangles.clear();
    this->quadrangles.clear();
    this->polygons.clear();
  }
  // Never delete shared elements, whatever the caller asked for
  void removeElement(MElement *e, bool del = false) override
  {
    GFace::removeElement(e, false);
  }
  void removeElements(bool del = false) override
  {
    GFace::removeElements(false);
  }
  std::size_t removeElements(const std::function<bool(MElement *)> &pick,
                             bool del = false) override
  {
    return GFace::removeElements(pick, false);
  }
};

class overlapRegion : public discreteRegion {
private:
  partitionRegion *_covered = nullptr;
  int _partition;

public:
  overlapRegion(GModel *model, partitionRegion *covered, int partition)
    : discreteRegion(model, model->getMaxElementaryNumber(3) + 1),
      _covered(covered), _partition(partition)
  {
  }

  virtual GeomType geomType() const override { return OverlapVolume; }
  int owningPartition() const { return _partition; }
  partitionRegion *getCovered() const
  {
    if(!_covered) Msg::Error("No covered entity");
    return _covered;
  }

  virtual ~overlapRegion() { deleteMesh(); }
  virtual void deleteMesh() override
  {
    // Do not free elements, they are owned by the partitioned entities
    this->tetrahedra.clear();
    this->hexahedra.clear();
    this->prisms.clear();
    this->pyramids.clear();
    this->trihedra.clear();
    this->polyhedra.clear();
  }
  // Never delete shared elements, whatever the caller asked for
  void removeElement(MElement *e, bool del = false) override
  {
    GRegion::removeElement(e, false);
  }
  void removeElements(bool del = false) override
  {
    GRegion::removeElements(false);
  }
  std::size_t removeElements(const std::function<bool(MElement *)> &pick,
                             bool del = false) override
  {
    return GRegion::removeElements(pick, false);
  }
};

/**
 * Minor helpers
 */
// For all partitions (vector entry), collections of all entities-subset to save
// pairs.
template <int dim>
using OverlapCollection =
  std::vector<std::unordered_map<typename EntityTraits<dim>::PartitionEntity *,
                       std::unordered_set<MElement *, MElementPtrHash,
                                          MElementPtrEqual>,
                       GEntityPtrFullHash, GEntityPtrFullEqual>>;

// One partition's worth of overlap data: covered entity -> subset of its
// elements to save
template <int dim>
using CoveredElementsMap = typename OverlapCollection<dim>::value_type;

// Map from entity to the subset of its mesh vertices to save
using EntityToVerticesMap =
  std::unordered_map<GEntity *,
                     std::unordered_set<MVertex *, MVertexPtrHash,
                                        MVertexPtrEqual>,
                     GEntityPtrFullHash, GEntityPtrFullEqual>;

// For each partition, we keep a map from volume entity to face/edges with their
// parent element. Parent allows a reconstruction of a high-order boundary
// element.
template <int dim>
using OverlapBoundariesMesh = std::vector<std::unordered_map<
  typename EntityTraits<dim>::Entity *,
  std::unordered_map<typename EntityTraits<dim>::BoundaryMeshObject, MElement *,
                     typename EntityTraits<dim>::BoundaryMeshObjectHash,
                     typename EntityTraits<dim>::BoundaryMeshObjectEqual>,
  GEntityPtrFullHash, GEntityPtrFullEqual>>;

template <int dim>
using BoundaryToPartitionEntity =
  std::unordered_map<typename EntityTraits<dim>::BoundaryMeshObject,
                     typename EntityTraits<dim>::BoundaryEntity *,
                     typename EntityTraits<dim>::BoundaryMeshObjectHash,
                     typename EntityTraits<dim>::BoundaryMeshObjectEqual>;

inline std::vector<int> getEntityPartition(GEntity *entity,
                                           bool errorIfNotPartitioned = true)
{
  if(!entity) {
    Msg::Error("getEntityPartition: entity is null.");
    return {};
  }
  auto pv = dynamic_cast<partitionVertex *>(entity);
  if(pv) { return pv->getPartitions(); }
  auto pe = dynamic_cast<partitionEdge *>(entity);
  if(pe) { return pe->getPartitions(); }
  auto pf = dynamic_cast<partitionFace *>(entity);
  if(pf) { return pf->getPartitions(); }
  auto pr = dynamic_cast<partitionRegion *>(entity);
  if(pr) { return pr->getPartitions(); }
  if(errorIfNotPartitioned)
    Msg::Error("getEntityPartition: entity is not a partitioned entity.");
  return {};
}

#endif
