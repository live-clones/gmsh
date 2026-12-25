// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.
//
// Contributor(s):
//   Boris Martin

#include "Overlap.h"
#include "OverlapManager.h"
#include <unordered_map>
#include <unordered_set>
#include "MElement.h"
#include "MLine.h"
#include "MTriangle.h"
#include "MQuadrangle.h"
#include "MFace.h"
#include "GModel.h"
#include "Context.h"

#include <OS.h> // Timing

// Small util. Convert to partitionFace or partitionRegion semi-statically
template <int dim>
static typename EntityTraits<dim>::PartitionEntity *
castToPartitionEntity(GEntity *e)
{
  static_assert(dim == 2 || dim == 3, "Only dim=2 and dim=3 are supported.");
  return dynamic_cast<typename EntityTraits<dim>::PartitionEntity *>(e);
}

template <int dim> OverlapCollection<dim> quickOverlap(GModel *const model)
{
  static_assert(dim == 2 || dim == 3, "Only dim=2 and dim=3 are supported.");
  size_t numParts =
    model->getNumPartitions(); // Ensure the model is partitioned
  if(numParts == 0) {
    Msg::Error("Model is not partitioned. Cannot compute quick overlap.");
    return {};
  }

  double time0 = Cpu();

  std::map<MVertex *, std::set<int>> vertexToPartitions;

  // Function that takes a partitioned entity and fills the dictionary for
  // all used (not owned!) vertices
  auto updateVertexToPartition = [&vertexToPartitions](GEntity *ge) {
    auto partsToAdd = getEntityPartition(ge, false);
    if(partsToAdd.empty()) return;
    for(size_t ie = 0; ie < ge->getNumMeshElements(); ++ie) {
      MElement *element = ge->getMeshElement(ie);
      for(size_t iv = 0; iv < element->getNumVertices(); ++iv) {
        MVertex *v = element->getVertex(iv);
        auto &parts = vertexToPartitions[v];
        parts.insert(partsToAdd.begin(), partsToAdd.end());
      }
    }
  };

  // For each partition and each partitioned entity, we keep a dict mapping a
  // partitioned entity to the elements of its overlaps. These elements are not
  // separated by origin
  OverlapCollection<dim> overlap(numParts);

  auto handleEntity = [&overlap, &vertexToPartitions](GEntity *entity) {
    auto partitionEntity = castToPartitionEntity<dim>(entity);
    if(!partitionEntity || partitionEntity->getPartitions().size() != 1) return;

    int partition = partitionEntity->getPartitions()[0];

    for(size_t e = 0; e < partitionEntity->getNumMeshElements(); ++e) {
      MElement *element = partitionEntity->getMeshElement(e);
      for(size_t v = 0; v < element->getNumVertices(); ++v) {
        if(element->getVertex(v)->onWhat()->dim() == dim)
          continue; // Non-Boundary vertex, skip it
        // It is critical in some cases to check we use partitions of the
        // vertex and not the partitions of its entities (Particular case when a
        // vertex is on partitions that do not use the interface on which it
        // lies, if the BREP isn't perfect)
        auto it = vertexToPartitions.find(element->getVertex(v));
        if(it == vertexToPartitions.end()) continue;
        const auto &parts = it->second;
        // If this element has a vertex used by other partitions, it is part of
        // their overlap
        for(int part : parts) {
          if(part != partition) {
            overlap[part - 1][partitionEntity].insert(element);
          }
        }
      }
    }
  };

  if constexpr(dim == 2) {
    for(auto &&face : model->getFaces()) { updateVertexToPartition(face); }
    for(auto &&face : model->getFaces()) { handleEntity(face); }
  }
  else if constexpr(dim == 3) {
    for(auto &&region : model->getRegions()) {
      updateVertexToPartition(region);
    }
    for(auto &&region : model->getRegions()) { handleEntity(region); }
  }

  double time1 = Cpu();
  Msg::Info("Quick overlap computed in %g s. (CPU time)", time1 - time0);

  return overlap;
}

template OverlapCollection<2> quickOverlap<2>(GModel *const model);
template OverlapCollection<3> quickOverlap<3>(GModel *const model);

template <int dim>
void extendOverlapCollection(GModel *const model,
                             OverlapCollection<dim> &overlaps)
{
  static_assert(dim == 2 || dim == 3, "Only dim=2 and dim=3 are supported.");
  if(overlaps.size() != model->getNumPartitions()) {
    Msg::Error(
      "Number of partitions in overlaps does not match model partitions.");
  }

  std::unordered_multimap<MVertex *, int> vertexToOverlaps; // 0-based index

  // Build vertex to partitions map:
  // We must know in which overlaps a vertex lie
  for(size_t i = 0; i < overlaps.size(); ++i) {
    for(const auto &[_, elements] : overlaps[i]) {
      for(MElement *element : elements) {
        for(size_t v = 0; v < element->getNumVertices(); ++v) {
          MVertex *vertex = element->getVertex(v);
          // Store the vertex and the partition index, 0-based
          vertexToOverlaps.insert({vertex, static_cast<int>(i)});
        }
      }
    }
  }

  // We will loop over all elements of the dimension. If it shares a vertex with
  // one already in the overlap, we add it.
  auto addElements = [&](typename EntityTraits<dim>::PartitionEntity *pe) {
    const auto &partitions = pe->getPartitions();
    for(size_t ie = 0; ie < pe->getNumMeshElements(); ++ie) {
      MElement *element = pe->getMeshElement(ie);
      for(size_t v = 0; v < element->getNumVertices(); ++v) {
        MVertex *vertex = element->getVertex(v);
        auto range = vertexToOverlaps.equal_range(vertex);
        for(auto it = range.first; it != range.second; ++it) {
          int partitionIndex = it->second;
          // Do not overlap yourself!
          if(std::find(partitions.begin(), partitions.end(),
                       partitionIndex + 1) != partitions.end()) {
            continue;
          }
          overlaps[partitionIndex][pe].insert(element);
        }
      }
    }
  };

  if constexpr(dim == 2) {
    for(auto *face : model->getFaces()) {
      if(auto *pe = castToPartitionEntity<dim>(face)) addElements(pe);
    }
  }
  else if constexpr(dim == 3) {
    for(auto *region : model->getRegions()) {
      if(auto *pe = castToPartitionEntity<dim>(region)) addElements(pe);
    }
  }
}

template void extendOverlapCollection<2>(GModel *const model,
                                         OverlapCollection<2> &overlaps);
template void extendOverlapCollection<3>(GModel *const model,
                                         OverlapCollection<3> &overlaps);

// Read an overlap collection and modify the GModel to add overlap entities.
// No new elements are created but these entities will point to underlying
// elements of their covered partitionEntity.
template <int dim>
void buildOverlapEntities(GModel *const model, OverlapManager &mgr,
                          const OverlapCollection<dim> &overlaps)
{
  static_assert(dim == 2 || dim == 3, "Only dim=2 and dim=3 are supported.");

  using OverlapEntity = typename EntityTraits<dim>::OverlapEntity;
  using ParentEntityType = typename EntityTraits<dim>::Entity;

  if(overlaps.size() != model->getNumPartitions())
    Msg::Error(
      "Number of partitions in overlaps does not match model partitions.");

  for(size_t i = 0; i < overlaps.size(); ++i) {
    const int partition = i + 1; // Partitions are 1-indexed
    for(const auto &[covered, elements] : overlaps[i]) {
      if(!covered) continue; // Skip null entities
      // Boundary construction later groups overlaps by this parent
      if(!dynamic_cast<ParentEntityType *>(covered->getParentEntity())) {
        Msg::Error("Parent entity of dim %d and tag %d is not of the expected "
                   "type or was not found.",
                   covered->dim(), covered->tag());
        continue;
      }

      OverlapEntity *overlapEntity = nullptr;
      try {
        overlapEntity = new OverlapEntity(model, covered, partition);
      } catch(const std::bad_alloc &e) {
        // Correct whether Msg::Error aborts/throws (abortOnError >= 2) or
        // returns: in the latter case we must skip the entity
        Msg::Error("Failed to allocate memory for overlap entity for partition "
                   "%d and covered entity with tag %d: %s",
                   partition, covered->tag(), e.what());
        continue;
      }
      if(!model->add(overlapEntity)) {
        Msg::Error("Failed to add overlap entity for partition %d and covered "
                   "entity with tag %d. (Tag already existing)",
                   partition, covered->tag());
        delete overlapEntity;
        continue;
      }
      mgr.addOverlap(overlapEntity);

      if constexpr(dim == 2) {
        if(std::get<0>(mgr.getAllOverlaps()).back() != overlapEntity) {
          Msg::Error("Overlap entity was not added to the model's overlaps.");
        }
      }
      if constexpr(dim == 3) {
        if(std::get<1>(mgr.getAllOverlaps()).back() != overlapEntity) {
          Msg::Error("Overlap entity was not added to the model's overlaps.");
        }
      }

      // Add elements to the overlap entity - no new creation
      for(const auto &element : elements) {
        overlapEntity->addElement(element);
      }
    }
  }
}

template void buildOverlapEntities<2>(GModel *const model, OverlapManager &mgr,
                                      const OverlapCollection<2> &overlaps);
template void buildOverlapEntities<3>(GModel *const model, OverlapManager &mgr,
                                      const OverlapCollection<3> &overlaps);

template <int dim>
OverlapBoundariesMesh<dim>
findBoundaryOfOverlapEntities(const OverlapCollection<dim> &overlaps)
{
  using Entity = typename EntityTraits<dim>::Entity;
  using MBnd = typename EntityTraits<dim>::BoundaryMeshObject;
  using Hash = typename EntityTraits<dim>::BoundaryMeshObjectHash;
  using Equal = typename EntityTraits<dim>::BoundaryMeshObjectEqual;
  // Track count and one parent element for each boundary
  // We only need one element since boundaries with count==1 are kept
  OverlapBoundariesMesh<dim> result(overlaps.size());

  struct BndInfo {
    unsigned count = 0;
    MElement *element = nullptr;
    Entity *parent = nullptr;
  };
  using BndInfoMap = std::unordered_map<MBnd, BndInfo, Hash, Equal>;

// Embarrassingly parallel, loop over partitions
#pragma omp parallel for schedule(dynamic)
  for(size_t i = 0; i < overlaps.size(); ++i) {
    BndInfoMap dict;



    for(const auto &[covered, elements] : overlaps[i]) {
      if(!covered) continue; // Skip null entities
      auto parent = dynamic_cast<Entity *>(covered->getParentEntity());
      if(!parent) {
        Msg::Error(
          "Parent entity of dim %d and tag %d is not of the expected type.",
          covered->dim(), covered->tag());
      }

      for(const auto &element : elements) {
        if constexpr(dim == 2) {
          for(int j = 0; j < element->getNumEdges(); ++j) {
            MBnd edge = element->getEdge(j);
            auto &info = dict[edge];
            info.count++;
            info.element = element; // Store the parent element
            info.parent = parent;
          }
        }
        else if constexpr(dim == 3) {
          for(int j = 0; j < element->getNumFaces(); ++j) {
            MBnd face = element->getFace(j);
            auto &info = dict[face];
            info.count++;
            info.element = element; // Store the parent element
            info.parent = parent;
          }
        }
      }
    }

    for(const auto &[boundary, info] : dict) {
      if(info.count == 1) { // Facet seen exactly once: on the patch boundary
        result[i][info.parent][boundary] = info.element;
      }
    }
  }

  return result;
}

template OverlapBoundariesMesh<2>
findBoundaryOfOverlapEntities<2>(const OverlapCollection<2> &overlaps);
template OverlapBoundariesMesh<3>
findBoundaryOfOverlapEntities<3>(const OverlapCollection<3> &overlaps);

// A facet is in two partition entities when the partitions cut an internal
// interface: on the interface, between elements of different partitions, it is
// both in a piece of the interface (with the partition of the facet element
// only) and in a partition boundary (with the partitions on both sides). The
// piece of the interface is kept in the dict, and the partition boundary in
// "shared".
template <int dim>
static BoundaryToPartitionEntity<dim>
buildBoundaryElementToEntityDict(GModel *const model,
                                 BoundaryToPartitionEntity<dim> &shared)
{
  BoundaryToPartitionEntity<dim> boundaryToEntity;
  static_assert(dim == 2 || dim == 3, "Only dim=2 and dim=3 are supported.");

  using BEntity = typename EntityTraits<dim>::BoundaryEntity;

  // In 2D, build a MEdge -> PartitionEdge dict
  // In 3D, build a MFace -> PartitionFace dict
  // We iterate over all partition entities and their elements and build the
  // dict.
  auto processEntity = [&](auto *entity) {
    auto partitionEntity = dynamic_cast<BEntity *>(entity);
    if(!partitionEntity) return;
    if(!partitionEntity->getParentEntity()) return; // skip overlap boundaries

    for(size_t i = 0; i < partitionEntity->getNumMeshElements(); ++i) {
      MElement *element = partitionEntity->getMeshElement(i);

      auto addBoundary = [&](const auto &boundary) {
        auto [it, inserted] =
          boundaryToEntity.try_emplace(boundary, partitionEntity);
        if(inserted) return;
        // already in another entity: the piece of the interface goes in the
        // dict, the partition boundary in "shared"
        BEntity *other = partitionEntity;
        if(other->getParentEntity()->dim() == dim - 1)
          std::swap(it->second, other);
        if(it->second->getParentEntity()->dim() != dim - 1 ||
           other->getParentEntity()->dim() != dim ||
           !shared.try_emplace(boundary, other).second)
          Msg::Error("Boundary object already has an associated entity.");
      };

      if constexpr(dim == 2) {
        for(int j = 0; j < element->getNumEdges(); ++j)
          addBoundary(element->getEdge(j));
      }
      else {
        for(int j = 0; j < element->getNumFaces(); ++j)
          addBoundary(element->getFace(j));
      }
    }
  };

  if constexpr(dim == 2) {
    for(auto *edge : model->getEdges()) processEntity(edge);
  }
  else {
    for(auto *face : model->getFaces()) processEntity(face);
  }

  return boundaryToEntity;
}

template BoundaryToPartitionEntity<2>
buildBoundaryElementToEntityDict<2>(GModel *const model,
                                    BoundaryToPartitionEntity<2> &shared);
template BoundaryToPartitionEntity<3>
buildBoundaryElementToEntityDict<3>(GModel *const model,
                                    BoundaryToPartitionEntity<3> &shared);

// Helper to create a high-order line element from an edge and its parent
// element
static MLine *createHighOrderLine(const MEdge &edge, MElement *parentElement)
{
  MEdgeN hoEdge = parentElement->getHighOrderEdge(edge);
  std::size_t numVertices = hoEdge.getNumVertices();

  if(numVertices == 0) {
    // getEdgeInfo is not implemented for this parent element type: fall back
    // to a first-order line built from the corner vertices
    Msg::Warning("Could not extract high-order edge in createHighOrderLine");
    return new MLine(edge.getVertex(0), edge.getVertex(1));
  }

  if(numVertices == 2) {
    return new MLine(hoEdge.getVertex(0), hoEdge.getVertex(1));
  }
  else if(numVertices == 3) {
    return new MLine3(hoEdge.getVertex(0), hoEdge.getVertex(1),
                      hoEdge.getVertex(2));
  }
  else {
    std::vector<MVertex *> vertices(numVertices);
    for(std::size_t i = 0; i < numVertices; ++i)
      vertices[i] = hoEdge.getVertex(i);
    return new MLineN(vertices);
  }
}

// Helper to create a high-order triangle/quad element from a face and its
// parent element
static MElement *createHighOrderFace(const MFace &face, MElement *parentElement)
{
  MFaceN hoFace = parentElement->getHighOrderFace(face);
  std::size_t numVertices = hoFace.getNumVertices();

  if(numVertices == 0) {
    // getFaceInfo is not implemented for this parent element type (e.g.
    // trihedra, polyhedra): fall back to a first-order element built from the
    // corner vertices
    Msg::Warning("Could not extract high-order face in createHighOrderFace");
    if(face.getNumVertices() == 3) {
      return new MTriangle(face.getVertex(0), face.getVertex(1),
                           face.getVertex(2));
    }
    else {
      return new MQuadrangle(face.getVertex(0), face.getVertex(1),
                             face.getVertex(2), face.getVertex(3));
    }
  }

  int order = hoFace.getPolynomialOrder();

  std::vector<MVertex *> vertices(numVertices);
  for(std::size_t i = 0; i < numVertices; ++i)
    vertices[i] = hoFace.getVertex(i);

  if(hoFace.isTriangular()) {
    if(order == 1 || numVertices == 3) {
      return new MTriangle(vertices[0], vertices[1], vertices[2]);
    }
    else {
      return new MTriangleN(vertices, static_cast<char>(order));
    }
  }
  else {
    if(order == 1 || numVertices == 4) {
      return new MQuadrangle(vertices[0], vertices[1], vertices[2],
                             vertices[3]);
    }
    else {
      return new MQuadrangleN(vertices, static_cast<char>(order));
    }
  }
}

// Fill a boundary entity with high-order boundary elements rebuilt from the
// stored parent elements. Overloaded on the boundary entity type instead of
// using "if constexpr", which MSVC does not discard properly inside a lambda
template <class Map>
static void fillBoundaryEntity(partitionEdge *bnd, const Map &bndMap)
{
  for(const auto &it : bndMap)
    bnd->addLine(createHighOrderLine(it.first, it.second));
}

template <class Map>
static void fillBoundaryEntity(partitionFace *bnd, const Map &bndMap)
{
  for(const auto &it : bndMap) {
    MElement *elem = createHighOrderFace(it.first, it.second);
    if(MTriangle *tri = dynamic_cast<MTriangle *>(elem)) {
      bnd->addTriangle(tri);
    }
    else if(MQuadrangle *quad = dynamic_cast<MQuadrangle *>(elem)) {
      bnd->addQuadrangle(quad);
    }
    else {
      Msg::Error("Unexpected element type in 3D overlap boundary.");
      delete elem;
    }
  }
}

template <int dim>
void overlapBuildBoundaries(GModel *const model, OverlapManager &mgr,
                            const OverlapCollection<dim> &overlaps)
{
  // Is this MEdge/MFace on an existing partitionEdge/Face ?
  BoundaryToPartitionEntity<dim> shared;
  auto boundaryToEntity = buildBoundaryElementToEntityDict<dim>(model, shared);
  // The partitions of the entity of a facet, and of the partition boundary it
  // is also in, if any
  auto partitionsOf = [&shared](const auto &melement, GEntity *entity) {
    auto parts = getEntityPartition(entity);
    auto it = shared.find(melement);
    if(it != shared.end()) {
      auto more = getEntityPartition(it->second);
      parts.insert(parts.end(), more.begin(), more.end());
    }
    return parts;
  };
  // What is the map of MEdge/MFace -> parent element of the overlap for each
  // **parent** entity ? It's a vector per partition, then the entry is a dict
  // Entity -> (boundary -> parentElement)
  auto boundaryElements = findBoundaryOfOverlapEntities<dim>(overlaps);

  using BoundaryMeshObject = typename EntityTraits<dim>::BoundaryMeshObject;
  using BoundaryMeshObjectHash =
    typename EntityTraits<dim>::BoundaryMeshObjectHash;
  using BoundaryMeshObjectEqual =
    typename EntityTraits<dim>::BoundaryMeshObjectEqual;

  // Map from boundary to its parent element (for high-order extraction)
  using BoundaryToElementMap =
    std::unordered_map<BoundaryMeshObject, MElement *, BoundaryMeshObjectHash,
                       BoundaryMeshObjectEqual>;

  if(boundaryElements.size() != model->getNumPartitions()) {
    Msg::Error(
      "Number of boundary elements does not match number of partitions.");
  }

  // Loop over all partitions
  for(size_t i = 0; i < boundaryElements.size(); ++i) {
    int partition = i + 1; // Partitions are 1-indexed
    for(const auto &[parent, boundaryMap] : boundaryElements[i]) {
      // Maps boundary -> parent element for inner boundaries
      BoundaryToElementMap innerboundaryMap;
      // Maps GEntity -> (boundary -> parent element) for existing boundaries
      std::unordered_map<GEntity *, BoundaryToElementMap,
                         GEntityPtrFullHash, GEntityPtrFullEqual>
        boundariesOfExisting;
      // Same, for artificial boundaries lying on an internal interface
      std::unordered_map<GEntity *, BoundaryToElementMap,
                         GEntityPtrFullHash, GEntityPtrFullEqual>
        boundariesOnInterface;

      if(!parent) continue; // Skip null entities
      if(boundaryMap.empty()) continue; // Skip empty maps

      // Overlap bnd on partition for this parent entity
      for(const auto &[melement, parentElement] : boundaryMap) {
        auto it = boundaryToEntity.find(melement);
        if(it != boundaryToEntity.end()) {
          auto partitionEntity = it->second;
          auto parentEntity = (partitionEntity->getParentEntity());
          if(!parentEntity) {
            Msg::Error("No parent entity");
            continue;
          }

          // A dim-1 geometric parent is either part of the outer boundary
          // (one-sided) or an internal interface between two dim-D entities
          // (two-sided). One-sided: extend the physical boundary (overlap of
          // boundary). Two-sided: the domain continues on the other side, so
          // the rim is artificial but keeps the interface identity (inner
          // boundary on interface).
          if(parentEntity->dim() == dim - 1) {
            bool twoSided = false;
            if constexpr(dim == 2)
              twoSided =
                static_cast<GEdge *>(parentEntity)->faces().size() >= 2;
            else if constexpr(dim == 3)
              twoSided = static_cast<GFace *>(parentEntity)->numRegions() == 2;
            if(twoSided) {
              // Skip glue facets: if the facet's partition entity belongs to
              // the current partition, the patch attaches to its own subdomain
              // here (same guard as the inter-partition branch below)
              auto parts = partitionsOf(melement, partitionEntity);
              if(std::find(parts.begin(), parts.end(), partition) ==
                 parts.end()) {
                boundariesOnInterface[parentEntity][melement] = parentElement;
              }
            }
            else {
              boundariesOfExisting[parentEntity][melement] = parentElement;
            }
          }
          else {
            // Element is on an interface between two subdomains. If none of the
            // subdomains are the current partition, add to inner boundary
            // (which will lead to a duplicate element) On small partitions it's
            // an edge case but this is actually critical.
            auto parts = partitionsOf(melement, partitionEntity);
            if(std::find(parts.begin(), parts.end(), partition) ==
               parts.end()) {
              innerboundaryMap[melement] = parentElement;
            }
          }
        }
        else {
          // element not on an existing entity, add to inner boundary
          innerboundaryMap[melement] = parentElement;
        }
      }

      // Create new entity for inner boundary. Has one partition and zero
      // parents
      if(!innerboundaryMap.empty()) {
        auto bnd = new typename EntityTraits<dim>::BoundaryEntity(
          model, model->getMaxElementaryNumber(dim - 1) + 1, {partition});

        fillBoundaryEntity(bnd, innerboundaryMap);
        model->add(bnd);
        mgr.addInnerBoundary(parent, bnd);
      }

      for(const auto &[entity, bndMap] : boundariesOfExisting) {
        if(!entity) continue; // Skip null entities
        if(bndMap.empty()) continue; // Skip empty maps

        auto bnd = new typename EntityTraits<dim>::BoundaryEntity(
          model, model->getMaxElementaryNumber(dim - 1) + 1, {partition});

        fillBoundaryEntity(bnd, bndMap);
        Msg::Debug("Created overlap of boundary entity with %lu elements for "
                   "partition %d (entity %d/%d, created by %d/%d)",
                   bnd->getNumMeshElements(), partition, entity->dim(),
                   entity->tag(), parent->dim(), parent->tag());
        model->add(bnd);
        if constexpr(dim == 2)
          mgr.addOverlapOfBoundary(dynamic_cast<GEdge *>(entity), bnd,
                                   parent);
        else if constexpr(dim == 3)
          mgr.addOverlapOfBoundary(dynamic_cast<GFace *>(entity), bnd,
                                   parent);
      }

      // Artificial boundaries lying on an internal interface: same role as
      // inner boundaries (transmission condition), but grouped per interface
      // entity so the solver can choose an interface-aware condition
      for(const auto &[entity, bndMap] : boundariesOnInterface) {
        if(!entity) continue; // Skip null entities
        if(bndMap.empty()) continue; // Skip empty maps

        auto bnd = new typename EntityTraits<dim>::BoundaryEntity(
          model, model->getMaxElementaryNumber(dim - 1) + 1, {partition});

        fillBoundaryEntity(bnd, bndMap);
        Msg::Debug("Created inner boundary on interface with %lu elements for "
                   "partition %d (interface %d/%d, created by %d/%d)",
                   bnd->getNumMeshElements(), partition, entity->dim(),
                   entity->tag(), parent->dim(), parent->tag());
        model->add(bnd);
        if constexpr(dim == 2)
          mgr.addInnerBoundaryOnInterface(dynamic_cast<GEdge *>(entity), bnd,
                                          parent);
        else if constexpr(dim == 3)
          mgr.addInnerBoundaryOnInterface(dynamic_cast<GFace *>(entity), bnd,
                                          parent);
      }
    }
  }
}

template void overlapBuildBoundaries<2>(GModel *const model,
                                        OverlapManager &mgr,
                                        const OverlapCollection<2> &overlaps);
template void overlapBuildBoundaries<3>(GModel *const model,
                                        OverlapManager &mgr,
                                        const OverlapCollection<3> &overlaps);

template <int dim>
CoveredElementsMap<dim>
findCoveredEntitiesAndElementsToSave(GModel *const model,
                                     const std::vector<int> &partitions)
{
  CoveredElementsMap<dim> result;

  using overlapEntityType = typename EntityTraits<dim>::OverlapEntity;

  // Aggregate over all overlap managers: the writer exports every manager's
  // overlaps, so the covered elements of every manager must be saved as well
  for(const auto &mgr : model->getOverlapManagers()) {
    const auto &overlaps =
      std::get<std::vector<overlapEntityType *>>(mgr.getAllOverlaps());
    for(auto overlapPtr : overlaps) {
      if(std::find(partitions.begin(), partitions.end(),
                   overlapPtr->owningPartition()) == partitions.end())
        continue;
      size_t numElements = overlapPtr->getNumMeshElements();
      for(size_t i = 0; i < numElements; ++i) {
        MElement *element = overlapPtr->getMeshElement(i);
        result[overlapPtr->getCovered()].insert(element);
      }
    }
  }

  return result;
}

template CoveredElementsMap<2>
findCoveredEntitiesAndElementsToSave<2>(GModel *const model,
                                        const std::vector<int> &partitions);

template CoveredElementsMap<3>
findCoveredEntitiesAndElementsToSave<3>(GModel *const model,
                                        const std::vector<int> &partitions);

template <int dim>
EntityToVerticesMap
findNonOwnedVerticesToSave(GModel *const model,
                           const std::vector<int> &partitions,
                           const CoveredElementsMap<dim> &coveredEntities)
{
  EntityToVerticesMap result;
  for(const auto &[coveredEntity, elements] : coveredEntities) {
    for(MElement *elem : elements) {
      for(size_t v = 0; v < elem->getNumVertices(); ++v) {
        MVertex *vertex = elem->getVertex(v);
        auto onWhat = vertex->onWhat();
        result[onWhat].insert(vertex);
      }
    }
  }

  // Add empty entities that are the BREP of the covered entities
  if(partitions.empty()) return result;

  for(const auto &[coveredEntity, _] : coveredEntities) {
    result[coveredEntity]; // This will create an empty set if not present
    auto brep = coveredEntity->boundaryEntities();
    for(auto entity : brep) {
      result[entity]; // This will create an empty set if not present
      for(auto entity2 : entity->boundaryEntities()) {
        result[entity2]; // This will create an empty set if not present
        for(auto entity3 : entity2->boundaryEntities()) {
          result[entity3]; // This will create an empty set if not present
        }
      }
    }
  }

  // FIX for embedded vertices: the BREP trick doesn't save them, so we add any
  // partitionVertex with at least one partition in what we export Otherwise the
  // node is exported on a non-existent partitionVertex and the mesh is invalid
  std::set<int> partitionsToExport;
  for(const auto &[coveredEntity, _] : coveredEntities) {
    auto parts = getEntityPartition(coveredEntity);
    for(int part : parts) partitionsToExport.insert(part);
  }
  for(int p : partitions) partitionsToExport.erase(p);

  for(auto it = model->firstVertex(); it != model->lastVertex(); ++it) {
    auto pv = dynamic_cast<partitionVertex *>(*it);
    if(!pv) continue;
    auto parts = pv->getPartitions();
    if(std::any_of(parts.begin(), parts.end(),
                   [&](int p) { return partitionsToExport.count(p) > 0; })) {
      result[pv]; // Insert empty vertex
    }
  }
  // Same for partitionEdge
  for(auto it = model->firstEdge(); it != model->lastEdge(); ++it) {
    auto pe = dynamic_cast<partitionEdge *>(*it);
    if(!pe) continue;
    auto parts = pe->getPartitions();
    if(std::any_of(parts.begin(), parts.end(),
                   [&](int p) { return partitionsToExport.count(p) > 0; })) {
      result[pe]; // Insert empty edge
    }
  }

  // Remove owned entities - they're fully exported through getEntitiesToSave()
  for(auto it = result.begin(); it != result.end();) {
    auto parts = getEntityPartition(it->first, false);
    if(std::any_of(partitions.begin(), partitions.end(), [&](int p) {
         return std::find(parts.begin(), parts.end(), p) != parts.end();
       })) {
      it = result.erase(it);
    }
    else {
      ++it;
    }
  }

  return result;
}

template EntityToVerticesMap
findNonOwnedVerticesToSave<2>(GModel *const model,
                              const std::vector<int> &partitions,
                              const CoveredElementsMap<2> &coveredEntities);
template EntityToVerticesMap
findNonOwnedVerticesToSave<3>(GModel *const model,
                              const std::vector<int> &partitions,
                              const CoveredElementsMap<3> &coveredEntities);

void addGhostCellsOfOverlaps(GModel *const model, const OverlapManager &mgr)
{
  if(!CTX::instance()->mesh.partitionCreateGhostCells) return;
  std::multimap<std::size_t, short> &ghostCells = model->getGhostCells();

  // the partitions whose overlap has each node
  std::unordered_map<std::size_t, std::vector<int>> overlapsOfNode;
  std::vector<std::pair<GEntity *, int>> overlaps;
  for(overlapFace *of : std::get<0>(mgr.getAllOverlaps()))
    overlaps.push_back({of, of->owningPartition()});
  for(overlapRegion *og : std::get<1>(mgr.getAllOverlaps()))
    overlaps.push_back({og, og->owningPartition()});
  for(const std::pair<GEntity *, int> &overlap : overlaps) {
    const int partition = overlap.second;
    for(std::size_t i = 0; i < overlap.first->getNumMeshElements(); i++) {
      MElement *e = overlap.first->getMeshElement(i);
      for(std::size_t j = 0; j < e->getNumVertices(); j++) {
        std::vector<int> &p = overlapsOfNode[e->getVertex(j)->getNum()];
        if(std::find(p.begin(), p.end(), partition) == p.end())
          p.push_back(partition);
      }
    }
  }

  // the boundaries of the overlaps (of all the managers), whose elements were
  // created with them
  std::unordered_set<GEntity *> boundaries;
  for(const OverlapManager &m : model->getOverlapManagers()) {
    for(const auto &b : m.getOverlapInnerBoundaries2D())
      boundaries.insert(b.second.begin(), b.second.end());
    for(const auto &b : m.getOverlapInnerBoundaries3D())
      boundaries.insert(b.second.begin(), b.second.end());
    for(const auto &b : m.getOverlapOfBoundaries2D())
      boundaries.insert(b.second.begin(), b.second.end());
    for(const auto &b : m.getOverlapOfBoundaries3D())
      boundaries.insert(b.second.begin(), b.second.end());
    for(const auto &b : m.getInnerBoundariesOnInterface2D())
      boundaries.insert(b.second.begin(), b.second.end());
    for(const auto &b : m.getInnerBoundariesOnInterface3D())
      boundaries.insert(b.second.begin(), b.second.end());
  }

  // the elements of the other partitions that have one of these nodes
  std::vector<GEntity *> entities;
  model->getEntities(entities);
  std::size_t numGhosts = 0;
  std::vector<int> ghosts;
  for(GEntity *ge : entities) {
    if(boundaries.count(ge)) continue;
    const std::vector<int> own = getEntityPartition(ge, false);
    if(own.empty()) continue;
    for(std::size_t i = 0; i < ge->getNumMeshElements(); i++) {
      MElement *e = ge->getMeshElement(i);
      ghosts.clear();
      for(std::size_t j = 0; j < e->getNumVertices(); j++) {
        auto it = overlapsOfNode.find(e->getVertex(j)->getNum());
        if(it == overlapsOfNode.end()) continue;
        for(int p : it->second)
          if(std::find(own.begin(), own.end(), p) == own.end() &&
             std::find(ghosts.begin(), ghosts.end(), p) == ghosts.end())
            ghosts.push_back(p);
      }
      for(int p : ghosts) {
        // (not twice, for those that share a node with the partition itself)
        bool found = false;
        auto range = ghostCells.equal_range(e->getNum());
        for(auto it = range.first; it != range.second; ++it)
          if(it->second == p) found = true;
        if(found) continue;
        model->addGhostCells(e, p);
        numGhosts++;
      }
    }
  }
  Msg::Info("%zu ghost cells around the overlaps", numGhosts);
}
