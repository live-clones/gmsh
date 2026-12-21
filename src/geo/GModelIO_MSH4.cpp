// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.
//
// Contributor(s):
//   Anthony Royer
//   Boris Martin

#include <cstdio>
#include <cmath>
#include <charconv>
#include <fstream>
#include <vector>
#include <map>
#include <algorithm>
#include <sstream>
#include <string>
#include <cstdlib>
#include <limits>
#include <atomic>
#include <type_traits>
#include <stdexcept>
#include <variant>
#include <cstdint>
#include <set>
#include <functional>
#include <memory>
#include <sys/stat.h>

#include "GmshConfig.h"
#include "GmshDefines.h"
#include "OS.h"
#include "Context.h"
#include "GModel.h"
#include "GEntity.h"
#include "partitionRegion.h"
#include "partitionFace.h"
#include "partitionEdge.h"
#include "partitionVertex.h"
#include "discreteEdge.h"
#include "MPoint.h"
#include "MLine.h"
#include "MTriangle.h"
#include "MQuadrangle.h"
#include "MTetrahedron.h"
#include "MHexahedron.h"
#include "MPrism.h"
#include "MPyramid.h"
#include "MTrihedron.h"
#include "MPolygon.h"
#include "MPolyhedron.h"
#include "StringUtils.h"
#include "Overlap.h"

#if defined(HAVE_POST)
#include "PView.h"
#endif

// is the progress of a loop on n items worth reporting at item i? (every 1024
// items and at the last: the meter would otherwise be asked for each of
// millions of nodes or elements)
static inline bool progressDue(std::size_t i, std::size_t n)
{
  return !(i & 1023) || i == n;
}

// The entities of a model by dimension and tag, for the readers of the entity
// sections, which look one up for each tag they read (an entity, its parent,
// what bounds it): a vector indexed by tag, filled with the entities of the
// model when it is made and with those created as they are read. The tags
// above a bound (of a numbering that is not dense) are looked for in the
// model. The buffers of the entities are kept from one to the next.
class msh4EntityIndex {
private:
  GModel *_model;
  std::vector<GEntity *> _byTag[4];
  std::size_t _bound[4];

public:
  std::vector<int> ints, signs, partitions;
  std::vector<GEntity *> bounding, embedded;
  std::vector<GEdge *> edges;
  std::vector<GFace *> faces;
  msh4EntityIndex(GModel *model, const std::size_t numEntities[4])
    : _model(model)
  {
    std::vector<GEntity *> entities;
    model->getEntities(entities);
    for(int dim = 0; dim < 4; dim++)
      _bound[dim] = 2 * (numEntities[dim] + entities.size()) + 1024;
    for(auto e : entities) add(e);
  }
  void add(GEntity *e)
  {
    int dim = e->dim(), tag = e->tag();
    if(dim < 0 || dim > 3 || tag <= 0 || (std::size_t)tag >= _bound[dim])
      return;
    if(_byTag[dim].size() <= (std::size_t)tag)
      _byTag[dim].resize(std::min(_bound[dim], 2 * (std::size_t)tag + 1),
                         nullptr);
    _byTag[dim][tag] = e;
  }
  GEntity *get(int dim, int tag) const
  {
    if(dim < 0 || dim > 3) return nullptr;
    if(tag <= 0 || (std::size_t)tag >= _bound[dim])
      return _model->getEntityByTag(dim, tag);
    return (std::size_t)tag < _byTag[dim].size() ? _byTag[dim][tag] : nullptr;
  }
};

// (positions in files larger than 2 GB, see skipMSH4Block())
static std::int64_t msh4Tell(FILE *fp)
{
#if defined(_WIN32)
  return _ftelli64(fp);
#else
  return ftello(fp);
#endif
}

static bool msh4Seek(FILE *fp, std::int64_t pos)
{
#if defined(_WIN32)
  return !_fseeki64(fp, pos, SEEK_SET);
#else
  return !fseeko(fp, (off_t)pos, SEEK_SET);
#endif
}

// The physical tags of an entity: those it has already (e.g. from another
// file of the partitions of a mesh) are not added again
static bool readMSH4Physicals(GModel *const model, FILE *fp,
                              GEntity *const entity, bool binary, bool swap,
                              msh4EntityIndex &index)
{
  const std::vector<int> before(entity->physicals);
  auto add = [&](int tag) {
    if(std::find(before.begin(), before.end(), tag) == before.end())
      entity->addPhysicalEntity(tag);
  };
  std::size_t numPhy = 0;
  if(binary) {
    if(fread(&numPhy, sizeof(std::size_t), 1, fp) != 1) { return false; }
    if(swap) SwapBytes((char *)&numPhy, sizeof(std::size_t), 1);

    std::vector<int> &phyTags = index.ints;
    phyTags.resize(numPhy);
    if(fread(phyTags.data(), sizeof(int), numPhy, fp) != numPhy) {
      return false;
    }
    if(swap) SwapBytes((char *)phyTags.data(), sizeof(int), numPhy);

    for(std::size_t i = 0; i < numPhy; i++) add(phyTags[i]);
  }
  else {
    if(fscanf(fp, "%zu", &numPhy) != 1) { return false; }
    for(std::size_t i = 0; i < numPhy; i++) {
      int phyTag = 0;
      if(fscanf(fp, "%d", &phyTag) != 1) { return false; }
      add(phyTag);
    }
  }
  return true;
}

static bool readMSH4BoundingEntities(GModel *const model, FILE *fp,
                                     GEntity *const entity, bool binary,
                                     bool swap, int maxTagEmbed,
                                     msh4EntityIndex &index)
{
  std::size_t numBrep = 0;
  std::vector<GEntity *> &boundingEntities = index.bounding;
  std::vector<GEntity *> &embeddedEntities = index.embedded;
  std::vector<int> &boundingSign = index.signs;
  boundingEntities.clear();
  embeddedEntities.clear();
  boundingSign.clear();

  std::vector<int> &brepTags = index.ints;
  if(binary) {
    if(fread(&numBrep, sizeof(std::size_t), 1, fp) != 1) { return false; }
    if(swap) SwapBytes((char *)&numBrep, sizeof(std::size_t), 1);
    brepTags.resize(numBrep);
    if(fread(brepTags.data(), sizeof(int), numBrep, fp) != numBrep) {
      return false;
    }
    if(swap) SwapBytes((char *)brepTags.data(), sizeof(int), numBrep);
  }
  else {
    if(fscanf(fp, "%zu", &numBrep) != 1) { return false; }
    brepTags.resize(numBrep);
    for(std::size_t i = 0; i < numBrep; i++) {
      if(fscanf(fp, "%d", &brepTags[i]) != 1) { return false; }
    }
  }

  for(std::size_t i = 0; i < numBrep; i++) {
    int entityTag = brepTags[i];
    // in MSH 4.0 and 4.1, the embedded curves of a surface are stored with
    // its bounding curves, with a tag offset by the largest curve tag
    // (maxTagEmbed); MSH 4.2 stores embedded entities of all dimensions on
    // their own
    if(std::abs(entityTag) > maxTagEmbed) {
      int embeddedTag = std::abs(entityTag) - maxTagEmbed;
      GEntity *emb = index.get(entity->dim() - 1, embeddedTag);
      if(!emb) {
        Msg::Warning("Embedded entity %d not found in the Brep of entity %d",
                     embeddedTag, entity->tag());
      }
      else {
        embeddedEntities.push_back(emb);
      }
    }
    else {
      GEntity *brep =
        index.get(entity->dim() - 1, std::abs(entityTag));
      if(!brep) {
        Msg::Warning("Entity %d not found in the Brep of entity %d",
                     entityTag, entity->tag());
      }
      else {
        boundingEntities.push_back(brep);
        boundingSign.push_back((std::abs(entityTag) == entityTag ? 1 : -1));
      }
    }
  }

  switch(entity->dim()) {
  case 1:
    if(boundingEntities.size() == 2) {
      reinterpret_cast<GEdge *>(entity)->setBeginVertex(
        reinterpret_cast<GVertex *>(boundingEntities[0]));
      reinterpret_cast<GEdge *>(entity)->setEndVertex(
        reinterpret_cast<GVertex *>(boundingEntities[1]));
    }
    else if(boundingEntities.size() == 1) {
      if(boundingSign[0] == 1) {
        reinterpret_cast<GEdge *>(entity)->setBeginVertex(
          reinterpret_cast<GVertex *>(boundingEntities[0]));
      }
      else {
        reinterpret_cast<GEdge *>(entity)->setEndVertex(
          reinterpret_cast<GVertex *>(boundingEntities[0]));
      }
    }
    break;
  case 2: {
    std::vector<GEdge *> &edges = index.edges;
    edges.clear();
    for(auto e : boundingEntities) edges.push_back(static_cast<GEdge *>(e));
    reinterpret_cast<GFace *>(entity)->setBoundEdges(edges, boundingSign);
    for(std::size_t i = 0; i < embeddedEntities.size(); i++) {
      reinterpret_cast<GFace *>(entity)->addEmbeddedEdge(
        reinterpret_cast<GEdge *>(embeddedEntities[i]));
    }
  } break;
  case 3: {
    std::vector<GFace *> &faces = index.faces;
    faces.clear();
    for(auto e : boundingEntities) faces.push_back(static_cast<GFace *>(e));
    reinterpret_cast<GRegion *>(entity)->setBoundFaces(faces, boundingSign);
  } break;
  default: break;
  }
  return true;
}

// The embedded entities of an entity, in MSH 4.2
static bool readMSH4EmbeddedEntities(FILE *fp, GEntity *const entity,
                                     bool binary, bool swap,
                                     msh4EntityIndex &index)
{
  std::size_t numEmb = 0;
  std::vector<int> &embTags = index.ints;
  if(binary) {
    if(fread(&numEmb, sizeof(std::size_t), 1, fp) != 1) { return false; }
    if(swap) SwapBytes((char *)&numEmb, sizeof(std::size_t), 1);
    embTags.resize(2 * numEmb);
    if(fread(embTags.data(), sizeof(int), 2 * numEmb, fp) != 2 * numEmb) {
      return false;
    }
    if(swap) SwapBytes((char *)embTags.data(), sizeof(int), 2 * numEmb);
  }
  else {
    if(fscanf(fp, "%zu", &numEmb) != 1) { return false; }
    embTags.resize(2 * numEmb);
    for(std::size_t i = 0; i < 2 * numEmb; i++) {
      if(fscanf(fp, "%d", &embTags[i]) != 1) { return false; }
    }
  }

  for(std::size_t i = 0; i < numEmb; i++) {
    int dim = embTags[2 * i], tag = embTags[2 * i + 1];
    GEntity *emb = (dim >= 0 && dim < entity->dim()) ? index.get(dim, tag) :
                                                       nullptr;
    if(!emb) {
      Msg::Warning("Embedded entity (%d, %d) not found in entity (%d, %d)",
                   dim, tag, entity->dim(), entity->tag());
      continue;
    }
    // the entity may already exist (and have its embedded entities) when the
    // file is merged into a model
    if(entity->dim() == 2) {
      GFace *gf = static_cast<GFace *>(entity);
      if(dim == 0) { gf->addEmbeddedVertex(static_cast<GVertex *>(emb)); }
      else {
        auto &e = gf->embeddedEdges();
        if(std::find(e.begin(), e.end(), emb) == e.end())
          gf->addEmbeddedEdge(static_cast<GEdge *>(emb));
      }
    }
    else if(entity->dim() == 3) {
      GRegion *gr = static_cast<GRegion *>(entity);
      if(dim == 0) {
        auto &v = gr->embeddedVertices();
        if(std::find(v.begin(), v.end(), emb) == v.end())
          gr->addEmbeddedVertex(static_cast<GVertex *>(emb));
      }
      else if(dim == 1) {
        auto &e = gr->embeddedEdges();
        if(std::find(e.begin(), e.end(), emb) == e.end())
          gr->addEmbeddedEdge(static_cast<GEdge *>(emb));
      }
      else {
        auto &f = gr->embeddedFaces();
        if(std::find(f.begin(), f.end(), emb) == f.end())
          gr->addEmbeddedFace(static_cast<GFace *>(emb));
      }
    }
  }
  return true;
}

// what is left of the file to read, in bytes: no count of a section can be
// larger. The size is taken from the file descriptor, without moving the
// stream: seeking to its end and back would drop its buffer, i.e. read the
// file again
static std::size_t remainingBytes(FILE *fp)
{
  struct stat st;
  long pos = ftell(fp);
  if(pos < 0 || fstat(fileno(fp), &st) || !(st.st_mode & S_IFREG))
    return std::numeric_limits<std::size_t>::max(); // (not a file: unknown)
  return (st.st_size > pos) ? (std::size_t)(st.st_size - pos) : 0;
}

// whether a count read in the file is larger than what is left of the file,
// which is then corrupted. A count of up to a million items is not checked:
// allocating for it cannot fail, and reading the items fails if the file is
// too short. This avoids looking up the size of the file for each block of
// nodes or elements (over the network, on a parallel file system)
static bool tooLargeCount(FILE *fp, std::size_t count)
{
  return count > 1000000 && count > remainingBytes(fp);
}

static bool readMSH4EntityInfo(FILE *fp, bool binary, bool swap, double version,
                               bool partition, int dim, int &tag,
                               int &parentDim, int &parentTag,
                               std::vector<int> &partitions, double &minX,
                               double &minY, double &minZ, double &maxX,
                               double &maxY, double &maxZ)
{
  if(partition) {
    if(binary) {
      int dataInt[3];
      if(fread(dataInt, sizeof(int), 3, fp) != 3) { return false; }
      if(swap) SwapBytes((char *)dataInt, sizeof(int), 3);
      tag = dataInt[0];
      parentDim = dataInt[1];
      parentTag = dataInt[2];
      std::size_t numPart;
      if(fread(&numPart, sizeof(std::size_t), 1, fp) != 1) { return false; }
      if(swap) SwapBytes((char *)&numPart, sizeof(std::size_t), 1);
      if(!numPart || tooLargeCount(fp, numPart)) return false;
      partitions.resize(numPart, 0);
      if(fread(&partitions[0], sizeof(int), numPart, fp) != numPart) {
        return false;
      }
      if(swap) SwapBytes((char *)&partitions[0], sizeof(int), numPart);
      double dataDouble[6];
      const std::size_t nbb = (dim > 0) ? 6 : 3;
      if(fread(dataDouble, sizeof(double), nbb, fp) != nbb) { return false; }
      if(swap) SwapBytes((char *)dataDouble, sizeof(double), nbb);
      minX = dataDouble[0];
      minY = dataDouble[1];
      minZ = dataDouble[2];
      maxX = dataDouble[(nbb == 6) ? 3 : 0];
      maxY = dataDouble[(nbb == 6) ? 4 : 1];
      maxZ = dataDouble[(nbb == 6) ? 5 : 2];
    }
    else {
      std::size_t numPart = 0;
      if(fscanf(fp, "%d %d %d %zu", &tag, &parentDim, &parentTag, &numPart) !=
         4) {
        return false;
      }
      partitions.resize(numPart, 0);
      for(std::size_t i = 0; i < numPart; i++) {
        if(fscanf(fp, "%d", &partitions[i]) != 1) { return false; }
      }
      if(version < 4.1 || dim > 0) {
        if(fscanf(fp, "%lf %lf %lf %lf %lf %lf", &minX, &minY, &minZ, &maxX,
                  &maxY, &maxZ) != 6) {
          return false;
        }
      }
      else {
        if(fscanf(fp, "%lf %lf %lf", &minX, &minY, &minZ) != 3) {
          return false;
        }
        maxX = minX;
        maxY = minY;
        maxZ = minZ;
      }
    }
  }
  else {
    if(binary) {
      int dataInt;
      if(fread(&dataInt, sizeof(int), 1, fp) != 1) { return false; }
      if(swap) SwapBytes((char *)&dataInt, sizeof(int), 1);
      double dataDouble[6];
      const std::size_t nbb = (dim > 0) ? 6 : 3;
      if(fread(dataDouble, sizeof(double), nbb, fp) != nbb) { return false; }
      if(swap) SwapBytes((char *)dataDouble, sizeof(double), nbb);
      tag = dataInt;
      minX = dataDouble[0];
      minY = dataDouble[1];
      minZ = dataDouble[2];
      maxX = dataDouble[(nbb == 6) ? 3 : 0];
      maxY = dataDouble[(nbb == 6) ? 4 : 1];
      maxZ = dataDouble[(nbb == 6) ? 5 : 2];
    }
    else {
      if(version < 4.1 || dim > 0) {
        if(fscanf(fp, "%d %lf %lf %lf %lf %lf %lf", &tag, &minX, &minY, &minZ,
                  &maxX, &maxY, &maxZ) != 7) {
          return false;
        }
      }
      else {
        if(fscanf(fp, "%d %lf %lf %lf", &tag, &minX, &minY, &minZ) != 4) {
          return false;
        }
        maxX = minX;
        maxY = minY;
        maxZ = minZ;
      }
    }
  }
  return true;
}

// The record of an entity of dimension dim (of the $PartitionedEntities
// section if partition): the entity is made if it is not in the model
static bool readMSH4Entity(GModel *const model, FILE *fp, bool binary,
                           bool swap, double version, bool partition, int dim,
                           int maxTagEmbed, msh4EntityIndex &index)
{
  int tag = 0, parentDim = 0, parentTag = 0;
  std::vector<int> &partitions = index.partitions;
  double minX = 0., minY = 0., minZ = 0., maxX = 0., maxY = 0., maxZ = 0.;
  if(!readMSH4EntityInfo(fp, binary, swap, version, partition, dim, tag,
                         parentDim, parentTag, partitions, minX, minY, minZ,
                         maxX, maxY, maxZ)) {
    return false;
  }

  GEntity *ge = index.get(dim, tag);
  if(!ge) {
    GEntity *parent = parentTag ? index.get(parentDim, parentTag) : nullptr;
    switch(dim) {
    case 0:
      if(partition) {
        partitionVertex *pv = new partitionVertex(model, tag, partitions);
        if(parent) pv->setParentEntity(parent);
        ge = pv;
      }
      else {
        ge = new discreteVertex(model, tag, minX, minY, minZ);
      }
      model->add(static_cast<GVertex *>(ge));
      break;
    case 1:
      if(partition) {
        partitionEdge *pe =
          new partitionEdge(model, tag, nullptr, nullptr, partitions);
        if(parent) pe->setParentEntity(parent);
        ge = pe;
      }
      else {
        ge = new discreteEdge(model, tag, nullptr, nullptr);
      }
      model->add(static_cast<GEdge *>(ge));
      break;
    case 2:
      if(partition) {
        partitionFace *pf = new partitionFace(model, tag, partitions);
        if(parent) pf->setParentEntity(parent);
        ge = pf;
      }
      else {
        ge = new discreteFace(model, tag);
      }
      model->add(static_cast<GFace *>(ge));
      break;
    case 3:
      if(partition) {
        partitionRegion *pr = new partitionRegion(model, tag, partitions);
        if(parent) pr->setParentEntity(parent);
        ge = pr;
      }
      else {
        ge = new discreteRegion(model, tag);
      }
      model->add(static_cast<GRegion *>(ge));
      break;
    }
    index.add(ge);
  }

  if(!readMSH4Physicals(model, fp, ge, binary, swap, index)) return false;
  if(dim == 0) return true;
  if(!readMSH4BoundingEntities(model, fp, ge, binary, swap, maxTagEmbed,
                               index))
    return false;
  return version < 4.2 || readMSH4EmbeddedEntities(fp, ge, binary, swap, index);
}

static bool readMSH4Entities(GModel *const model, FILE *fp, bool partition,
                             bool binary, bool swap, double version,
                             std::set<int> &ghostTags)
{
  if(partition) {
    std::size_t numPartitions = 0;
    std::size_t ghostSize = 0;
    std::vector<int> ghostData;

    if(binary) {
      if(fread(&numPartitions, sizeof(std::size_t), 1, fp) != 1) {
        return false;
      }
      if(swap) SwapBytes((char *)&numPartitions, sizeof(std::size_t), 1);

      if(fread(&ghostSize, sizeof(std::size_t), 1, fp) != 1) { return false; }
      if(swap) SwapBytes((char *)&ghostSize, sizeof(std::size_t), 1);
      if(ghostSize) {
        ghostData.resize(2 * ghostSize);
        if(fread(&ghostData[0], sizeof(int), 2 * ghostSize, fp) !=
           2 * ghostSize) {
          return false;
        }
        if(swap) SwapBytes((char *)&ghostData[0], sizeof(int), 2 * ghostSize);
      }
    }
    else {
      if(fscanf(fp, "%zu", &numPartitions) != 1) { return false; }
      if(fscanf(fp, "%zu", &ghostSize) != 1) { return false; }
      if(ghostSize) {
        ghostData.resize(2 * ghostSize);
        for(std::size_t i = 0; i < 2 * ghostSize; i += 2) {
          if(fscanf(fp, "%d %d", &ghostData[i], &ghostData[i + 1]) != 2) {
            return false;
          }
        }
      }
    }

    model->setNumPartitions(numPartitions);
    Msg::Info("%zu partitions", model->getNumPartitions());
    // (the ghost entities of the files of older versions, whose elements are
    // skipped: the ghost cells are given by the $GhostElements section)
    for(std::size_t i = 0; i < 2 * ghostSize; i += 2)
      ghostTags.insert(ghostData[i]);
  }

  std::size_t numEntities[4] = {0, 0, 0, 0};
  if(binary) {
    if(fread(numEntities, sizeof(std::size_t), 4, fp) != 4) { return false; }
    if(swap) SwapBytes((char *)numEntities, sizeof(std::size_t), 4);
  }
  else {
    if(fscanf(fp, "%zu %zu %zu %zu", &numEntities[0], &numEntities[1],
              &numEntities[2], &numEntities[3]) != 4) {
      return false;
    }
  }

  int nume = numEntities[0] + numEntities[1] + numEntities[2] + numEntities[3];
  if(partition)
    Msg::Info("%d partition entit%s", nume, nume > 1 ? "ies" : "y");
  else
    Msg::Info("%d entit%s", nume, nume > 1 ? "ies" : "y");

  // offsets of the embedded entity tags in MSH 4.0 and 4.1 (see
  // readMSH4BoundingEntities)
  int maxTags[3] = {0, 0, 0};
  if(version >= 4.2)
    maxTags[0] = maxTags[1] = maxTags[2] = std::numeric_limits<int>::max();

  // (the partition entities are not created in the GEO internals, as the
  // other discrete entities are so that scripts can refer to them: a
  // partitioned mesh has as many of them as there are partitions, and
  // nothing refers to them there)
  msh4EntityIndex index(model, numEntities);
  for(int dim = 0; dim < 4; dim++) {
    for(std::size_t i = 0; i < numEntities[dim]; i++) {
      if(!readMSH4Entity(model, fp, binary, swap, version, partition, dim,
                         dim ? maxTags[dim - 1] : 0, index))
        return false;
    }
    if(dim < 3 && version < 4.2)
      maxTags[dim] = model->getMaxElementaryNumber(dim);
  }
  return true;
}

// skip the data of a block: n records of the given size in a binary file, or
// of the given number of lines in an ASCII file
static bool skipMSH4Block(FILE *fp, bool binary, std::size_t n,
                          std::size_t bytes, std::size_t lines)
{
  if(binary) return msh4Seek(fp, msh4Tell(fp) + (std::int64_t)(n * bytes));
  char buf[4096]; // (the end of the line of the block header first)
  for(std::size_t i = 0; i < n * lines + 1;) {
    if(!fgets(buf, sizeof(buf), fp)) return false;
    std::size_t l = strlen(buf);
    if(l && buf[l - 1] == '\n') i++;
  }
  return true;
}

static MVertex **readMSH4Nodes(GModel *const model, FILE *fp, bool binary,
                               bool &dense, std::size_t &totalNumRead,
                               std::size_t &maxNodeNum, bool swap,
                               double version)
{
  std::size_t numBlock = 0, minTag = 0, maxTag = 0;
  totalNumRead = 0;
  maxNodeNum = 0;

  if(binary) {
    std::size_t data[4];
    if(fread(data, sizeof(std::size_t), 4, fp) != 4) { return nullptr; }
    if(swap) SwapBytes((char *)data, sizeof(std::size_t), 4);
    numBlock = data[0];
    totalNumRead = data[1];
    minTag = data[2];
    maxTag = data[3];
  }
  else {
    if(version >= 4.1) {
      if(fscanf(fp, "%zu %zu %zu %zu", &numBlock, &totalNumRead, &minTag,
                &maxTag) != 4) {
        return nullptr;
      }
    }
    else {
      if(fscanf(fp, "%zu %zu", &numBlock, &totalNumRead) != 2) {
        return nullptr;
      }
    }
  }

  if(tooLargeCount(fp, totalNumRead)) {
    Msg::Error("Number of nodes %zu larger than what is left of the file",
               totalNumRead);
    return nullptr;
  }

  std::size_t nodeRead = 0;
  std::size_t minNodeNum = std::numeric_limits<std::size_t>::max();

  MVertex **verticesRead = new MVertex *[totalNumRead];

  Msg::Info("%zu node%s", totalNumRead, totalNumRead > 1 ? "s" : "");
  Msg::StartProgressMeter(totalNumRead);

  for(std::size_t i = 0; i < numBlock; i++) {
    int parametric = 0;
    int entityTag = 0, entityDim = 0;
    std::size_t numNodes = 0;

    if(binary) {
      int data[3];
      if(fread(data, sizeof(int), 3, fp) != 3) {
        delete[] verticesRead;
        return nullptr;
      }
      if(swap) SwapBytes((char *)data, sizeof(int), 3);
      entityDim = data[0];
      entityTag = data[1];
      parametric = data[2];

      if(fread(&numNodes, sizeof(std::size_t), 1, fp) != 1) {
        delete[] verticesRead;
        return nullptr;
      }
      if(swap) SwapBytes((char *)&numNodes, sizeof(std::size_t), 1);
    }
    else {
      if(version >= 4.1) {
        if(fscanf(fp, "%d %d %d %zu", &entityDim, &entityTag, &parametric,
                  &numNodes) != 4) {
          delete[] verticesRead;
          return nullptr;
        }
      }
      else {
        if(fscanf(fp, "%d %d %d %zu", &entityTag, &entityDim, &parametric,
                  &numNodes) != 4) {
          delete[] verticesRead;
          return nullptr;
        }
      }
    }

    GEntity *entity = model->getEntityByTag(entityDim, entityTag);
    if(!entity) {
      switch(entityDim) {
      case 0: {
        Msg::Info("Creating discrete point %d with %lu nodes.", entityTag,
                  numNodes);
        GVertex *gv = new discreteVertex(model, entityTag);
        GModel::current()->add(gv);
        entity = gv;
        break;
      }
      case 1: {
        Msg::Info("Creating discrete curve %d with %lu nodes.", entityTag,
                  numNodes);
        GEdge *ge = new discreteEdge(model, entityTag, nullptr, nullptr);
        GModel::current()->add(ge);
        entity = ge;
        break;
      }
      case 2: {
        Msg::Info("Creating discrete surface %d with %lu nodes.", entityTag,
                  numNodes);
        GFace *gf = new discreteFace(model, entityTag);
        GModel::current()->add(gf);
        entity = gf;
        break;
      }
      case 3: {
        Msg::Info("Creating discrete volume %d with %lu nodes.", entityTag,
                  numNodes);
        GRegion *gr = new discreteRegion(model, entityTag);
        GModel::current()->add(gr);
        entity = gr;
        break;
      }
      default: {
        Msg::Error("Invalid dimension %d to create discrete entity", entityDim);
        delete[] verticesRead;
        return nullptr;
      }
      }
    }

    std::size_t n = 3;
    if(parametric) n += entityDim;

    // (the nodes of the blocks are stored in the array sized by the header)
    if(tooLargeCount(fp, numNodes) ||
       numNodes > totalNumRead - nodeRead) {
      Msg::Error("Wrong number of nodes (%zu) in the block of entity %d of "
                 "dimension %d", numNodes, entityTag, entityDim);
      delete[] verticesRead;
      return nullptr;
    }

    std::vector<std::size_t> tags(numNodes);
    if(binary) {
      if(fread(&tags[0], sizeof(std::size_t), numNodes, fp) != numNodes) {
        delete[] verticesRead;
        return nullptr;
      }
      if(swap) SwapBytes((char *)&tags[0], sizeof(std::size_t), numNodes);
      std::vector<double> coord(n * numNodes);
      if(fread(&coord[0], sizeof(double), n * numNodes, fp) != n * numNodes) {
        delete[] verticesRead;
        return nullptr;
      }
      if(swap) SwapBytes((char *)&coord[0], sizeof(double), n * numNodes);
      // (the nodes of a large block are made by several threads)
      std::size_t minTag = minNodeNum, maxTag = maxNodeNum;
      int nthreads = CTX::instance()->numThreadsFor(numNodes, 100000);
#pragma omp parallel for schedule(static) num_threads(nthreads)                \
  reduction(min : minTag) reduction(max : maxTag)
      for(std::size_t j = 0; j < numNodes; j++) {
        MVertex *mv = nullptr;
        std::size_t tagNode = tags[j], k = n * j;
        if(n == 5) {
          mv = new MFaceVertex(coord[k], coord[k + 1], coord[k + 2], entity,
                               coord[k + 3], coord[k + 4], tagNode);
        }
        else if(n == 4) {
          mv = new MEdgeVertex(coord[k], coord[k + 1], coord[k + 2], entity,
                               coord[k + 3], tagNode);
        }
        else {
          mv =
            new MVertex(coord[k], coord[k + 1], coord[k + 2], entity, tagNode);
        }
        mv->setEntity(entity);
        minTag = std::min(minTag, tagNode);
        maxTag = std::max(maxTag, tagNode);
        verticesRead[nodeRead + j] = mv;
      }
      minNodeNum = minTag;
      maxNodeNum = maxTag;
      nodeRead += numNodes;
      if(totalNumRead > 100000)
        Msg::ProgressMeter(nodeRead, true, "Reading nodes");
    }
    else {
      if(version >= 4.1) {
        for(std::size_t j = 0; j < numNodes; j++) {
          if(fscanf(fp, "%zu", &tags[j]) != 1) {
            delete[] verticesRead;
            return nullptr;
          }
        }
      }
      for(std::size_t j = 0; j < numNodes; j++) {
        std::size_t tagNode = 0;
        if(version >= 4.1) { tagNode = tags[j]; }
        else {
          if(fscanf(fp, "%zu", &tagNode) != 1) {
            delete[] verticesRead;
            return nullptr;
          }
        }
        MVertex *mv = nullptr;
        if(n == 5) {
          double x, y, z, u, v;
          if(fscanf(fp, "%lf %lf %lf %lf %lf", &x, &y, &z, &u, &v) != 5) {
            delete[] verticesRead;
            return nullptr;
          }
          mv = new MFaceVertex(x, y, z, entity, u, v, tagNode);
        }
        else if(n == 4) {
          double x, y, z, u;
          if(fscanf(fp, "%lf %lf %lf %lf", &x, &y, &z, &u) != 4) {
            delete[] verticesRead;
            return nullptr;
          }
          mv = new MEdgeVertex(x, y, z, entity, u, tagNode);
        }
        else {
          double x, y, z;
          if(fscanf(fp, "%lf %lf %lf", &x, &y, &z) != 3) {
            delete[] verticesRead;
            return nullptr;
          }
          // discard extra parametric coordinates, as Gmsh does not use them
          for(std::size_t k = 3; k < n; k++) {
            double dummy;
            if(fscanf(fp, "%lf", &dummy) != 1) {
              delete[] verticesRead;
              return nullptr;
            }
          }
          mv = new MVertex(x, y, z, entity, tagNode);
        }
        mv->setEntity(entity);
        minNodeNum = std::min(minNodeNum, tagNode);
        maxNodeNum = std::max(maxNodeNum, tagNode);
        verticesRead[nodeRead] = mv;
        nodeRead++;
        if(totalNumRead > 100000 && progressDue(nodeRead, totalNumRead))
          Msg::ProgressMeter(nodeRead, true, "Reading nodes");
      }
    }
  }

  // the blocks can hold fewer nodes than the section header announces (files
  // written by other codes, which Gmsh 4 read): only the nodes read are kept
  if(nodeRead != totalNumRead) {
    Msg::Warning("Number of nodes reported in section header is wrong: "
                 "%zu != %zu", totalNumRead, nodeRead);
    totalNumRead = nodeRead;
  }

  if(version >= 4.1) { // consistency check
    if(minTag != minNodeNum || maxTag != maxNodeNum)
      Msg::Warning("Min/Max node tags reported in section header are wrong: "
                   "(%d/%d) != (%d/%d)",
                   minTag, maxTag, minNodeNum, maxNodeNum);
  }

  // if the vertex numbering is (fairly) dense, we fill the vector cache,
  // otherwise we fill the map cache
  if(minNodeNum == 1 && maxNodeNum == totalNumRead) {
    Msg::Debug("Vertex numbering is dense");
    dense = true;
  }
  else if(maxNodeNum < 10 * totalNumRead) {
    Msg::Debug(
      "Vertex numbering is fairly dense - still caching with a vector");
    dense = true;
  }
  else {
    Msg::Debug("Vertex numbering is not dense");
    dense = false;
  }

  return verticesRead;
}

// (the element type is dispatched once per chunk; the constructors of the
// first-order elements take the vertex pointers directly)
template <typename MakeElement>
static const std::size_t *makeFirstOrderChunk(
  GModel *const model, GEntity *entity, int numVert, std::size_t first,
  const std::size_t *data, std::size_t start, std::size_t end,
  std::pair<MElement *, GEntity *> *elementsRead, std::size_t &minNum,
  std::size_t &maxNum, MakeElement make)
{
  MVertex *vertices[8];
  const std::size_t stride = 1 + numVert;
  for(std::size_t j = start; j < end; j++) {
    const std::size_t *d = data + j * stride;
    int k = 0;
    for(; k < numVert; k++)
      if(!(vertices[k] = model->findMeshVertexByTag(d[k + 1]))) break;
    MElement *e = (k == numVert) ? make(vertices, d[0]) : nullptr;
    if(!e) return d;
    elementsRead[first + j] = std::make_pair(e, entity);
    minNum = std::min(minNum, d[0]);
    maxNum = std::max(maxNum, d[0]);
  }
  return nullptr;
}

static std::pair<MElement *, GEntity *> *
readMSH4Elements(GModel *const model, FILE *fp, bool binary, bool &dense,
                 std::size_t &totalNumRead, std::size_t &maxElementNum,
                 bool swap, double version, const std::set<int> &ghostTags)
{
  char str[10000]; // 1000 nodes for order 9 hex, 10 digits each
  std::size_t numBlock = 0, minTag = 0, maxTag = 0;
  totalNumRead = 0;
  maxElementNum = 0;
  if(binary) {
    std::size_t data[4];
    if(fread(data, sizeof(std::size_t), 4, fp) != 4) { return nullptr; }
    if(swap) SwapBytes((char *)data, sizeof(std::size_t), 4);
    numBlock = data[0];
    totalNumRead = data[1];
    minTag = data[2];
    maxTag = data[3];
  }
  else {
    if(version >= 4.1) {
      if(fscanf(fp, "%zu %zu %zu %zu", &numBlock, &totalNumRead, &minTag,
                &maxTag) != 4) {
        return nullptr;
      }
    }
    else {
      if(fscanf(fp, "%zu %zu", &numBlock, &totalNumRead) != 2) {
        return nullptr;
      }
    }
  }

  if(tooLargeCount(fp, totalNumRead)) {
    Msg::Error("Number of elements %zu larger than what is left of the file",
               totalNumRead);
    return nullptr;
  }

  std::size_t elementRead = 0;
  std::size_t minElementNum = std::numeric_limits<std::size_t>::max();

  std::pair<MElement *, GEntity *> *elementsRead =
    new std::pair<MElement *, GEntity *>[totalNumRead];
  Msg::Info("%zu element%s", totalNumRead, totalNumRead > 1 ? "s" : "");
  Msg::StartProgressMeter(totalNumRead);

  // In a binary file the blocks are read first, about 64 MB of them at a time,
  // and their elements made after by several threads, in chunks of at most
  // 4096 elements. The constructors of the elements of high order set the
  // order of the nodes they add, which several elements only share if they
  // have the same order.
  struct pendingBlock {
    GEntity *entity;
    int type, numVert;
    std::size_t first, offset, num;
  };
  std::vector<pendingBlock> pending;
  std::vector<std::size_t> pendingData;
  std::size_t made = 0;
  auto makePending = [&]() -> bool {
    // (a lookup that builds the caches of the model if need be, before the
    // threads read them)
    if(pendingData.size() > 1) model->getMeshVertexByTag(pendingData[1]);
    const std::size_t chunk = 4096;
    std::vector<std::pair<std::size_t, std::size_t> > chunks; // block, start
    std::size_t num = 0;
    for(std::size_t b = 0; b < pending.size(); b++) {
      for(std::size_t j = 0; j < pending[b].num; j += chunk)
        chunks.push_back(std::make_pair(b, j));
      num += pending[b].num;
    }
    std::size_t minNum = std::numeric_limits<std::size_t>::max(), maxNum = 0;
    std::atomic<bool> bad(false);
    const std::size_t *badData = nullptr;
    const pendingBlock *badBlock = nullptr;
#pragma omp parallel for schedule(dynamic)                                     \
  num_threads(CTX::instance()->numThreadsFor(num, 10000))                      \
  reduction(min : minNum) reduction(max : maxNum)
    for(std::size_t c = 0; c < chunks.size(); c++) {
      if(bad) continue;
      const pendingBlock &p = pending[chunks[c].first];
      std::size_t end = std::min(p.num, chunks[c].second + chunk);
      const std::size_t *data = &pendingData[p.offset];
      const std::size_t *badDataChunk = nullptr;
      switch(p.type) {
      case MSH_PNT:
        badDataChunk = makeFirstOrderChunk(
          model, p.entity, p.numVert, p.first, data, chunks[c].second, end,
          elementsRead, minNum, maxNum, [](MVertex **v, std::size_t num) {
            return new MPoint(v[0], num, 0);
          });
        break;
      case MSH_LIN_2:
        badDataChunk = makeFirstOrderChunk(
          model, p.entity, p.numVert, p.first, data, chunks[c].second, end,
          elementsRead, minNum, maxNum, [](MVertex **v, std::size_t num) {
            return new MLine(v[0], v[1], num, 0);
          });
        break;
      case MSH_TRI_3:
        badDataChunk = makeFirstOrderChunk(
          model, p.entity, p.numVert, p.first, data, chunks[c].second, end,
          elementsRead, minNum, maxNum, [](MVertex **v, std::size_t num) {
            return new MTriangle(v[0], v[1], v[2], num, 0);
          });
        break;
      case MSH_QUA_4:
        badDataChunk = makeFirstOrderChunk(
          model, p.entity, p.numVert, p.first, data, chunks[c].second, end,
          elementsRead, minNum, maxNum, [](MVertex **v, std::size_t num) {
            return new MQuadrangle(v[0], v[1], v[2], v[3], num, 0);
          });
        break;
      case MSH_TET_4:
        badDataChunk = makeFirstOrderChunk(
          model, p.entity, p.numVert, p.first, data, chunks[c].second, end,
          elementsRead, minNum, maxNum, [](MVertex **v, std::size_t num) {
            return new MTetrahedron(v[0], v[1], v[2], v[3], num, 0);
          });
        break;
      case MSH_HEX_8:
        badDataChunk = makeFirstOrderChunk(
          model, p.entity, p.numVert, p.first, data, chunks[c].second, end,
          elementsRead, minNum, maxNum, [](MVertex **v, std::size_t num) {
            return new MHexahedron(v[0], v[1], v[2], v[3], v[4], v[5], v[6],
                                   v[7], num, 0);
          });
        break;
      case MSH_PRI_6:
        badDataChunk = makeFirstOrderChunk(
          model, p.entity, p.numVert, p.first, data, chunks[c].second, end,
          elementsRead, minNum, maxNum, [](MVertex **v, std::size_t num) {
            return new MPrism(v[0], v[1], v[2], v[3], v[4], v[5], num, 0);
          });
        break;
      case MSH_PYR_5:
        badDataChunk = makeFirstOrderChunk(
          model, p.entity, p.numVert, p.first, data, chunks[c].second, end,
          elementsRead, minNum, maxNum, [](MVertex **v, std::size_t num) {
            return new MPyramid(v[0], v[1], v[2], v[3], v[4], num, 0);
          });
        break;
      default: {
        std::vector<MVertex *> vertices(p.numVert);
        MElementFactory factory;
        for(std::size_t j = chunks[c].second; j < end; j++) {
          const std::size_t *d = &pendingData[p.offset + j * (1 + p.numVert)];
          MElement *e = nullptr;
          int k = 0;
          for(; k < p.numVert; k++)
            if(!(vertices[k] = model->findMeshVertexByTag(d[k + 1]))) break;
          if(k == p.numVert)
            e = factory.create(p.type, vertices, d[0], 0, false, 0, nullptr);
          if(!e) {
            badDataChunk = d;
            break;
          }
          elementsRead[p.first + j] = std::make_pair(e, p.entity);
          minNum = std::min(minNum, d[0]);
          maxNum = std::max(maxNum, d[0]);
        }
      }
      }
      if(badDataChunk) {
#pragma omp critical
        if(!bad) {
          badData = badDataChunk;
          badBlock = &p;
          bad = true;
        }
      }
    }
    if(bad) {
      for(int k = 0; k < badBlock->numVert; k++) {
        if(!model->findMeshVertexByTag(badData[k + 1])) {
          Msg::Error("Unknown node %zu in element %zu in entity %d %d and "
                     "element type %d",
                     badData[k + 1], badData[0], badBlock->entity->dim(),
                     badBlock->entity->tag(), badBlock->type);
          return false;
        }
      }
      Msg::Error("Could not create element %zu of type %d", badData[0],
                 badBlock->type);
      return false;
    }
    minElementNum = std::min(minElementNum, minNum);
    maxElementNum = std::max(maxElementNum, maxNum);
    made += num;
    if(totalNumRead > 100000) Msg::ProgressMeter(made, true, "Reading elements");
    pending.clear();
    pendingData.clear();
    return true;
  };

  for(std::size_t i = 0; i < numBlock; i++) {
    int entityTag = 0, entityDim = 0, elmType = 0;
    std::size_t numElements = 0;

    if(binary) {
      int data[3];
      if(fread(data, sizeof(int), 3, fp) != 3) {
        delete[] elementsRead;
        return nullptr;
      }
      if(swap) SwapBytes((char *)data, sizeof(int), 3);
      entityDim = data[0];
      entityTag = data[1];
      elmType = data[2];

      if(fread(&numElements, sizeof(std::size_t), 1, fp) != 1) {
        delete[] elementsRead;
        return nullptr;
      }
      if(swap) SwapBytes((char *)&numElements, sizeof(std::size_t), 1);
    }
    else {
      if(version >= 4.1) {
        if(fscanf(fp, "%d %d %d %zu", &entityDim, &entityTag, &elmType,
                  &numElements) != 4) {
          delete[] elementsRead;
          return nullptr;
        }
      }
      else {
        if(fscanf(fp, "%d %d %d %zu", &entityTag, &entityDim, &elmType,
                  &numElements) != 4) {
          delete[] elementsRead;
          return nullptr;
        }
      }
    }

    if(elmType == MSH_POLYG_ || elmType == MSH_POLYH_) {
      Msg::Error("Element type %d is a polytope: define it in $Polytopes "
                 "instead of $Elements", elmType);
      delete[] elementsRead;
      return nullptr;
    }

    GEntity *entity = model->getEntityByTag(entityDim, entityTag);
    // (the ghost entities of the files of older versions)
    if(!entity && ghostTags.count(entityTag)) {
      if(!skipMSH4Block(
           fp, binary, numElements,
           (1 + MElement::getInfoMSH(elmType)) * sizeof(std::size_t), 1)) {
        delete[] elementsRead;
        return nullptr;
      }
      continue;
    }
    if(!entity) {
      Msg::Error("Unknown entity %d of dimension %d", entityTag, entityDim);
      delete[] elementsRead;
      return nullptr;
    }
    // (the elements of the blocks are stored in the array sized by the header)
    if(tooLargeCount(fp, numElements) ||
       numElements > totalNumRead - elementRead) {
      Msg::Error("Wrong number of elements (%zu) in the block of entity %d of "
                 "dimension %d", numElements, entityTag, entityDim);
      delete[] elementsRead;
      return nullptr;
    }

    const int numVertPerElm = MElement::getInfoMSH(elmType);
    if(binary) {
      // (a large block is read in pieces of about 64 MB, so that the memory
      // stays bounded and the progress meter moves)
      const std::size_t n = 1 + numVertPerElm, maxData = 1 << 23;
      std::size_t left = numElements;
      while(left) {
        std::size_t offset = pendingData.size();
        std::size_t room = (offset < maxData) ? (maxData - offset) / n : 0;
        std::size_t num = std::min(left, std::max<std::size_t>(1, room));
        pendingData.resize(offset + num * n);
        if(fread(&pendingData[offset], sizeof(std::size_t), num * n, fp) !=
           num * n) {
          delete[] elementsRead;
          return nullptr;
        }
        if(swap)
          SwapBytes((char *)&pendingData[offset], sizeof(std::size_t),
                    num * n);
        left -= num;
        pending.push_back(
          {entity, elmType, numVertPerElm, elementRead, offset, num});
        elementRead += num;
        if(pendingData.size() >= maxData && !makePending()) {
          delete[] elementsRead;
          return nullptr;
        }
      }
    }
    else {
      for(std::size_t j = 0; j < numElements; j++) {
        std::size_t elmTag = 0;
        if(fscanf(fp, "%zu", &elmTag) != 1) {
          delete[] elementsRead;
          return nullptr;
        }

        // We read all node tags with a single fread() to improve
        // performance. Beware that this assumes that all node tags are on a
        // single line, which is not required by the MSH4 specification - we
        // might need to revert to multiple fscanf() calls instead (see
        // e.g. #2724)
        if(!fgets(str, sizeof(str), fp)) {
          delete[] elementsRead;
          return nullptr;
        }

        std::vector<MVertex *> vertices(numVertPerElm, (MVertex *)nullptr);

        for(int k = 0; k < numVertPerElm; k++) {
          std::size_t vertexTag = 0;
          if(k != numVertPerElm - 1) {
            if(sscanf(str, "%zu %[0-9- ]", &vertexTag, str) != 2) {
              delete[] elementsRead;
              return nullptr;
            }
          }
          else {
            if(sscanf(str, "%zu", &vertexTag) != 1) {
              delete[] elementsRead;
              return nullptr;
            }
          }

          vertices[k] = model->getMeshVertexByTag(vertexTag);
          if(!vertices[k]) {
            auto parts = getEntityPartition(entity, false);
            std::string partitionInfo = "";
            if(!parts.empty()) {
              partitionInfo = " (partitions:";
              for(auto p : parts) partitionInfo += " " + std::to_string(p);
              partitionInfo += ")";
            }
            Msg::Error(
              "Unknown node %zu in element %zu in entity %d %d and elementType "
              "%d: entity type is %s%s",
              vertexTag, elmTag, entityDim, entityTag, elmType,
              entity->getTypeString().c_str(), partitionInfo.c_str());
            delete[] elementsRead;
            return nullptr;
          }
        }

        MElementFactory elementFactory;
        MElement *element = elementFactory.create(
          elmType, vertices, elmTag, 0, false, 0, nullptr);
        if(!element) {
          Msg::Error("Could not create element %zu of type %d", elmTag,
                     elmType);
          delete[] elementsRead;
          return nullptr;
        }

        minElementNum = std::min(minElementNum, elmTag);
        maxElementNum = std::max(maxElementNum, elmTag);

        elementsRead[elementRead] = std::make_pair(element, entity);
        elementRead++;

        if(totalNumRead > 100000 && progressDue(elementRead, totalNumRead))
          Msg::ProgressMeter(elementRead, true, "Reading elements");
      }
    }
  }
  if(!makePending()) {
    delete[] elementsRead;
    return nullptr;
  }
  // (as for the nodes: only the elements read are kept)
  if(elementRead != totalNumRead) {
    Msg::Warning("Number of elements reported in section header is wrong: "
                 "%zu != %zu", totalNumRead, elementRead);
    totalNumRead = elementRead;
  }
  // (the element constructors of several threads may leave a smaller one)
  GModel::current()->setMaxElementNumber(maxElementNum);

  // if the vertex numbering is dense, we fill the vector cache, otherwise we
  // fill the map cache
  if(minElementNum == 1 && maxElementNum == totalNumRead) {
    Msg::Debug("Element numbering is dense");
    dense = true;
  }
  else if(maxElementNum < 10 * totalNumRead) {
    Msg::Debug(
      "Element numbering is fairly dense - still caching with a vector");
    dense = true;
  }
  else {
    Msg::Debug("Element numbering is not dense");
    dense = false;
  }

  return elementsRead;
}

static bool readMSH4SizeT(FILE *fp, bool binary, bool swap, std::size_t &v)
{
  if(binary) {
    if(fread(&v, sizeof(std::size_t), 1, fp) != 1) return false;
    if(swap) SwapBytes((char *)&v, sizeof(std::size_t), 1);
    return true;
  }
  return fscanf(fp, "%zu", &v) == 1;
}

// What is left of the file, in bytes: no count read from it can be larger
// (each value takes at least a byte), which is checked before allocating.
static bool readMSH4SizeTs(FILE *fp, bool binary, bool swap, std::size_t n,
                           std::vector<std::size_t> &v)
{
  if(tooLargeCount(fp, n)) {
    Msg::Error("Count %zu larger than what is left of the file", n);
    return false;
  }
  v.resize(n);
  if(!n) return true;
  if(binary) {
    if(fread(&v[0], sizeof(std::size_t), n, fp) != n) return false;
    if(swap) SwapBytes((char *)&v[0], sizeof(std::size_t), n);
    return true;
  }
  for(std::size_t i = 0; i < n; i++)
    if(fscanf(fp, "%zu", &v[i]) != 1) return false;
  return true;
}

// A polytope from its record of n values (see readMSH4Polytopes()), or
// nullptr with the error; the nodes are looked up without filling the caches
// of the model, as several threads do this at once
static MElement *makeMSH4Polytope(GModel *model, int elmType,
                                  const std::size_t *d, std::size_t n,
                                  std::vector<MVertex *> &polygons,
                                  std::vector<int> &polygonStarts,
                                  std::vector<MVertex *> &simplices,
                                  std::string &error)
{
  std::size_t pos = 0;
  auto next = [&](std::size_t &v) {
    if(pos >= n) return false;
    v = d[pos++];
    return true;
  };
  auto nodes = [&](std::size_t num, std::vector<MVertex *> &v) {
    if(num > n - pos) return false;
    for(std::size_t k = 0; k < num; k++) {
      MVertex *mv = model->findMeshVertexByTag(d[pos++]);
      if(!mv) {
        error = "Unknown node " + std::to_string(d[pos - 1]) + " in element " +
                std::to_string(d[0]);
        return false;
      }
      v.push_back(mv);
    }
    return true;
  };
  polygons.clear();
  simplices.clear();
  polygonStarts.assign(1, 0);
  std::size_t tag = 0, numPolygons = 1, numSimplices = 0;
  bool ok = next(tag) && (elmType == MSH_POLYG_ || next(numPolygons));
  for(std::size_t k = 0; ok && k < numPolygons; k++) {
    std::size_t numNodes = 0;
    ok = next(numNodes) && nodes(numNodes, polygons);
    polygonStarts.push_back((int)polygons.size());
  }
  ok = ok && next(numSimplices) &&
       nodes(numSimplices * (elmType == MSH_POLYG_ ? 3 : 4), simplices) &&
       pos == n;
  if(!ok) {
    if(error.empty())
      error = "Malformed record of element " + std::to_string(n ? d[0] : 0);
    return nullptr;
  }
  MElementFactory factory;
  MElement *e = factory.create(elmType, polygons, tag, 0, false, 0, nullptr);
  if(!e) {
    error = "Could not create element " + std::to_string(tag);
    return nullptr;
  }
  if(elmType == MSH_POLYG_)
    static_cast<MPolygon *>(e)->setTriangles(simplices);
  else
    static_cast<MPolyhedron *>(e)->setPolygonsAndTetrahedra(
      polygons, polygonStarts, simplices);
  return e;
}

// As in $Elements, the type in the block header fixes the shape of the
// records. As their size varies, a block starts with where each of its
// records starts in its values (numPolytopes + 1 offsets, counted in size_t
// values from the first record, the last one being their total), so that any
// range of records can be read without the ones before it. A polygon is
// `elementTag numNodes nodeTag ...`, a polyhedron `elementTag numFaces` then
// `numNodes nodeTag ...` for each face. Both end with `numSimplices nodeTag
// ...`, the optional sub-triangulation or sub-tetrahedralization, whose nodes
// need not be nodes of the polygon or of the faces: those are the hanging or
// interior nodes. The records are read about 64 MB at a time, and their
// polytopes made by several threads.
static std::pair<MElement *, GEntity *> *
readMSH4Polytopes(GModel *const model, FILE *fp, bool binary, bool &dense,
                  std::size_t &totalNumRead, std::size_t &maxElementNum,
                  bool swap, double version)
{
  std::size_t numBlock = 0, minTag = 0, maxTag = 0;
  totalNumRead = 0;
  maxElementNum = 0;

  if(binary) {
    std::size_t data[4];
    if(fread(data, sizeof(std::size_t), 4, fp) != 4) return nullptr;
    if(swap) SwapBytes((char *)data, sizeof(std::size_t), 4);
    numBlock = data[0];
    totalNumRead = data[1];
    minTag = data[2];
    maxTag = data[3];
  }
  else {
    if(fscanf(fp, "%zu %zu %zu %zu", &numBlock, &totalNumRead, &minTag,
              &maxTag) != 4)
      return nullptr;
  }

  std::size_t elementRead = 0;
  std::size_t minElementNum = std::numeric_limits<std::size_t>::max();

  if(tooLargeCount(fp, totalNumRead)) {
    Msg::Error("More polytopes in the section header than the file can hold");
    return nullptr;
  }
  std::pair<MElement *, GEntity *> *elementsRead =
    new std::pair<MElement *, GEntity *>[totalNumRead];
  Msg::StartProgressMeter(totalNumRead);

  auto fail = [&]() -> std::pair<MElement *, GEntity *> * {
    delete[] elementsRead;
    return nullptr;
  };

  for(std::size_t i = 0; i < numBlock; i++) {
    int entityTag = 0, entityDim = 0, elmType = 0;
    std::size_t numElements = 0;

    if(binary) {
      int data[3];
      if(fread(data, sizeof(int), 3, fp) != 3) return fail();
      if(swap) SwapBytes((char *)data, sizeof(int), 3);
      entityDim = data[0];
      entityTag = data[1];
      elmType = data[2];
      if(fread(&numElements, sizeof(std::size_t), 1, fp) != 1) return fail();
      if(swap) SwapBytes((char *)&numElements, sizeof(std::size_t), 1);
    }
    else {
      if(fscanf(fp, "%d %d %d %zu", &entityDim, &entityTag, &elmType,
                &numElements) != 4)
        return fail();
    }

    if(elmType != MSH_POLYG_ && elmType != MSH_POLYH_) {
      Msg::Error("Element type %d is not a polytope: define it in $Elements "
                 "instead of $Polytopes", elmType);
      return fail();
    }
    if(numElements > totalNumRead - elementRead) {
      Msg::Error("More polytopes in the blocks than in the section header");
      return fail();
    }

    GEntity *entity = model->getEntityByTag(entityDim, entityTag);
    if(!entity) {
      Msg::Error("Unknown entity %d of dimension %d", entityTag, entityDim);
      return fail();
    }
    std::vector<std::size_t> offsets;
    if(!readMSH4SizeTs(fp, binary, swap, numElements + 1, offsets))
      return fail();
    for(std::size_t j = 0; j < numElements; j++) {
      if(offsets[j + 1] < offsets[j]) {
        Msg::Error("Decreasing offsets in the polytopes of entity %d %d",
                   entityDim, entityTag);
        return fail();
      }
    }

    // the polytopes first to last (excluded), from their records in values
    std::vector<std::size_t> values;
    auto make = [&](std::size_t first, std::size_t last) {
      std::size_t base = offsets[first];
      // (a lookup that builds the caches of the model if need be, before the
      // threads read them)
      std::size_t k = (elmType == MSH_POLYG_) ? 2 : 3;
      if(offsets[first + 1] - base > k) model->getMeshVertexByTag(values[k]);
      const std::size_t chunk = 1024, num = last - first;
      std::size_t minNum = std::numeric_limits<std::size_t>::max(), maxNum = 0;
      std::atomic<bool> bad(false);
      std::string error;
#pragma omp parallel for schedule(dynamic)                                     \
  num_threads(CTX::instance()->numThreadsFor(num, 10000))                      \
  reduction(min : minNum) reduction(max : maxNum)
      for(std::size_t c = 0; c < num; c += chunk) {
        if(bad) continue;
        std::vector<MVertex *> polygons, simplices;
        std::vector<int> polygonStarts;
        for(std::size_t j = first + c; j < first + std::min(num, c + chunk);
            j++) {
          std::string err;
          MElement *e =
            makeMSH4Polytope(model, elmType, &values[offsets[j] - base],
                             offsets[j + 1] - offsets[j], polygons,
                             polygonStarts, simplices, err);
          if(!e) {
#pragma omp critical
            if(!bad) {
              error = err;
              bad = true;
            }
            break;
          }
          elementsRead[elementRead + j] = std::make_pair(e, entity);
          minNum = std::min(minNum, e->getNum());
          maxNum = std::max(maxNum, e->getNum());
        }
      }
      if(bad) {
        Msg::Error("%s in entity %d %d and element type %d", error.c_str(),
                   entityDim, entityTag, elmType);
        return false;
      }
      minElementNum = std::min(minElementNum, minNum);
      maxElementNum = std::max(maxElementNum, maxNum);
      return true;
    };

    for(std::size_t first = 0; first < numElements;) {
      std::size_t last = first + 1;
      while(last < numElements &&
            offsets[last + 1] - offsets[first] <= (std::size_t)1 << 23)
        last++;
      if(!readMSH4SizeTs(fp, binary, swap, offsets[last] - offsets[first],
                         values) ||
         !make(first, last))
        return fail();
      first = last;
      if(totalNumRead > 100000)
        Msg::ProgressMeter(elementRead + last, true, "Reading elements");
    }
    elementRead += numElements;
  }
  if(elementRead != totalNumRead) {
    Msg::Error("Fewer polytopes in the blocks than in the section header");
    return fail();
  }
  // (the element constructors of several threads may leave a smaller one)
  GModel::current()->setMaxElementNumber(maxElementNum);

  // if the vertex numbering is dense, we fill the vector cache, otherwise we
  // fill the map cache
  if(minElementNum == 1 && maxElementNum == totalNumRead) {
    Msg::Debug("Element numbering is dense");
    dense = true;
  }
  else if(maxElementNum < 10 * totalNumRead) {
    Msg::Debug(
      "Element numbering is fairly dense - still caching with a vector");
    dense = true;
  }
  else {
    Msg::Debug("Element numbering is not dense");
    dense = false;
  }

  return elementsRead;
}

// The periodic links: those whose entities are not in the model are read and
// skipped
static bool readMSH4PeriodicNodes(GModel *const model, FILE *fp, bool binary,
                                  bool swap, double version)
{
  std::size_t numPeriodicLinks = 0;
  if(binary) {
    if(fread(&numPeriodicLinks, sizeof(std::size_t), 1, fp) != 1) {
      return false;
    }
    if(swap) SwapBytes((char *)&numPeriodicLinks, sizeof(std::size_t), 1);
  }
  else {
    if(fscanf(fp, "%zu", &numPeriodicLinks) != 1) { return false; }
  }

  for(std::size_t i = 0; i < numPeriodicLinks; i++) {
    int slaveDim = 0, slaveTag = 0, masterTag = 0;

    if(binary) {
      int data[3];
      if(fread(data, sizeof(int), 3, fp) != 3) { return false; }
      if(swap) SwapBytes((char *)data, sizeof(int), 3);
      slaveDim = data[0];
      slaveTag = data[1];
      masterTag = data[2];
    }
    else {
      if(fscanf(fp, "%d %d %d", &slaveDim, &slaveTag, &masterTag) != 3) {
        return false;
      }
    }

    GEntity *slave = nullptr, *master = nullptr;
    switch(slaveDim) {
    case 0:
      slave = model->getVertexByTag(slaveTag);
      master = model->getVertexByTag(masterTag);
      break;
    case 1:
      slave = model->getEdgeByTag(slaveTag);
      master = model->getEdgeByTag(masterTag);
      break;
    case 2:
      slave = model->getFaceByTag(slaveTag);
      master = model->getFaceByTag(masterTag);
      break;
    }

    if(!slave)
      Msg::Info("Could not find periodic entity %d of dimension %d", slaveTag,
                slaveDim);
    else if(!master)
      Msg::Info("Could not find periodic source entity %d of dimension %d",
                masterTag, slaveDim);
    const bool link = slave && master; // (else the link is skipped)

    // the corresponding nodes not given in the file are found from the
    // transformation, except for partition entities: all their nodes are
    // given, and their boundaries need not match those of their master
    const bool findNodes = link && !slave->getParentEntity();
    auto setMaster = [&](const std::vector<double> *tfo) {
      if(!link) return;
      if(tfo)
        slave->setMeshMaster(master, *tfo, findNodes);
      else
        slave->setMeshMaster(master);
    };

    std::size_t correspondingVertexSize = 0;
    if(binary) {
      std::size_t numAffine;
      if(fread(&numAffine, sizeof(std::size_t), 1, fp) != 1) { return false; }
      if(swap) SwapBytes((char *)&numAffine, sizeof(std::size_t), 1);
      if(numAffine) {
        std::vector<double> tfo(numAffine);
        if(fread(&tfo[0], sizeof(double), numAffine, fp) != numAffine) {
          return false;
        }
        if(swap) SwapBytes((char *)&tfo[0], sizeof(double), numAffine);
        setMaster(&tfo);
      }
      else {
        setMaster(nullptr);
      }
      if(fread(&correspondingVertexSize, sizeof(std::size_t), 1, fp) != 1) {
        return false;
      }
      if(swap)
        SwapBytes((char *)&correspondingVertexSize, sizeof(std::size_t), 1);
    }
    else {
      if(version >= 4.1) {
        std::size_t numAffine = 0;
        if(fscanf(fp, "%zu", &numAffine) != 1) { return false; }
        if(numAffine) {
          std::vector<double> tfo(numAffine);
          for(std::size_t i = 0; i < numAffine; i++) {
            if(fscanf(fp, "%lf", &tfo[i]) != 1) { return false; }
          }
          setMaster(&tfo);
        }
        else {
          setMaster(nullptr);
        }
        if(fscanf(fp, "%zu", &correspondingVertexSize) != 1) { return false; }
      }
      else {
        char affine[256];
        if(fscanf(fp, "%255s", affine) != 1) { return false; }
        if(!strncmp(affine, "Affine", 6)) {
          if(!fgets(affine, sizeof(affine), fp)) { return false; }
          std::vector<double> tfo(16);
          if(sscanf(affine,
                    "%lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf "
                    "%lf %lf %lf %lf",
                    &tfo[0], &tfo[1], &tfo[2], &tfo[3], &tfo[4], &tfo[5],
                    &tfo[6], &tfo[7], &tfo[8], &tfo[9], &tfo[10], &tfo[11],
                    &tfo[12], &tfo[13], &tfo[14], &tfo[15]) != 16) {
            return false;
          }
          setMaster(&tfo);
          if(fscanf(fp, "%zu", &correspondingVertexSize) != 1) { return false; }
        }
        else {
          setMaster(nullptr);
          if(sscanf(affine, "%zu", &correspondingVertexSize) != 1) {
            return false;
          }
        }
      }
    }

    for(std::size_t j = 0; j < correspondingVertexSize; j++) {
      std::size_t v1 = 0, v2 = 0;
      if(binary) {
        std::size_t data[2];
        if(fread(data, sizeof(std::size_t), 2, fp) != 2) { return false; }
        if(swap) SwapBytes((char *)data, sizeof(std::size_t), 2);
        v1 = data[0];
        v2 = data[1];
      }
      else {
        if(fscanf(fp, "%zu %zu", &v1, &v2) != 2) { return false; }
      }
      MVertex *mv1 = model->getMeshVertexByTag(v1);
      MVertex *mv2 = model->getMeshVertexByTag(v2);

      if(link && mv1 && mv2) { slave->correspondingVertices[mv1] = mv2; }
      else if(link) {
        if(!mv1) { Msg::Info("Could not find periodic node %d", v1); }
        else if(!mv2) {
          Msg::Info("Could not find periodic node %d", v2);
        }
      }
    }
  }
  return true;
}

// The ghost elements: in MSH 4.2, in blocks of the elements of a partition that
// are ghosts in another, `numBlocks numGhostElements`, then for each block
// `partitionTag ghostPartitionTag numElementsInBlock` and the element tags;
// before, each element with its partition and the partitions where it is a
// ghost. f(tag, partition, ghostPartition) is called for each element and
// each partition where it is a ghost.
template <class F>
static bool readMSH4GhostElements(FILE *fp, bool binary, bool swap,
                                  double version, F f)
{
  if(version >= 4.2) {
    std::vector<std::size_t> header, tags;
    if(!readMSH4SizeTs(fp, binary, swap, 2, header)) return false;
    for(std::size_t b = 0; b < header[0]; b++) {
      int part[2] = {0, 0}; // partitionTag ghostPartitionTag
      if(binary) {
        if(fread(part, sizeof(int), 2, fp) != 2) return false;
        if(swap) SwapBytes((char *)part, sizeof(int), 2);
      }
      else if(fscanf(fp, "%d %d", &part[0], &part[1]) != 2) {
        return false;
      }
      std::size_t num = 0;
      if(!readMSH4SizeT(fp, binary, swap, num)) return false;
      if(!readMSH4SizeTs(fp, binary, swap, num, tags)) return false;
      for(std::size_t tag : tags) f(tag, part[0], part[1]);
    }
    return true;
  }
  std::size_t numGhostCells = 0;
  if(!readMSH4SizeT(fp, binary, swap, numGhostCells)) return false;
  for(std::size_t i = 0; i < numGhostCells; i++) {
    std::size_t elmTag = 0, numGhostPartitions = 0;
    int partNum = 0;
    if(binary) {
      if(fread(&elmTag, sizeof(std::size_t), 1, fp) != 1) return false;
      if(fread(&partNum, sizeof(int), 1, fp) != 1) return false;
      if(fread(&numGhostPartitions, sizeof(std::size_t), 1, fp) != 1)
        return false;
      if(swap) {
        SwapBytes((char *)&elmTag, sizeof(std::size_t), 1);
        SwapBytes((char *)&partNum, sizeof(int), 1);
        SwapBytes((char *)&numGhostPartitions, sizeof(std::size_t), 1);
      }
    }
    else if(fscanf(fp, "%zu %d %zu", &elmTag, &partNum, &numGhostPartitions) !=
            3) {
      return false;
    }
    for(std::size_t j = 0; j < numGhostPartitions; j++) {
      int ghostPartition = 0;
      if(binary) {
        if(fread(&ghostPartition, sizeof(int), 1, fp) != 1) return false;
        if(swap) SwapBytes((char *)&ghostPartition, sizeof(int), 1);
      }
      else if(fscanf(fp, "%d", &ghostPartition) != 1) {
        return false;
      }
      f(elmTag, partNum, ghostPartition);
    }
  }
  return true;
}

static bool readMSH4Parametrizations(GModel *const model, FILE *fp, bool binary)
{
  if(CTX::instance()->mesh.ignoreParametrizationMsh4) return true;

  std::size_t nParamE, nParamF;

  if(binary) {
    if(fread(&nParamE, sizeof(std::size_t), 1, fp) != 1) { return false; }
    if(fread(&nParamF, sizeof(std::size_t), 1, fp) != 1) { return false; }
  }
  else {
    if(fscanf(fp, "%zu %zu", &nParamE, &nParamF) != 2) { return false; }
  }

  // only report surface parametrizations
  Msg::Info("%zu parametrization%s", nParamF, nParamF > 1 ? "s" : "");
  Msg::StartProgressMeter(nParamF);

  for(std::size_t edge = 0; edge < nParamE; edge++) {
    int tag;
    if(binary) {
      if(fread(&tag, sizeof(int), 1, fp) != 1) { return false; }
    }
    else {
      if(fscanf(fp, "%d", &tag) != 1) { return false; }
    }
    GEdge *ge = model->getEdgeByTag(tag);
    if(ge) {
      discreteEdge *de = dynamic_cast<discreteEdge *>(ge);
      if(de) {
        if(!de->readParametrization(fp, binary)) return false;
      }
    }
  }

  for(std::size_t face = 0; face < nParamF; face++) {
    int tag;
    if(binary) {
      if(fread(&tag, sizeof(int), 1, fp) != 1) { return false; }
    }
    else {
      if(fscanf(fp, "%d", &tag) != 1) { return false; }
    }
    GFace *gf = model->getFaceByTag(tag);
    if(gf) {
      discreteFace *df = dynamic_cast<discreteFace *>(gf);
      if(df) {
        if(!df->readParametrization(fp, binary)) return false;
      }
    }
    Msg::ProgressMeter(face, true, "Processing parametrizations");
  }

  Msg::StopProgressMeter();

  return true;
}

template <int dim>
static bool readMSH4Overlaps(GModel *const model, FILE *fp, bool binary)
{
  size_t numManagers = 0;
  if(binary) {
    if(fread(&numManagers, sizeof(size_t), 1, fp) != 1) { return false; }
  }
  else {
    if(fscanf(fp, "%zu", &numManagers) != 1) { return false; }
  }
  Msg::Info("Reading %zu overlap manager%s of dim %d", numManagers,
            numManagers > 1 ? "s" : "", dim);

  for(size_t m = 0; m < numManagers; m++) {
    int mgrTag, mgrLayers;
    size_t nOverlaps = 0;
    if(binary) {
      if(fread(&mgrTag, sizeof(int), 1, fp) != 1) { return false; }
      if(fread(&mgrLayers, sizeof(int), 1, fp) != 1) { return false; }
      if(fread(&nOverlaps, sizeof(size_t), 1, fp) != 1) { return false; }
    }
    else {
      if(fscanf(fp, "%d %d %zu", &mgrTag, &mgrLayers, &nOverlaps) != 3) {
        return false;
      }
    }

    // Find or create the manager with this tag
    OverlapManager *mgr = model->getOverlapManagerByTag(mgrTag);
    if(!mgr) {
      mgr = model->createOverlapManagerWithTag(mgrTag, mgrLayers);
      if(!mgr) return false;
    }

    for(size_t k = 0; k < nOverlaps; k++) {
      int tag, coveredTag, partition;
      size_t numElements = 0;
      if(binary) {
        if(fread(&tag, sizeof(int), 1, fp) != 1) { return false; }
        if(fread(&coveredTag, sizeof(int), 1, fp) != 1) { return false; }
        if(fread(&partition, sizeof(int), 1, fp) != 1) { return false; }
        if(fread(&numElements, sizeof(size_t), 1, fp) != 1) { return false; }
      }
      else {
        if(fscanf(fp, "%d %d %d %zu", &tag, &coveredTag, &partition,
                  &numElements) != 4) {
          return false;
        }
      }
      GEntity *coveredEntity = model->getEntityByTag(dim, coveredTag);
      if(!coveredEntity) {
        Msg::Error("Could not find %dD entity %d in volume overlap", dim,
                   coveredTag);
        return false;
      }
      auto covered =
        dynamic_cast<typename EntityTraits<dim>::PartitionEntity *>(
          coveredEntity);
      if(!covered) {
        Msg::Error("Could not cast %dD entity %d in volume overlap. "
                   "It is of type %s",
                   dim, coveredTag, coveredEntity->getTypeString().c_str());
        return false;
      }

      auto foundEntity = model->getEntityByTag(dim, tag);
      auto existing =
        dynamic_cast<typename EntityTraits<dim>::OverlapEntity *>(foundEntity);

      // If an overlap exists with correct covered entity and partition,
      // we assume it was already loaded and its elements can be skipped.
      const bool reread = existing && existing->getCovered() == covered &&
                          existing->owningPartition() == partition;
      typename EntityTraits<dim>::OverlapEntity *overlapEntity = existing;
      if(!reread) {
        if(foundEntity) {
          // Tag taken by a non-overlap entity
          // or an overlap with wrong covered entity or partition.
          Msg::Error("Volume overlap with tag %d already exists in model, "
                     "and is of type %s",
                     tag, foundEntity->getTypeString().c_str());
          return false;
        }
        overlapEntity = new typename EntityTraits<dim>::OverlapEntity(
          model, covered, partition);
        overlapEntity->setTag(tag);

        if(!model->add(overlapEntity)) {
          Msg::Error("Could not add volume overlap with tag %d to model", tag);
          delete overlapEntity;
          return false;
        }
        mgr->addOverlap(overlapEntity);
      }

      std::vector<size_t> elementTags(numElements);
      if(binary) {
        if(fread(elementTags.data(), sizeof(size_t), numElements, fp) !=
           numElements) {
          return false;
        }
      }
      else {
        for(auto &elementTag : elementTags) {
          if(fscanf(fp, "%zu", &elementTag) != 1) { return false; }
        }
      }
      // Refill an overlap emptied by clearing the mesh since it was read
      if(reread && overlapEntity->getNumMeshElements()) continue;

      for(size_t elementTag : elementTags) {
        MElement *element = model->getMeshElementByTag(elementTag);

        if(!element) {
          Msg::Warning("Couldn't find an element, rebuilding the cache...");
          model->rebuildMeshElementCache();
          element = model->getMeshElementByTag(elementTag);
          if(!element) {
            Msg::Error(
              "Unknown element %zu in volume overlap %d of dimension %d",
              elementTag, tag, dim);
            return false;
          }
        }
        overlapEntity->addElement(element);
      }
    }
  }
  return true;
}

template <int dim>
static bool readMSH4OverlapBoundaries(GModel *const model, FILE *fp,
                                      bool binary)
{
  size_t numManagers = 0;
  if(binary) {
    if(fread(&numManagers, sizeof(size_t), 1, fp) != 1) { return false; }
  }
  else {
    if(fscanf(fp, "%zu", &numManagers) != 1) { return false; }
  }

  for(size_t m = 0; m < numManagers; m++) {
    int mgrTag;
    size_t numGlobalEntities = 0;
    if(binary) {
      if(fread(&mgrTag, sizeof(int), 1, fp) != 1) { return false; }
      if(fread(&numGlobalEntities, sizeof(size_t), 1, fp) != 1) {
        return false;
      }
    }
    else {
      if(fscanf(fp, "%d %zu", &mgrTag, &numGlobalEntities) != 2) {
        return false;
      }
    }

    OverlapManager *mgr = model->getOverlapManagerByTag(mgrTag);
    if(!mgr) {
      Msg::Error("readMSH4OverlapBoundaries: no manager with tag %d", mgrTag);
      return false;
    }

    for(size_t k = 0; k < numGlobalEntities; ++k) {
      int dimOfEntity, tag;
      size_t numBoundaryEntities;
      if(binary) {
        if(fread(&dimOfEntity, sizeof(int), 1, fp) != 1) { return false; }
        if(fread(&tag, sizeof(int), 1, fp) != 1) { return false; }
        if(fread(&numBoundaryEntities, sizeof(size_t), 1, fp) != 1) {
          return false;
        }
      }
      else {
        if(fscanf(fp, "%d %d %zu", &dimOfEntity, &tag,
                  &numBoundaryEntities) != 3) {
          return false;
        }
      }
      GEntity *entity = model->getEntityByTag(dimOfEntity, tag);
      if(!entity) {
        Msg::Error("Could not find %dD entity %d in overlap boundary",
                   dimOfEntity, tag);
        return false;
      }
      std::vector<int> boundaryTags(numBoundaryEntities);
      std::vector<int> creatorTags(numBoundaryEntities, -1);
      if(binary) {
        for(size_t i = 0; i < numBoundaryEntities; ++i) {
          if(fread(&boundaryTags[i], sizeof(int), 1, fp) != 1) {
            return false;
          }
          if(fread(&creatorTags[i], sizeof(int), 1, fp) != 1) {
            return false;
          }
        }
      }
      else {
        for(size_t i = 0; i < numBoundaryEntities; ++i) {
          if(fscanf(fp, "%d %d", &boundaryTags[i], &creatorTags[i]) != 2) {
            return false;
          }
        }
      }
      for(size_t i = 0; i < numBoundaryEntities; ++i) {
        int boundaryTag = boundaryTags[i];
        int creatorTag = creatorTags[i];
        GEntity *boundaryEntity = model->getEntityByTag(dim - 1, boundaryTag);
        if(!boundaryEntity) {
          Msg::Error("Could not find %dD boundary entity %d in overlap",
                     dim - 1, boundaryTag);
          return false;
        }
        if(dim == dimOfEntity) {
          auto parentCast =
            dynamic_cast<typename EntityTraits<dim>::Entity *>(entity);
          if(!parentCast) {
            Msg::Error("Could not cast %dD entity %d in overlap boundary.",
                       dim, tag);
            return false;
          }
          auto boundaryCast =
            dynamic_cast<typename EntityTraits<dim>::BoundaryEntity *>(
              boundaryEntity);
          if(!boundaryCast) {
            Msg::Error("Could not cast %dD boundary entity %d in overlap "
                       "boundary.",
                       dim - 1, boundaryTag);
            return false;
          }
          mgr->addInnerBoundary(parentCast, boundaryCast);
        }
        else {
          auto parentCast =
            dynamic_cast<typename EntityTraits<dim - 1>::Entity *>(entity);
          if(!parentCast) {
            Msg::Error("Could not cast %dD entity %d in overlap boundary.",
                       dim - 1, tag);
            return false;
          }
          auto boundaryCast =
            dynamic_cast<typename EntityTraits<dim>::BoundaryEntity *>(
              boundaryEntity);
          if(!boundaryCast) {
            Msg::Error("Could not cast %dD boundary entity %d in overlap "
                       "boundary.",
                       dim - 1, boundaryTag);
            return false;
          }
          GEntity *creatorEntity = model->getEntityByTag(dim, creatorTag);
          if(!creatorEntity) {
            Msg::Error("Could not find %dD creator entity %d in overlap "
                       "boundary.",
                       dim, creatorTag);
            return false;
          }
          auto creator =
            dynamic_cast<typename EntityTraits<dim>::Entity *>(creatorEntity);
          if(!creator) {
            Msg::Error("Could not cast %dD creator entity %d in overlap "
                       "boundary. It is of type %s",
                       dim, creatorTag,
                       creatorEntity->getTypeString().c_str());
            return false;
          }
          mgr->addOverlapOfBoundary(parentCast, boundaryCast, creator);
        }
      }
    }
  }
  return true;
}

template <int dim>
static bool readMSH4OverlapInterfaceBoundaries(GModel *const model, FILE *fp,
                                               bool binary)
{
  size_t numManagers = 0;
  if(binary) {
    if(fread(&numManagers, sizeof(size_t), 1, fp) != 1) { return false; }
  }
  else {
    if(fscanf(fp, "%zu", &numManagers) != 1) { return false; }
  }

  for(size_t m = 0; m < numManagers; m++) {
    int mgrTag;
    size_t numGlobalEntities = 0;
    if(binary) {
      if(fread(&mgrTag, sizeof(int), 1, fp) != 1) { return false; }
      if(fread(&numGlobalEntities, sizeof(size_t), 1, fp) != 1) {
        return false;
      }
    }
    else {
      if(fscanf(fp, "%d %zu", &mgrTag, &numGlobalEntities) != 2) {
        return false;
      }
    }

    OverlapManager *mgr = model->getOverlapManagerByTag(mgrTag);
    if(!mgr) {
      Msg::Error("readMSH4OverlapInterfaceBoundaries: no manager with tag %d",
                 mgrTag);
      return false;
    }

    for(size_t k = 0; k < numGlobalEntities; ++k) {
      int dimOfEntity, tag;
      size_t numBoundaryEntities;
      if(binary) {
        if(fread(&dimOfEntity, sizeof(int), 1, fp) != 1) { return false; }
        if(fread(&tag, sizeof(int), 1, fp) != 1) { return false; }
        if(fread(&numBoundaryEntities, sizeof(size_t), 1, fp) != 1) {
          return false;
        }
      }
      else {
        if(fscanf(fp, "%d %d %zu", &dimOfEntity, &tag,
                  &numBoundaryEntities) != 3) {
          return false;
        }
      }
      if(dimOfEntity != dim - 1) {
        Msg::Error("Overlap interface boundary entity must have dimension %d, "
                   "got %d",
                   dim - 1, dimOfEntity);
        return false;
      }
      GEntity *entity = model->getEntityByTag(dimOfEntity, tag);
      if(!entity) {
        Msg::Error("Could not find %dD entity %d in overlap interface "
                   "boundary",
                   dimOfEntity, tag);
        return false;
      }
      auto interfaceCast =
        dynamic_cast<typename EntityTraits<dim - 1>::Entity *>(entity);
      if(!interfaceCast) {
        Msg::Error("Could not cast %dD entity %d in overlap interface "
                   "boundary.",
                   dim - 1, tag);
        return false;
      }
      std::vector<int> boundaryTags(numBoundaryEntities);
      std::vector<int> creatorTags(numBoundaryEntities, -1);
      if(binary) {
        for(size_t i = 0; i < numBoundaryEntities; ++i) {
          if(fread(&boundaryTags[i], sizeof(int), 1, fp) != 1) {
            return false;
          }
          if(fread(&creatorTags[i], sizeof(int), 1, fp) != 1) {
            return false;
          }
        }
      }
      else {
        for(size_t i = 0; i < numBoundaryEntities; ++i) {
          if(fscanf(fp, "%d %d", &boundaryTags[i], &creatorTags[i]) != 2) {
            return false;
          }
        }
      }
      for(size_t i = 0; i < numBoundaryEntities; ++i) {
        int boundaryTag = boundaryTags[i];
        int creatorTag = creatorTags[i];
        GEntity *boundaryEntity = model->getEntityByTag(dim - 1, boundaryTag);
        if(!boundaryEntity) {
          Msg::Error("Could not find %dD boundary entity %d in overlap "
                     "interface boundary",
                     dim - 1, boundaryTag);
          return false;
        }
        auto boundaryCast =
          dynamic_cast<typename EntityTraits<dim>::BoundaryEntity *>(
            boundaryEntity);
        if(!boundaryCast) {
          Msg::Error("Could not cast %dD boundary entity %d in overlap "
                     "interface boundary.",
                     dim - 1, boundaryTag);
          return false;
        }
        GEntity *creatorEntity = model->getEntityByTag(dim, creatorTag);
        if(!creatorEntity) {
          Msg::Error("Could not find %dD creator entity %d in overlap "
                     "interface boundary.",
                     dim, creatorTag);
          return false;
        }
        auto creator =
          dynamic_cast<typename EntityTraits<dim>::Entity *>(creatorEntity);
        if(!creator) {
          Msg::Error("Could not cast %dD creator entity %d in overlap "
                     "interface boundary. It is of type %s",
                     dim, creatorTag, creatorEntity->getTypeString().c_str());
          return false;
        }
        mgr->addInnerBoundaryOnInterface(interfaceCast, boundaryCast, creator);
      }
    }
  }
  return true;
}

// skip n bytes of binary data (by steps that fit in the long of fseek)
static bool skipMSH4Bytes(FILE *fp, std::size_t n)
{
  const std::size_t step = 1 << 30;
  for(; n > step; n -= step)
    if(fseek(fp, (long)step, SEEK_CUR)) return false;
  return !fseek(fp, (long)n, SEEK_CUR);
}

// The mesh edges or faces of n records of stride values each (the tag, then
// the node tags), added to the set: by several threads, or looked up one by
// one (lookup) when the model had some before the section (e.g. the other
// partitions of the mesh). False if a node is unknown (the entries added are
// dropped again).
template <class Set, class F>
static bool addEdgesOrFaces(GModel *const model, Set &set,
                            const std::size_t *data, std::size_t n,
                            std::size_t stride, bool lookup, F keyOf)
{
  typedef typename Set::key_type K;
  std::size_t numNodes = stride - 1, before = set.size();
  auto nodes = [&](const std::size_t *d, std::vector<MVertex *> &v) {
    for(std::size_t j = 0; j < numNodes; j++)
      if(!(v[j] = model->findMeshVertexByTag(d[j + 1]))) return false;
    return true;
  };
  if(n) model->getMeshVertexByTag(data[1]); // (builds the cache, if need be)
  bool bad = false;
  int nthreads = CTX::instance()->numThreadsFor(n, 10000);
  if(lookup) {
    // the records that are new, by several threads (the index is read only),
    // then those added one by one, with the nodes found by the threads (the
    // lookup of a node is not cheap when the numbering is sparse)
    set.index();
    std::vector<std::uint8_t> isNew(n, 0);
    std::vector<std::uint64_t> hashes(n);
    std::vector<MVertex *> verts(n * numNodes);
#pragma omp parallel for schedule(static, 1) num_threads(nthreads)             \
  reduction(| : bad)
    for(int t = 0; t < nthreads; t++) {
      std::vector<MVertex *> v(numNodes);
      for(std::size_t k = n * t / nthreads; k < n * (t + 1) / nthreads && !bad;
          k++) {
        const std::size_t *d = &data[stride * k];
        if(!(bad = !nodes(d, v))) {
          std::copy(v.begin(), v.end(), &verts[k * numNodes]);
          K key = keyOf(v);
          hashes[k] = set.hashOf(key);
          isNew[k] = (set.indexOf(key, hashes[k]) == Set::npos);
        }
      }
    }
    std::vector<MVertex *> v(numNodes);
    set.reserve(before + n);
    for(std::size_t k = 0; k < n && !bad; k++) {
      if(!isNew[k]) continue;
      std::copy(&verts[k * numNodes], &verts[k * numNodes] + numNodes,
                v.begin());
      set.add(keyOf(v), data[stride * k], hashes[k]);
    }
  }
  else {
    std::size_t first = set.append(n), maxNum = 0;
#pragma omp parallel for schedule(static, 1) num_threads(nthreads)             \
  reduction(max : maxNum) reduction(| : bad)
    for(int t = 0; t < nthreads; t++) {
      std::vector<MVertex *> v(numNodes);
      for(std::size_t k = n * t / nthreads; k < n * (t + 1) / nthreads && !bad;
          k++) {
        const std::size_t *d = &data[stride * k];
        if(!(bad = !nodes(d, v))) {
          set.set(first + k, keyOf(v), d[0]);
          maxNum = std::max(maxNum, d[0]);
        }
      }
    }
    set.setMaxNumber(maxNum);
  }
  if(bad) {
    Msg::Error("Unknown node in the mesh %s of the MSH4 file",
               std::is_same<K, MEdge>::value ? "edges" : "faces");
    set.truncate(before);
  }
  return !bad;
}

static bool readMSH4Edges(GModel *const model, FILE *fp, bool binary,
                          bool swap)
{
  std::vector<std::size_t> header;
  if(!readMSH4SizeTs(fp, binary, swap, 1, header)) return false;
  std::size_t numEdges = header[0];

  // (ASCII data is skipped with the rest of the section)
  if(CTX::instance()->mesh.ignoreEdges) {
    Msg::Info("Skipping %zu edge%s", numEdges, numEdges > 1 ? "s" : "");
    return !binary || skipMSH4Bytes(fp, 3 * numEdges * sizeof(std::size_t));
  }

  Msg::Info("%zu edge%s", numEdges, numEdges > 1 ? "s" : "");

  // each edge is its tag followed by its 2 node tags
  std::vector<std::size_t> data;
  if(!readMSH4SizeTs(fp, binary, swap, 3 * numEdges, data)) return false;
  return addEdgesOrFaces(
    model, model->meshEdges(), data.data(), numEdges, 3,
    model->getNumMEdges() > 0,
    [](const std::vector<MVertex *> &v) { return MEdge(v[0], v[1]); });
}

// In MSH 4.2, faces are stored by blocks of faces with the same number of nodes
// (3 for triangles, 4 for quadrangles, more for polygons): `numBlocks
// numFaces`, then for each block `numNodes numFacesInBlock` followed by
// `faceTag nodeTag ...` for each face. Before, the header is `numTriangles
// numQuadrangles`, followed by the triangles and the quadrangles. A section
// that does not follow the layout of its version is skipped.
static bool readMSH4Faces(GModel *const model, FILE *fp, bool binary, bool swap,
                          double version)
{
  std::vector<std::size_t> header;
  if(!readMSH4SizeTs(fp, binary, swap, 2, header)) return false;
  std::size_t numBlocks = header[0], numFaces = header[1];
  // (numNodes, numFacesInBlock) of the triangles and quadrangles before 4.2
  std::vector<std::size_t> blocks41;
  if(version < 4.2) {
    blocks41 = {3, header[0], 4, header[1]};
    numBlocks = 2;
    numFaces = header[0] + header[1];
  }

  if(numBlocks > numFaces || (!numBlocks && numFaces)) {
    Msg::Warning("Skipping invalid face data in MSH%g file", version);
    return true;
  }

  // (ASCII data is skipped with the rest of the section)
  if(CTX::instance()->mesh.ignoreFaces) {
    Msg::Info("Skipping %zu face%s", numFaces, numFaces > 1 ? "s" : "");
    if(!binary) return true;
    for(std::size_t block = 0; block < numBlocks; block++) {
      if(version < 4.2)
        header = {blocks41[2 * block], blocks41[2 * block + 1]};
      else if(!readMSH4SizeTs(fp, binary, swap, 2, header))
        return false;
      if(!skipMSH4Bytes(fp, (header[0] + 1) * header[1] * sizeof(std::size_t)))
        return false;
    }
    return true;
  }

  // the records are read by chunks, so that an invalid count is not
  // allocated; those of an invalid section are dropped again
  GModel::MFaceSet &set = model->meshFaces();
  std::size_t numBefore = set.size(), numRead = 0;
  set.reserve(numBefore + numFaces);
  auto invalid = [&]() {
    Msg::Warning("Skipping invalid face data in MSH%g file", version);
    set.truncate(numBefore);
    return true;
  };
  std::vector<std::size_t> data;
  for(std::size_t block = 0; block < numBlocks; block++) {
    if(version < 4.2)
      header = {blocks41[2 * block], blocks41[2 * block + 1]};
    else if(!readMSH4SizeTs(fp, binary, swap, 2, header))
      return invalid();
    std::size_t numNodes = header[0], numFacesInBlock = header[1];
    if(numNodes < 3 || numFacesInBlock > numFaces - numRead) return invalid();
    std::size_t stride = numNodes + 1;
    std::size_t chunk = std::max<std::size_t>(1, (1 << 22) / stride);
    for(std::size_t first = 0; first < numFacesInBlock; first += chunk) {
      std::size_t n = std::min(chunk, numFacesInBlock - first);
      if(!readMSH4SizeTs(fp, binary, swap, stride * n, data)) return invalid();
      if(!addEdgesOrFaces(
           model, set, data.data(), n, stride, numBefore > 0,
           [](const std::vector<MVertex *> &v) { return MFace(v); }))
        return invalid();
      numRead += n;
      if(numFaces > 100000) Msg::ProgressMeter(numRead, true, "Reading faces");
    }
  }
  if(numRead != numFaces) return invalid();
  Msg::Info("%zu face%s", numFaces, numFaces > 1 ? "s" : "");
  return true;
}

// the partitions of a partition entity, nullptr for another entity
static const std::vector<int> *partitionsOf(GEntity *ge)
{
  switch(ge->geomType()) {
  case GEntity::PartitionPoint:
    return &static_cast<partitionVertex *>(ge)->getPartitions();
  case GEntity::PartitionCurve:
    return &static_cast<partitionEdge *>(ge)->getPartitions();
  case GEntity::PartitionSurface:
    return &static_cast<partitionFace *>(ge)->getPartitions();
  case GEntity::PartitionVolume:
    return &static_cast<partitionRegion *>(ge)->getPartitions();
  default: return nullptr;
  }
}

// the partition of the elements of an entity that belongs to one partition
// only, 0 otherwise
static int singlePartitionOf(GEntity *ge)
{
  const std::vector<int> *p = partitionsOf(ge);
  return (p && p->size() == 1) ? (*p)[0] : 0;
}

// a node or an element read in a model where its tag is already taken: the
// one there if the same (merged files can share them, e.g. the partitions of
// a mesh), or a conflict
static bool sameNode(MVertex *v, MVertex *w)
{
  double tol =
    1e-12 * (1. + std::abs(w->x()) + std::abs(w->y()) + std::abs(w->z()));
  return v->distance(w) <= tol;
}

static bool sameElement(MElement *e, MElement *f)
{
  if(e->getTypeForMSH() != f->getTypeForMSH()) return false;
  for(std::size_t i = 0; i < e->getNumVertices(); i++)
    if(e->getVertex(i) != f->getVertex(i)) return false;
  return true;
}

// the next section of a MSH file, whose "$Name" line is put in str (unless
// already there); false at the end of the file
static bool nextMSH4Section(FILE *fp, char *str, int size)
{
  while(str[0] != '$')
    if(!fgets(str, size, fp) || feof(fp)) return false;
  return !feof(fp);
}

// past the end of the section whose "$Name" line is in str (or past the line
// in str if it is its "$EndName" line)
static void endMSH4Section(FILE *fp, char *str, int size,
                           const std::string &endSectionName)
{
  while(strncmp(&str[1], endSectionName.c_str(), endSectionName.size())) {
    if(!fgets(str, size, fp) || feof(fp)) break;
  }
  str[0] = 'a';
}

// the line of a $MeshFormat section
static bool readMSH4Format(FILE *fp, double &version, bool &binary, bool &swap)
{
  char str[256];
  if(!fgets(str, sizeof(str), fp) || feof(fp)) return false;
  int format;
  std::size_t size;
  if(sscanf(str, "%lf %d %zu", &version, &format, &size) != 3) return false;
  if(format) {
    binary = true;
    Msg::Debug("Mesh is in binary format");
    int one;
    if(fread(&one, sizeof(int), 1, fp) != 1) return false;
    if(one != 1) {
      swap = true;
      Msg::Debug("Swapping bytes from binary file");
    }
  }
  if(binary && size != sizeof(std::size_t)) {
    Msg::Error("Binary file has sizeof(size_t) = %d, not matching "
               "machine sizeof(size_t) = %d",
               size, sizeof(std::size_t));
    return false;
  }
  if(binary && version < 4.1) {
    Msg::Error("Can only read MSH 4.0 format in ASCII mode");
    return false;
  }
  return true;
}

static bool readMSH4PhysicalNames(GModel *const model, FILE *fp)
{
  char str[256];
  if(!fgets(str, sizeof(str), fp) || feof(fp)) return false;
  int numPhysicalNames = 0;
  if(sscanf(str, "%d", &numPhysicalNames) != 1) return false;
  std::vector<GModel::piter> iterators;
  model->getInnerPhysicalNamesIterators(iterators);
  for(int i = 0; i < numPhysicalNames; i++) {
    int dim = 0, tag = 0;
    if(fscanf(fp, "%d %d", &dim, &tag) != 2) return false;
    if(dim < 0 || dim > 3) {
      Msg::Error("Invalid dimension %d of physical name", dim);
      return false;
    }
    char name[256];
    if(!fgets(name, sizeof(name), fp)) return false;
    std::string physicalName = ExtractDoubleQuotedString(name, 256);
    if(physicalName.size())
      iterators[dim] =
        model->setPhysicalName(iterators[dim], physicalName, dim, tag);
  }
  return true;
}

// the ghost cells of the $GhostElements section
static bool readMSH4Ghosts(GModel *const model, FILE *fp, bool binary,
                           bool swap, double version)
{
  std::size_t num = 0, unknown = 0;
  auto add = [&](std::size_t tag, int, int ghostPartition) {
    MElement *e = model->getMeshElementByTag(tag);
    if(e)
      model->addGhostCells(e, ghostPartition);
    else
      unknown++;
    num++;
  };
  if(!readMSH4GhostElements(fp, binary, swap, version, add)) {
    Msg::Error("Could not read ghost elements");
    return false;
  }
  Msg::Info("%zu ghost element%s", num, num > 1 ? "s" : "");
  if(unknown) Msg::Warning("%zu unknown ghost elements", unknown);
  return true;
}

void GModel::_storeMSH4Nodes(MVertex **verticesRead, std::size_t totalNumRead,
                             std::size_t maxNodeNum, bool dense)
{
  std::size_t conflicts = 0; // tags of other nodes already there
  bool hadNodesBefore =
    !_vertexVectorCache.empty() || !_vertexMapCache.empty();
  if(hadNodesBefore) {
    // the vector cache is kept, or taken back from the map cache, if the
    // numbering of all the nodes is fairly dense (e.g. the partitions of
    // a mesh read from several files, sparse one by one, dense together);
    // otherwise the map cache takes the previous nodes
    maxNodeNum = std::max(maxNodeNum, getMaxVertexNumber());
    dense = maxNodeNum < 10 * (getNumMeshVertices() + totalNumRead);
    if(!dense && !_vertexVectorCache.empty()) {
      for(std::size_t i = 0; i < _vertexVectorCache.size(); i++) {
        MVertex *v = _vertexVectorCache[i];
        if(v) _vertexMapCache[v->getNum()] = v;
      }
      _vertexVectorCache.clear();
    }
    else if(dense && !_vertexMapCache.empty()) {
      _vertexVectorCache.resize(maxNodeNum + 1, nullptr);
      for(auto &p : _vertexMapCache) _vertexVectorCache[p.first] = p.second;
      _vertexMapCache.clear();
    }
  }
  // populate map cache with just-read nodes, and put them in entity if not
  // already in cache
  if(dense) {
    if(_vertexVectorCache.size() < maxNodeNum + 1)
      _vertexVectorCache.resize(maxNodeNum + 1, nullptr);
    // the new nodes go in the cache by several threads, each taking the
    // tags of its share (the accesses to the cache are what costs), then
    // in their entities one by one
    std::vector<std::size_t> tags(totalNumRead);
    for(std::size_t i = 0; i < totalNumRead; i++)
      tags[i] = verticesRead[i]->getNum();
    std::vector<std::uint8_t> isNew(totalNumRead, 0);
    int nthreads = CTX::instance()->numThreadsFor(totalNumRead, 100000);
#pragma omp parallel for schedule(static, 1) num_threads(nthreads)
    for(int t = 0; t < nthreads; t++) {
      for(std::size_t i = 0; i < totalNumRead; i++) {
        if(nthreads > 1 && (int)(tags[i] % nthreads) != t) continue;
        if(!_vertexVectorCache[tags[i]]) {
          _vertexVectorCache[tags[i]] = verticesRead[i];
          isNew[i] = 1;
        }
      }
    }
    for(std::size_t i = 0; i < totalNumRead; i++) {
      MVertex *v = verticesRead[i];
      if(isNew[i]) {
        if(v->onWhat())
          v->onWhat()->addMeshVertex(v);
        else // should not happen
          Msg::Error("Node %zu not classified on any entity", v->getNum());
      }
      else {
        if(!hadNodesBefore) // should not happen
          Msg::Warning("Skipping duplicate node %zu", v->getNum());
        else if(!sameNode(v, _vertexVectorCache[tags[i]]))
          conflicts++;
        delete v;
      }
    }
  }
  else {
    _vertexMapCache.reserve(_vertexMapCache.size() + totalNumRead);
    for(std::size_t i = 0; i < totalNumRead; i++) {
      MVertex *v = verticesRead[i];
      auto r = _vertexMapCache.insert(v->getNum(), v);
      if(!r.second && !r.first) { // (a tag left without node by a lookup)
        r.first = v;
        r.second = true;
      }
      if(r.second) {
        if(v->onWhat())
          v->onWhat()->addMeshVertex(v);
        else // should not happen
          Msg::Error("Node %zu not classified on any entity", v->getNum());
      }
      else {
        if(!hadNodesBefore) // should not happen
          Msg::Warning("Skipping duplicate node %zu", v->getNum());
        else if(!sameNode(v, r.first))
          conflicts++;
        delete v;
      }
    }
  }
  delete[] verticesRead;
  if(conflicts)
    Msg::Warning("Skipping %zu nodes whose tags are those of other nodes "
                 "in the model", conflicts);
}

void GModel::_storeMSH4Elements(std::pair<MElement *, GEntity *> *elementsRead,
                                std::size_t totalNumRead,
                                std::size_t maxElementNum, bool dense)
{
  std::size_t conflicts = 0; // (as for the nodes)
  bool hadElementsBefore =
    !_elementVectorCache.empty() || !_elementMapCache.empty();
  if(hadElementsBefore) {
    // (as for the nodes)
    maxElementNum = std::max(maxElementNum, getMaxElementNumber());
    dense = maxElementNum < 10 * (getNumMeshElements() + totalNumRead);
    if(!dense && !_elementVectorCache.empty()) {
      for(std::size_t i = 0; i < _elementVectorCache.size(); i++) {
        std::pair<MElement *, int> p = _elementVectorCache[i];
        if(p.first) _elementMapCache[p.first->getNum()] = p;
      }
      _elementVectorCache.clear();
    }
    else if(dense && !_elementMapCache.empty()) {
      _elementVectorCache.resize(maxElementNum + 1,
                                 std::make_pair(nullptr, 0));
      for(auto &p : _elementMapCache)
        _elementVectorCache[p.first] = p.second;
      _elementMapCache.clear();
    }
  }
  // (the elements of an entity of one partition are marked with it)
  GEntity *last = nullptr;
  int part = 0;
  auto addToEntity = [&](MElement *e, GEntity *entity) {
    if(entity != last) {
      last = entity;
      part = singlePartitionOf(entity);
    }
    if(part) e->setPartition(part);
    entity->addElement(e);
  };
  // an element whose tag is in the model already: skipped
  auto skipDuplicate = [&](MElement *e, GEntity *entity,
                           std::pair<MElement *, int> &known) {
    if(!hadElementsBefore) // should not happen
      Msg::Warning("Skipping duplicate element %zu", e->getNum());
    else if(!sameElement(e, known.first))
      conflicts++;
    delete e;
  };
  if(dense) {
    if(_elementVectorCache.size() < maxElementNum + 1)
      _elementVectorCache.resize(maxElementNum + 1,
                                 std::make_pair(nullptr, 0));
    // (as for the nodes)
    std::vector<std::size_t> tags(totalNumRead);
    for(std::size_t i = 0; i < totalNumRead; i++)
      tags[i] = elementsRead[i].first->getNum();
    std::vector<std::uint8_t> isNew(totalNumRead, 0);
    int nthreads = CTX::instance()->numThreadsFor(totalNumRead, 100000);
#pragma omp parallel for schedule(static, 1) num_threads(nthreads)
    for(int t = 0; t < nthreads; t++) {
      for(std::size_t i = 0; i < totalNumRead; i++) {
        if(nthreads > 1 && (int)(tags[i] % nthreads) != t) continue;
        if(!_elementVectorCache[tags[i]].first) {
          _elementVectorCache[tags[i]] = std::make_pair(
            elementsRead[i].first, elementsRead[i].second->tag());
          isNew[i] = 1;
        }
      }
    }
    for(std::size_t i = 0; i < totalNumRead; i++) {
      MElement *e = elementsRead[i].first;
      if(isNew[i]) { addToEntity(e, elementsRead[i].second); }
      else
        skipDuplicate(e, elementsRead[i].second,
                      _elementVectorCache[tags[i]]);
    }
  }
  else {
    _elementMapCache.reserve(_elementMapCache.size() + totalNumRead);
    for(std::size_t i = 0; i < totalNumRead; i++) {
      MElement *e = elementsRead[i].first;
      GEntity *entity = elementsRead[i].second;
      auto r = _elementMapCache.insert(e->getNum(),
                                       std::make_pair(e, entity->tag()));
      if(r.second) { addToEntity(e, entity); }
      else
        skipDuplicate(e, entity, r.first);
    }
  }
  delete[] elementsRead;
  if(conflicts)
    Msg::Warning("Skipping %zu elements whose tags are those of other "
                 "elements in the model", conflicts);
}

int GModel::_readMSH4(const std::string &name)
{
  FILE *fp = Fopen(name.c_str(), "rb");
  if(!fp) {
    Msg::Error("Unable to open file '%s'", name.c_str());
    return 0;
  }

  char str[1024] = "x";
  double version = 1.0;
  bool binary = false, swap = false;

  // the tags of the ghost entities of the files of older versions
  std::set<int> ghostTags;

  while(nextMSH4Section(fp, str, sizeof(str))) {
    std::string sectionName(&str[1]);
    std::string endSectionName = "End" + sectionName;

    if(!strncmp(&str[1], "MeshFormat", 10)) {
      if(!readMSH4Format(fp, version, binary, swap)) {
        fclose(fp);
        return 0;
      }
    }
    else if(!strncmp(&str[1], "PhysicalNames", 13)) {
      if(!readMSH4PhysicalNames(this, fp)) {
        fclose(fp);
        return 0;
      }
    }
    else if(!strncmp(&str[1], "Entities", 8)) {
      if(!readMSH4Entities(this, fp, false, binary, swap, version, ghostTags)) {
        Msg::Error("Could not read entities");
        fclose(fp);
        return 0;
      }
    }
    else if(!strncmp(&str[1], "PartitionedEntities", 19)) {
      if(!readMSH4Entities(this, fp, true, binary, swap, version, ghostTags)) {
        Msg::Error("Could not read partitioned entities");
        fclose(fp);
        return 0;
      }
    }
    else if(!strncmp(&str[1], "Nodes", 5)) {
      bool dense = false;
      std::size_t num = 0, maxNum;
      MVertex **nodes = readMSH4Nodes(this, fp, binary, dense, num, maxNum,
                                      swap, version);
      Msg::StopProgressMeter();
      if(!nodes) {
        Msg::Error("Could not read nodes");
        fclose(fp);
        return 0;
      }
      _storeMSH4Nodes(nodes, num, maxNum, dense);
    }
    else if(!strncmp(&str[1], "Elements", 8) ||
            !strncmp(&str[1], "Polytopes", 9)) {
      bool dense = false;
      std::size_t num = 0, maxNum = 0;
      std::pair<MElement *, GEntity *> *elements =
        !strncmp(&str[1], "Elements", 8) ?
          readMSH4Elements(this, fp, binary, dense, num, maxNum, swap, version,
                           ghostTags) :
          readMSH4Polytopes(this, fp, binary, dense, num, maxNum, swap,
                            version);
      Msg::StopProgressMeter();
      if(!elements) {
        Msg::Error("Could not read elements");
        fclose(fp);
        return 0;
      }
      _storeMSH4Elements(elements, num, maxNum, dense);
    }
    else if(!strncmp(&str[1], "Edges", 5)) {
      bool ok = readMSH4Edges(this, fp, binary, swap);
      Msg::StopProgressMeter();
      if(!ok) {
        Msg::Error("Could not read edges");
        fclose(fp);
        return 0;
      }
    }
    else if(!strncmp(&str[1], "Faces", 5)) {
      bool ok = readMSH4Faces(this, fp, binary, swap, version);
      Msg::StopProgressMeter();
      if(!ok) {
        Msg::Error("Could not read faces");
        fclose(fp);
        return 0;
      }
    }
    else if(!strncmp(&str[1], "Periodic", 8)) {
      if(!readMSH4PeriodicNodes(this, fp, binary, swap, version)) {
        Msg::Error("Could not read periodic section");
        fclose(fp);
        return 0;
      }
    }
    else if(!strncmp(&str[1], "GhostElements", 13)) {
      if(!readMSH4Ghosts(this, fp, binary, swap, version)) {
        fclose(fp);
        return 0;
      }
    }
    else if(!strncmp(&str[1], "Overlaps2D", 10)) {
      if(!readMSH4Overlaps<2>(this, fp, binary)) {
        Msg::Error("Could not read 2D volume overlaps");
        fclose(fp);
        return 0;
      }
    }
    else if(!strncmp(&str[1], "Overlaps3D", 10)) {
      if(!readMSH4Overlaps<3>(this, fp, binary)) {
        Msg::Error("Could not read 3D volume overlaps");
        fclose(fp);
        return 0;
      }
    }
    else if(!strncmp(&str[1], "OverlapBoundaries2D", 19)) {
      if(!readMSH4OverlapBoundaries<2>(this, fp, binary)) {
        Msg::Error("Could not read 2D boundary overlaps");
        fclose(fp);
        return 0;
      }
    }
    else if(!strncmp(&str[1], "OverlapBoundaries3D", 19)) {
      if(!readMSH4OverlapBoundaries<3>(this, fp, binary)) {
        Msg::Error("Could not read 3D boundary overlaps");
        fclose(fp);
        return 0;
      }
    }
    else if(!strncmp(&str[1], "OverlapInterfaceBoundaries2D", 28)) {
      if(!readMSH4OverlapInterfaceBoundaries<2>(this, fp, binary)) {
        Msg::Error("Could not read 2D interface boundary overlaps");
        fclose(fp);
        return 0;
      }
    }
    else if(!strncmp(&str[1], "OverlapInterfaceBoundaries3D", 28)) {
      if(!readMSH4OverlapInterfaceBoundaries<3>(this, fp, binary)) {
        Msg::Error("Could not read 3D interface boundary overlaps");
        fclose(fp);
        return 0;
      }
    }
    else if(!strncmp(&str[1], "Parametrizations", 16)) {
      if(!readMSH4Parametrizations(this, fp, binary)) {
        Msg::Error("Could not read parametrizations");
        fclose(fp);
        return 0;
      }
    }
#if defined(HAVE_POST)
    else if(!strncmp(&str[1], "InterpolationScheme", 19)) {
      if(!PView::readMSHInterpolationScheme(fp)) {
        fclose(fp);
        return 0;
      }
    }
    else if(!strncmp(&str[1], "NodeData", 8) ||
            !strncmp(&str[1], "ElementData", 11) ||
            !strncmp(&str[1], "ElementNodeData", 15)) {
      if(!PView::readMSHViewData(name, fp, binary, swap, &str[1], version)) {
        fclose(fp);
        return 0;
      }
    }
#endif
    else if(strlen(&str[1]) > 0) {
      if(!CTX::instance()->mesh.ignoreUnknownSections) {
        sectionName.pop_back();
        Msg::Info("Storing section $%s as model attribute",
                  sectionName.c_str());
        std::vector<std::string> section;
        while(1) {
          if(!fgets(str, sizeof(str), fp) || feof(fp) ||
             !strncmp(&str[1], endSectionName.c_str(), endSectionName.size())) {
            break;
          }
          std::string s(str);
          if(s.back() == '\n') s.pop_back();
          if(s.back() == '\r') s.pop_back();
          section.push_back(s);
        }
        _attributes[sectionName] = section;
      }
    }


    endMSH4Section(fp, str, sizeof(str), endSectionName);
  }

  fclose(fp);
  return 1;
}

static void writeMSH4Physicals(FILE *fp, GEntity *const entity, bool binary)
{
  if(binary) {
    std::vector<int> phys = entity->getPhysicalEntities();
    std::size_t phySize = phys.size();
    fwrite(&phySize, sizeof(std::size_t), 1, fp);
    for(std::size_t i = 0; i < phys.size(); i++) {
      int phy = phys[i];
      fwrite(&phy, sizeof(int), 1, fp);
    }
  }
  else {
    std::vector<int> phys = entity->getPhysicalEntities();
    fprintf(fp, "%zu", phys.size());
    for(std::size_t i = 0; i < phys.size(); i++) {
      fprintf(fp, " %d", phys[i]);
    }
    fprintf(fp, " ");
  }
}

static void writeMSH4BoundingBox(SBoundingBox3d boundBox, FILE *fp,
                                 double scalingFactor, bool binary, int dim,
                                 double version)
{
  double bb[6] = {0., 0., 0., 0., 0., 0.};
  if(!boundBox.empty()) {
    boundBox *= scalingFactor;
    bb[0] = boundBox.min().x();
    bb[1] = boundBox.min().y();
    bb[2] = boundBox.min().z();
    bb[3] = boundBox.max().x();
    bb[4] = boundBox.max().y();
    bb[5] = boundBox.max().z();
  }
  if(binary) { fwrite(bb, sizeof(double), (dim > 0) ? 6 : 3, fp); }
  else {
    std::size_t n = (version < 4.1 || dim > 0) ? 6 : 3;
    for(std::size_t i = 0; i < n; i++) fprintf(fp, "%.16g ", bb[i]);
  }
}

// The entities of a $Entities or $PartitionedEntities section
struct msh4EntitySets {
  std::set<GRegion *, GEntityPtrLessThan> regions;
  std::set<GFace *, GEntityPtrLessThan> faces;
  std::set<GEdge *, GEntityPtrLessThan> edges;
  std::set<GVertex *, GEntityPtrLessThan> vertices;
  void insert(GEntity *e)
  {
    switch(e->dim()) {
    case 0: vertices.insert(static_cast<GVertex *>(e)); break;
    case 1: edges.insert(static_cast<GEdge *>(e)); break;
    case 2: faces.insert(static_cast<GFace *>(e)); break;
    case 3: regions.insert(static_cast<GRegion *>(e)); break;
    }
  }
  bool has(GEntity *e) const
  {
    switch(e->dim()) {
    case 0: return vertices.count(static_cast<GVertex *>(e));
    case 1: return edges.count(static_cast<GEdge *>(e));
    case 2: return faces.count(static_cast<GFace *>(e));
    case 3: return regions.count(static_cast<GRegion *>(e));
    default: return false;
    }
  }
};

// The entities to write: the partition entities if partition (of the
// partitions to save, with Mesh.PartitionSplitLocalBrep), or the others; in
// the file of some partitions with Mesh.PartitionSplitLocalBrep, only the
// parents of their partition entities (partitionSets)
static void
getMSH4EntitiesToWrite(GModel *const model, bool partition,
                       const std::vector<int> &partitionsToSave,
                       const EntityToVerticesMap &entitiesWithSubsetToExport,
                       msh4EntitySets &sets,
                       const msh4EntitySets *partitionSets = nullptr)
{
  std::set<GRegion *, GEntityPtrLessThan> &regions = sets.regions;
  std::set<GFace *, GEntityPtrLessThan> &faces = sets.faces;
  std::set<GEdge *, GEntityPtrLessThan> &edges = sets.edges;
  std::set<GVertex *, GEntityPtrLessThan> &vertices = sets.vertices;

  const bool acceptAllPartitions =
    partitionsToSave.empty() || !CTX::instance()->mesh.partitionSplitLocalBrep;

  if(partitionSets) {
    auto addParent = [&](GEntity *e) {
      GEntity *parent = e->getParentEntity();
      if(parent)
        sets.insert(parent);
      else if(!partitionsOf(e))
        sets.insert(e);
    };
    for(auto e : partitionSets->vertices) addParent(e);
    for(auto e : partitionSets->edges) addParent(e);
    for(auto e : partitionSets->faces) addParent(e);
    for(auto e : partitionSets->regions) addParent(e);
    return;
  }

  if(partition) {
    auto isInPartition = [&](GEntity *entity) {
      if(acceptAllPartitions) return true;
      auto parts = getEntityPartition(entity, false);
      return std::any_of(parts.begin(), parts.end(), [&](int p) {
        return std::binary_search(partitionsToSave.begin(),
                                  partitionsToSave.end(), p);
      });
    };
    for(auto it = model->firstVertex(); it != model->lastVertex(); ++it) {
      if(CTX::instance()->mesh.saveWithoutOrphans && (*it)->isOrphan())
        continue;
      if((*it)->geomType() == GEntity::PartitionPoint && isInPartition(*it))
        vertices.insert(*it);
    }
    for(auto it = model->firstEdge(); it != model->lastEdge(); ++it) {
      if(CTX::instance()->mesh.saveWithoutOrphans && (*it)->isOrphan())
        continue;
      if((*it)->geomType() == GEntity::PartitionCurve && isInPartition(*it))
        edges.insert(*it);
    }
    for(auto it = model->firstFace(); it != model->lastFace(); ++it) {
      if(CTX::instance()->mesh.saveWithoutOrphans && (*it)->isOrphan())
        continue;
      if((*it)->geomType() == GEntity::PartitionSurface && isInPartition(*it))
        faces.insert(*it);
    }
    for(auto it = model->firstRegion(); it != model->lastRegion(); ++it) {
      if((*it)->geomType() == GEntity::PartitionVolume && isInPartition(*it))
        regions.insert(*it);
    }
    // Add partially saved entities
    if(!entitiesWithSubsetToExport.empty()) {
      for(const auto &[entity, _] : entitiesWithSubsetToExport) {
        auto gv = dynamic_cast<GVertex *>(entity);
        if(gv) vertices.insert(gv);
        auto ge = dynamic_cast<GEdge *>(entity);
        if(ge) edges.insert(ge);
        auto gf = dynamic_cast<GFace *>(entity);
        if(gf) faces.insert(gf);
        auto gr = dynamic_cast<GRegion *>(entity);
        if(gr) regions.insert(gr);
      }
    }
    // Overlap boundaries are partition entities too. Filter by saved
    // partition like the loops above, so per-partition files do not declare
    // the (empty) overlap boundaries of every other partition
    for(const auto &mgr : model->getOverlapManagers()) {
      for(const auto &[parent, boundarySet] :
          mgr.getOverlapInnerBoundaries2D()) {
        for(const auto &boundary : boundarySet) {
          if(isInPartition(boundary)) edges.insert(boundary);
        }
      }
      for(const auto &[parent, boundaryMap] :
          mgr.getOverlapOfBoundaries2D()) {
        for(const auto &boundary : boundaryMap) {
          if(isInPartition(boundary)) edges.insert(boundary);
        }
      }
      for(const auto &[iface, boundarySet] :
          mgr.getInnerBoundariesOnInterface2D()) {
        for(const auto &boundary : boundarySet) {
          if(isInPartition(boundary)) edges.insert(boundary);
        }
      }
      for(const auto &[parent, boundarySet] :
          mgr.getOverlapInnerBoundaries3D()) {
        for(const auto &boundary : boundarySet) {
          if(isInPartition(boundary)) faces.insert(boundary);
        }
      }
      for(const auto &[parent, boundaryMap] :
          mgr.getOverlapOfBoundaries3D()) {
        for(const auto &boundary : boundaryMap) {
          if(isInPartition(boundary)) faces.insert(boundary);
        }
      }
      for(const auto &[iface, boundarySet] :
          mgr.getInnerBoundariesOnInterface3D()) {
        for(const auto &boundary : boundarySet) {
          if(isInPartition(boundary)) faces.insert(boundary);
        }
      }
    }
  }
  else {
    for(auto it = model->firstVertex(); it != model->lastVertex(); ++it) {
      if(CTX::instance()->mesh.saveWithoutOrphans && (*it)->isOrphan())
        continue;
      if((*it)->geomType() != GEntity::PartitionPoint) vertices.insert(*it);
    }
    for(auto it = model->firstEdge(); it != model->lastEdge(); ++it) {
      if(CTX::instance()->mesh.saveWithoutOrphans && (*it)->isOrphan())
        continue;
      if((*it)->geomType() != GEntity::PartitionCurve) edges.insert(*it);
    }
    for(auto it = model->firstFace(); it != model->lastFace(); ++it) {
      if(CTX::instance()->mesh.saveWithoutOrphans && (*it)->isOrphan())
        continue;
      if((*it)->geomType() != GEntity::PartitionSurface &&
         (*it)->geomType() != GEntity::OverlapSurface)
        faces.insert(*it);
    }
    for(auto it = model->firstRegion(); it != model->lastRegion(); ++it) {
      if((*it)->geomType() != GEntity::PartitionVolume &&
         (*it)->geomType() != GEntity::OverlapVolume)
        regions.insert(*it);
    }
  }
}

// the bounding entities of an entity written, as written: those that are
// written too, with their orientation (MSH 4.1 adds the embedded curves of a
// surface, with their tag offset by the largest curve tag)
static std::vector<int> msh4BoundingTags(GEntity *e, const msh4EntitySets &sets,
                                         double version, int maxEdgeTag)
{
  std::vector<int> tags;
  if(e->dim() == 1) {
    GEdge *ge = static_cast<GEdge *>(e);
    // (the end vertex negative)
    if(ge->getBeginVertex() && sets.has(ge->getBeginVertex()))
      tags.push_back(ge->getBeginVertex()->tag());
    if(ge->getEndVertex() && sets.has(ge->getEndVertex()))
      tags.push_back(-ge->getEndVertex()->tag());
  }
  else if(e->dim() == 2) {
    GFace *gf = static_cast<GFace *>(e);
    const std::vector<GEdge *> &edges = gf->edges();
    const std::vector<int> ori = gf->boundaryOrientations();
    const bool oriented = (ori.size() == edges.size());
    for(std::size_t i = 0; i < edges.size(); i++)
      if(sets.has(edges[i]))
        tags.push_back((oriented && ori[i] <= 0) ? -edges[i]->tag() :
                                                   edges[i]->tag());
    if(version < 4.2)
      for(auto ge : gf->embeddedEdges())
        if(sets.has(ge)) tags.push_back(ge->tag() + maxEdgeTag);
  }
  else if(e->dim() == 3) {
    GRegion *gr = static_cast<GRegion *>(e);
    const std::vector<GFace *> &faces = gr->faces();
    const std::vector<int> &ori = gr->faceOrientations();
    const bool oriented = (ori.size() == faces.size());
    for(std::size_t i = 0; i < faces.size(); i++)
      if(sets.has(faces[i]))
        tags.push_back((oriented && ori[i] <= 0) ? -faces[i]->tag() :
                                                   faces[i]->tag());
  }
  return tags;
}

// the embedded entities of an entity (MSH 4.2), those that are written
static void writeMSH4EmbeddedEntities(FILE *fp, GEntity *const entity,
                                      bool binary, const msh4EntitySets &sets)
{
  std::vector<int> tags; // (dim, tag) pairs
  auto add = [&](GEntity *e) {
    if(!sets.has(e)) return;
    tags.push_back(e->dim());
    tags.push_back(e->tag());
  };
  if(entity->dim() == 2) {
    GFace *gf = static_cast<GFace *>(entity);
    for(auto v : gf->embeddedVertices()) add(v);
    for(auto e : gf->embeddedEdges()) add(e);
  }
  else if(entity->dim() == 3) {
    GRegion *gr = static_cast<GRegion *>(entity);
    for(auto v : gr->embeddedVertices()) add(v);
    for(auto e : gr->embeddedEdges()) add(e);
    for(auto f : gr->embeddedFaces()) add(f);
  }
  std::size_t numEmb = tags.size() / 2;
  if(binary) {
    fwrite(&numEmb, sizeof(std::size_t), 1, fp);
    if(numEmb) fwrite(tags.data(), sizeof(int), tags.size(), fp);
  }
  else {
    fprintf(fp, "%zu ", numEmb);
    for(auto t : tags) fprintf(fp, "%d ", t);
  }
}

static void writeMSH4Entities(GModel *const model, FILE *fp, bool partition,
                              bool binary, double scalingFactor,
                              double version,
                              std::map<GEntity *, SBoundingBox3d> *entityBounds,
                              const msh4EntitySets &sets)
{
  auto writeInt = [&](int v) {
    if(binary)
      fwrite(&v, sizeof(int), 1, fp);
    else
      fprintf(fp, "%d ", v);
  };
  auto writeSize = [&](std::size_t v) {
    if(binary)
      fwrite(&v, sizeof(std::size_t), 1, fp);
    else
      fprintf(fp, "%zu ", v);
  };
  int maxEdgeTag = 0;
  for(auto e : sets.edges) maxEdgeTag = std::max(maxEdgeTag, e->tag());
  auto write = [&](GEntity *e) {
    writeInt(e->tag());
    if(partition) {
      const GEntity *parent = e->getParentEntity();
      writeInt(parent ? parent->dim() : 0);
      writeInt(parent ? parent->tag() : 0);
      const std::vector<int> &partitions =
        (e->dim() == 0) ? static_cast<partitionVertex *>(e)->getPartitions() :
        (e->dim() == 1) ? static_cast<partitionEdge *>(e)->getPartitions() :
        (e->dim() == 2) ? static_cast<partitionFace *>(e)->getPartitions() :
                          static_cast<partitionRegion *>(e)->getPartitions();
      writeSize(partitions.size());
      for(int p : partitions) writeInt(p);
    }
    SBoundingBox3d bb = entityBounds ? (*entityBounds)[e] : e->bounds();
    writeMSH4BoundingBox(bb, fp, scalingFactor, binary, e->dim(), version);
    writeMSH4Physicals(fp, e, binary);
    if(e->dim() > 0) {
      const std::vector<int> tags =
        msh4BoundingTags(e, sets, version, maxEdgeTag);
      writeSize(tags.size());
      for(int t : tags) writeInt(t);
      if(version >= 4.2) writeMSH4EmbeddedEntities(fp, e, binary, sets);
    }
    if(!binary) fprintf(fp, "\n");
  };

  fprintf(fp, partition ? "$PartitionedEntities\n" : "$Entities\n");
  if(partition) {
    // (no ghost entities: the ghost cells are in $GhostElements)
    if(binary) {
      writeSize(model->getNumPartitions());
      writeSize(0);
    }
    else
      fprintf(fp, "%zu\n0\n", model->getNumPartitions());
  }
  if(binary) {
    writeSize(sets.vertices.size());
    writeSize(sets.edges.size());
    writeSize(sets.faces.size());
    writeSize(sets.regions.size());
  }
  else
    fprintf(fp, "%zu %zu %zu %zu\n", sets.vertices.size(), sets.edges.size(),
            sets.faces.size(), sets.regions.size());
  for(auto e : sets.vertices) write(e);
  for(auto e : sets.edges) write(e);
  for(auto e : sets.faces) write(e);
  for(auto e : sets.regions) write(e);
  if(binary) fprintf(fp, "\n");
  fprintf(fp, partition ? "$EndPartitionedEntities\n" : "$EndEntities\n");
}

// "%zu" and "%.16g" without printf, whose per-call cost dominates the ASCII
// save of large meshes; the output is the same. std::to_chars for doubles
// needs gcc 11 (or MSVC): elsewhere doubles still go through snprintf
static char *writeMSH4Number(char *p, std::size_t v)
{
  return std::to_chars(p, p + 24, v).ptr;
}

static char *writeMSH4Double(char *p, double v)
{
#if defined(__cpp_lib_to_chars)
  if(std::isfinite(v)) // printf and to_chars spell nan differently
    return std::to_chars(p, p + 32, v, std::chars_format::general, 16).ptr;
#endif
  return p + snprintf(p, 32, "%.16g", v);
}

template <class It>
static void writeMSH4EntityNodes(GEntity *ge, FILE *fp, bool binary,
                                 int saveParametric, double scalingFactor,
                                 double version, It begin, It end,
                                 size_t numVerts, std::vector<std::size_t> &tags,
                                 std::vector<double> &coord)
{
  int parametric = saveParametric;
  if(ge->dim() != 1 && ge->dim() != 2)
    parametric = 0; // Gmsh only stores parametric coordinates for dim 1 and 2

  if(binary) {
    int entityDim = ge->dim();
    int entityTag = ge->tag();
    fwrite(&entityDim, sizeof(int), 1, fp);
    fwrite(&entityTag, sizeof(int), 1, fp);
    fwrite(&parametric, sizeof(int), 1, fp);
    fwrite(&numVerts, sizeof(std::size_t), 1, fp);
  }
  else {
    fprintf(fp, "%d %d %d %zu\n", (version >= 4.1) ? ge->dim() : ge->tag(),
            (version >= 4.1) ? ge->tag() : ge->dim(), parametric, numVerts);
  }

  if(!numVerts) { return; }

  std::size_t n = 3;
  if(parametric) n += ge->dim();

  if(binary) {
    if(tags.size() < numVerts) tags.resize(numVerts);
    const std::size_t numCoords = n * numVerts;
    if(coord.size() < numCoords) coord.resize(numCoords);
    std::size_t j = 0, k = 0;
    for(auto it = begin; it != end; ++it) {
      MVertex *mv = *it;
      tags[k++] = mv->getNum();
      coord[j++] = mv->x() * scalingFactor;
      coord[j++] = mv->y() * scalingFactor;
      coord[j++] = mv->z() * scalingFactor;
      if(n >= 4) mv->getParameter(0, coord[j++]);
      if(n == 5) mv->getParameter(1, coord[j++]);
    }
    fwrite(tags.data(), sizeof(std::size_t), numVerts, fp);
    fwrite(coord.data(), sizeof(double), numCoords, fp);
  }
  else {
    char line[256];
    if(version >= 4.1) {
      for(auto it = begin; it != end; ++it) {
        char *p = writeMSH4Number(line, (*it)->getNum());
        *p++ = '\n';
        fwrite(line, 1, p - line, fp);
      }
    }
    for(auto it = begin; it != end; ++it) {
      MVertex *mv = *it;
      double c[5] = {mv->x() * scalingFactor, mv->y() * scalingFactor,
                     mv->z() * scalingFactor, 0., 0.};
      if(n >= 4) mv->getParameter(0, c[3]);
      if(n == 5) mv->getParameter(1, c[4]);
      char *p = line;
      if(version < 4.1) {
        p = writeMSH4Number(p, mv->getNum());
        *p++ = ' ';
      }
      for(std::size_t i = 0; i < n; i++) {
        p = writeMSH4Double(p, c[i]);
        *p++ = (i + 1 < n) ? ' ' : '\n';
      }
      fwrite(line, 1, p - line, fp);
    }
  }
}

static std::size_t
getAdditionalEntities(std::set<GRegion *, GEntityPtrLessThan> &regions,
                      std::set<GFace *, GEntityPtrLessThan> &faces,
                      std::set<GEdge *, GEntityPtrLessThan> &edges,
                      std::set<GVertex *, GEntityPtrLessThan> &vertices)
{
  std::size_t numVertices = 0;

  for(auto it = vertices.begin(); it != vertices.end(); ++it) {
    numVertices += (*it)->getNumMeshVertices();
  }

  for(auto it = edges.begin(); it != edges.end(); ++it) {
    numVertices += (*it)->getNumMeshVertices();
    for(std::size_t i = 0; i < (*it)->getNumMeshElements(); i++) {
      for(std::size_t j = 0; j < (*it)->getMeshElement(i)->getNumVertices();
          j++) {
        GEntity *entity = (*it)->getMeshElement(i)->getVertex(j)->onWhat();
        if(entity && entity != (*it)) {
          switch(entity->dim()) {
          case 0:
            if(vertices.find(static_cast<GVertex *>(entity)) ==
               vertices.end()) {
              vertices.insert(static_cast<GVertex *>(entity));
              numVertices += entity->getNumMeshVertices();
            }
            break;
          case 1:
            if(edges.find(static_cast<GEdge *>(entity)) == edges.end()) {
              edges.insert(static_cast<GEdge *>(entity));
              numVertices += entity->getNumMeshVertices();
            }
            break;
          case 2:
            if(faces.find(static_cast<GFace *>(entity)) == faces.end()) {
              faces.insert(static_cast<GFace *>(entity));
              numVertices += entity->getNumMeshVertices();
            }
            break;
          case 3:
            if(regions.find(static_cast<GRegion *>(entity)) == regions.end()) {
              regions.insert(static_cast<GRegion *>(entity));
              numVertices += entity->getNumMeshVertices();
            }
            break;
          default: break;
          }
        }
      }
    }
  }

  for(auto it = faces.begin(); it != faces.end(); ++it) {
    numVertices += (*it)->getNumMeshVertices();
    for(std::size_t i = 0; i < (*it)->getNumMeshElements(); i++) {
      for(std::size_t j = 0; j < (*it)->getMeshElement(i)->getNumVertices();
          j++) {
        GEntity *entity = (*it)->getMeshElement(i)->getVertex(j)->onWhat();
        if(entity && entity != (*it)) {
          switch(entity->dim()) {
          case 0:
            if(vertices.find(static_cast<GVertex *>(entity)) ==
               vertices.end()) {
              vertices.insert(static_cast<GVertex *>(entity));
              numVertices += entity->getNumMeshVertices();
            }
            break;
          case 1:
            if(edges.find(static_cast<GEdge *>(entity)) == edges.end()) {
              edges.insert(static_cast<GEdge *>(entity));
              numVertices += entity->getNumMeshVertices();
            }
            break;
          case 2:
            if(faces.find(static_cast<GFace *>(entity)) == faces.end()) {
              faces.insert(static_cast<GFace *>(entity));
              numVertices += entity->getNumMeshVertices();
            }
            break;
          case 3:
            if(regions.find(static_cast<GRegion *>(entity)) == regions.end()) {
              regions.insert(static_cast<GRegion *>(entity));
              numVertices += entity->getNumMeshVertices();
            }
            break;
          default: break;
          }
        }
      }
    }
  }

  for(auto it = regions.begin(); it != regions.end(); ++it) {
    numVertices += (*it)->getNumMeshVertices();
    for(std::size_t i = 0; i < (*it)->getNumMeshElements(); i++) {
      for(std::size_t j = 0; j < (*it)->getMeshElement(i)->getNumVertices();
          j++) {
        GEntity *entity = (*it)->getMeshElement(i)->getVertex(j)->onWhat();
        if(entity && entity != (*it)) {
          switch(entity->dim()) {
          case 0:
            if(vertices.find(static_cast<GVertex *>(entity)) ==
               vertices.end()) {
              vertices.insert(static_cast<GVertex *>(entity));
              numVertices += entity->getNumMeshVertices();
            }
            break;
          case 1:
            if(edges.find(static_cast<GEdge *>(entity)) == edges.end()) {
              edges.insert(static_cast<GEdge *>(entity));
              numVertices += entity->getNumMeshVertices();
            }
            break;
          case 2:
            if(faces.find(static_cast<GFace *>(entity)) == faces.end()) {
              faces.insert(static_cast<GFace *>(entity));
              numVertices += entity->getNumMeshVertices();
            }
            break;
          case 3:
            if(regions.find(static_cast<GRegion *>(entity)) == regions.end()) {
              regions.insert(static_cast<GRegion *>(entity));
              numVertices += entity->getNumMeshVertices();
            }
            break;
          default: break;
          }
        }
      }
    }
  }

  return numVertices;
}

static void getEntitiesToSave(GModel *const model, bool partitioned,
                              const std::vector<int> &partitionsToSave,
                              bool saveAll,
                              std::set<GRegion *, GEntityPtrLessThan> &regions,
                              std::set<GFace *, GEntityPtrLessThan> &faces,
                              std::set<GEdge *, GEntityPtrLessThan> &edges,
                              std::set<GVertex *, GEntityPtrLessThan> &vertices)
{
  auto matchesPartition = [&](const std::vector<int> &entityPartitions) {
    // if no partition is specified, save all partitions
    if(partitionsToSave.empty()) return true;
    for(int p : entityPartitions)
      if(std::binary_search(partitionsToSave.begin(), partitionsToSave.end(), p))
        return true;
    return false;
  };
  if(partitioned) {
    for(auto it = model->firstVertex(); it != model->lastVertex(); ++it) {
      if(CTX::instance()->mesh.saveWithoutOrphans && (*it)->isOrphan())
        continue;
      if((*it)->geomType() == GEntity::PartitionPoint) {
        partitionVertex *pv = static_cast<partitionVertex *>(*it);
        if(matchesPartition(pv->getPartitions()))
          vertices.insert(pv);
      }
    }
    for(auto it = model->firstEdge(); it != model->lastEdge(); ++it) {
      if(CTX::instance()->mesh.saveWithoutOrphans && (*it)->isOrphan())
        continue;
      if((*it)->geomType() == GEntity::PartitionCurve) {
        partitionEdge *pe = static_cast<partitionEdge *>(*it);
        if(matchesPartition(pe->getPartitions()))
          edges.insert(pe);
      }
    }
    for(auto it = model->firstFace(); it != model->lastFace(); ++it) {
      if(CTX::instance()->mesh.saveWithoutOrphans && (*it)->isOrphan())
        continue;
      if((*it)->geomType() == GEntity::PartitionSurface) {
        partitionFace *pf = static_cast<partitionFace *>(*it);
        if(matchesPartition(pf->getPartitions()))
          faces.insert(pf);
      }
    }
    for(auto it = model->firstRegion(); it != model->lastRegion(); ++it) {
      if((*it)->geomType() == GEntity::PartitionVolume) {
        partitionRegion *pr = static_cast<partitionRegion *>(*it);
        if(matchesPartition(pr->getPartitions()))
          regions.insert(pr);
      }
    }
  }
  else {
    for(auto it = model->firstVertex(); it != model->lastVertex(); ++it) {
      if(CTX::instance()->mesh.saveWithoutOrphans && (*it)->isOrphan())
        continue;
      if((*it)->geomType() != GEntity::PartitionPoint &&
         (saveAll || (!saveAll && (*it)->getPhysicalEntities().size() != 0)))
        vertices.insert(*it);
    }
    for(auto it = model->firstEdge(); it != model->lastEdge(); ++it) {
      if(CTX::instance()->mesh.saveWithoutOrphans && (*it)->isOrphan())
        continue;
      if((*it)->geomType() != GEntity::PartitionCurve &&
         (saveAll || (!saveAll && (*it)->getPhysicalEntities().size() != 0)))
        edges.insert(*it);
    }
    for(auto it = model->firstFace(); it != model->lastFace(); ++it) {
      if(CTX::instance()->mesh.saveWithoutOrphans && (*it)->isOrphan())
        continue;
      if((*it)->geomType() != GEntity::PartitionSurface &&
         (saveAll || (!saveAll && (*it)->getPhysicalEntities().size() != 0)))
        faces.insert(*it);
    }
    for(auto it = model->firstRegion(); it != model->lastRegion(); ++it) {
      if((*it)->geomType() != GEntity::PartitionVolume &&
         (saveAll || (!saveAll && (*it)->getPhysicalEntities().size() != 0)))
        regions.insert(*it);
    }
  }
}

static void
writeMSH4Nodes(GModel *const model, FILE *fp, bool partitioned,
               const std::vector<int> &partitionsToSave, bool binary,
               int saveParametric,
               double scalingFactor, bool saveAll, double version,
               EntityToVerticesMap &entitiesWithSubsetToExport)
{
  std::set<GRegion *, GEntityPtrLessThan> regions;
  std::set<GFace *, GEntityPtrLessThan> faces;
  std::set<GEdge *, GEntityPtrLessThan> edges;
  std::set<GVertex *, GEntityPtrLessThan> vertices;
  getEntitiesToSave(model, partitioned, partitionsToSave, saveAll, regions,
                    faces, edges, vertices);

  // Add entities referenced by elements but not initially included (old
  // behavior) Skip when using entitiesWithSubsetToExport (overlap code handles
  // this)
  if(entitiesWithSubsetToExport.empty() &&
     !(saveAll && !partitioned && !CTX::instance()->mesh.saveWithoutOrphans)) {
    getAdditionalEntities(regions, faces, edges, vertices);
  }

  std::size_t numNodes = 0;
  auto incrementNodes = [&](const auto &entities) {
    for(const auto &entity : entities) {
      size_t toAdd = entity->getNumMeshVertices();
      if(auto it = entitiesWithSubsetToExport.find(entity);
         it != entitiesWithSubsetToExport.end()) {
        toAdd = it->second.size();
      }
      numNodes += toAdd;
    }
  };

  for(auto &[entity, data] : entitiesWithSubsetToExport) {
    auto gv = dynamic_cast<GVertex *>(entity);
    if(gv) vertices.insert(gv);
    auto ge = dynamic_cast<GEdge *>(entity);
    if(ge) edges.insert(ge);
    auto gf = dynamic_cast<GFace *>(entity);
    if(gf) faces.insert(gf);
    auto gr = dynamic_cast<GRegion *>(entity);
    if(gr) regions.insert(gr);
    // In debugging we used to check no owned entity was partially saved. It
    // should not happen, by design.
  }

  incrementNodes(vertices);
  incrementNodes(edges);
  incrementNodes(faces);
  incrementNodes(regions);

  if(!numNodes) return;

  fprintf(fp, "$Nodes\n");

  std::size_t minTag = std::numeric_limits<std::size_t>::max(), maxTag = 0;
  auto upgradeMinMaxTag = [&](GEntity *entity) {
    auto it = entitiesWithSubsetToExport.find(entity);
    if(it == entitiesWithSubsetToExport.end()) {
      for(std::size_t i = 0; i < entity->getNumMeshVertices(); i++) {
        minTag = std::min(minTag, entity->getMeshVertex(i)->getNum());
        maxTag = std::max(maxTag, entity->getMeshVertex(i)->getNum());
      }
    }
    else {
      for(const auto &mv : it->second) {
        minTag = std::min(minTag, mv->getNum());
        maxTag = std::max(maxTag, mv->getNum());
      }
    }
  };

  for(auto entity : vertices) { upgradeMinMaxTag(entity); }
  for(auto entity : edges) { upgradeMinMaxTag(entity); }
  for(auto entity : faces) { upgradeMinMaxTag(entity); }
  for(auto entity : regions) { upgradeMinMaxTag(entity); }

  if(binary) {
    std::size_t numSection =
      vertices.size() + edges.size() + faces.size() + regions.size();
    fwrite(&numSection, sizeof(std::size_t), 1, fp);
    fwrite(&numNodes, sizeof(std::size_t), 1, fp);
    fwrite(&minTag, sizeof(std::size_t), 1, fp);
    fwrite(&maxTag, sizeof(std::size_t), 1, fp);
  }
  else {
    if(version >= 4.1) {
      fprintf(fp, "%zu %zu %zu %zu\n",
              vertices.size() + edges.size() + faces.size() + regions.size(),
              numNodes, minTag, maxTag);
    }
    else {
      fprintf(fp, "%zu %zu\n",
              vertices.size() + edges.size() + faces.size() + regions.size(),
              numNodes);
    }
  }

  std::vector<std::size_t> tags;
  std::vector<double> coord;
  auto saveEntity = [&](GEntity *entity) {
    auto subset = entitiesWithSubsetToExport.find(entity);
    if(subset == entitiesWithSubsetToExport.end()) {
      // normal case: save all mesh vertices on this entity
      writeMSH4EntityNodes(entity, fp, binary, saveParametric, scalingFactor,
                           version, entity->getMeshVertexBegin(),
                           entity->getMeshVertexEnd(),
                           entity->getNumMeshVertices(), tags, coord);
    }
    else {
      writeMSH4EntityNodes(entity, fp, binary, saveParametric, scalingFactor,
                           version, subset->second.begin(),
                           subset->second.end(), subset->second.size(), tags,
                           coord);
    }
  };

  for(GVertex *entity : vertices) { saveEntity(entity); }
  for(GEdge *entity : edges) { saveEntity(entity); }
  for(GFace *entity : faces) { saveEntity(entity); }
  for(GRegion *entity : regions) { saveEntity(entity); }

  if(binary) fprintf(fp, "\n");

  fprintf(fp, "$EndNodes\n");
}

// The record of a polytope as size_t values (see readMSH4Polytopes()); lines
// gets where the lines of the ASCII layout start
static void writeMSH4Polytope(MElement *e, std::vector<std::size_t> &values,
                              std::vector<std::size_t> &lines)
{
  values.push_back(e->getNum());
  if(e->getTypeForMSH() == MSH_POLYG_) {
    MPolygon *polygon = static_cast<MPolygon *>(e);
    std::size_t numNodes = polygon->getNumPrimaryVertices();
    values.push_back(numNodes);
    for(std::size_t j = 0; j < numNodes; j++)
      values.push_back(polygon->getVertex(j)->getNum());
    int numTriangles =
      polygon->hasGivenTriangles() ? polygon->getNumTriangles() : 0;
    lines.push_back(values.size());
    values.push_back(numTriangles);
    for(int j = 0; j < numTriangles; j++) {
      MTriangle tri = polygon->getTriangle(j);
      for(int k = 0; k < 3; k++) values.push_back(tri.getVertex(k)->getNum());
    }
  }
  else {
    MPolyhedron *polyhedron = static_cast<MPolyhedron *>(e);
    int numPolygons = polyhedron->getNumPolygons();
    values.push_back(numPolygons);
    for(int j = 0; j < numPolygons; j++) {
      int i0 = polyhedron->getPolygonStart(j);
      int i1 = polyhedron->getPolygonStart(j + 1);
      lines.push_back(values.size());
      values.push_back(i1 - i0);
      for(int k = i0; k < i1; k++)
        values.push_back(polyhedron->getPolygonVertex(k)->getNum());
    }
    int numTetrahedra =
      polyhedron->hasGivenTetrahedra() ? polyhedron->getNumTetrahedra() : 0;
    lines.push_back(values.size());
    values.push_back(numTetrahedra);
    for(int j = 0; j < numTetrahedra; j++) {
      MTetrahedron tet = polyhedron->getTetrahedron(j);
      for(int k = 0; k < 4; k++) values.push_back(tet.getVertex(k)->getNum());
    }
  }
}

// Element tags are accumulated while the elements are collected; the section
// header reads the resulting range
struct msh4TagRange {
  std::size_t minTag = std::numeric_limits<std::size_t>::max();
  std::size_t maxTag = 0;
  void add(const MElement *e)
  {
    const std::size_t num = e->getNum();
    if(num < minTag) minTag = num;
    if(num > maxTag) maxTag = num;
  }
};

static void writeMSH4Polytopes(
  FILE *fp, bool binary,
  std::map<std::pair<int, int>, std::vector<MElement *>> polytopesByType[4],
  std::size_t &numPolytopes, const msh4TagRange &tagRange)
{
  if(!numPolytopes) return;

  fprintf(fp, "$Polytopes\n");

  std::size_t numSection = 0;
  for(int dim = 0; dim <= 3; dim++) numSection += polytopesByType[dim].size();

  if(binary) {
    fwrite(&numSection, sizeof(std::size_t), 1, fp);
    fwrite(&numPolytopes, sizeof(std::size_t), 1, fp);
    fwrite(&tagRange.minTag, sizeof(std::size_t), 1, fp);
    fwrite(&tagRange.maxTag, sizeof(std::size_t), 1, fp);
  }
  else {
    fprintf(fp, "%zu %zu %zu %zu\n", numSection, numPolytopes,
            tagRange.minTag, tagRange.maxTag);
  }

  for(int dim = 0; dim <= 3; dim++) {
    for(auto it = polytopesByType[dim].begin();
        it != polytopesByType[dim].end(); ++it) {
      int entityTag = it->first.first;
      int elmType = it->first.second;
      std::size_t numElm = it->second.size();
      if(binary) {
        fwrite(&dim, sizeof(int), 1, fp);
        fwrite(&entityTag, sizeof(int), 1, fp);
        fwrite(&elmType, sizeof(int), 1, fp);
        fwrite(&numElm, sizeof(std::size_t), 1, fp);
      }
      else {
        fprintf(fp, "%d %d %d %zu\n", dim, entityTag, elmType, numElm);
      }

      // the records, with where each starts
      std::vector<std::size_t> values, offsets(1, 0), lines;
      for(std::size_t i = 0; i < numElm; i++) {
        writeMSH4Polytope(it->second[i], values, lines);
        offsets.push_back(values.size());
      }
      if(binary) {
        fwrite(&offsets[0], sizeof(std::size_t), offsets.size(), fp);
        if(!values.empty())
          fwrite(&values[0], sizeof(std::size_t), values.size(), fp);
      }
      else {
        for(std::size_t i = 0; i < offsets.size(); i++)
          fprintf(fp, "%zu%s", offsets[i],
                  (i + 1 == offsets.size() || (i + 1) % 10 == 0) ? "\n" : " ");
        std::size_t l = 0;
        for(std::size_t i = 0; i < numElm; i++) {
          bool start = true;
          for(std::size_t k = offsets[i]; k < offsets[i + 1]; k++) {
            if(l < lines.size() && lines[l] == k) {
              fprintf(fp, "\n");
              l++;
              start = true;
            }
            fprintf(fp, start ? "%zu" : " %zu", values[k]);
            start = false;
          }
          fprintf(fp, "\n");
        }
      }
    }
  }

  if(binary) fprintf(fp, "\n");

  fprintf(fp, "$EndPolytopes\n");
}

template <class E>
static void collectMSH4Elements(
  int entityTag, const std::vector<E *> &elements,
  std::map<std::pair<int, int>, std::vector<MElement *>> &byType,
  std::size_t &count, msh4TagRange &tagRange)
{
  count += elements.size();
  // elements of an entity usually share one type; look the block up only on a
  // change
  int type = 0;
  std::vector<MElement *> *block = nullptr;
  for(E *e : elements) {
    const int t = e->getTypeForMSH();
    if(!block || t != type) {
      type = t;
      block = &byType[std::make_pair(entityTag, t)];
    }
    block->push_back(e);
    tagRange.add(e);
  }
}

static void
writeMSH4ElementsGeneric(FILE *fp, const std::vector<MElement *> &elements,
                         int elmType, std::vector<std::size_t> &buffer)
{
  const std::size_t N = elements.size();
  const int numVertPerElm = MElement::getInfoMSH(elmType);
  const std::size_t n = 1 + numVertPerElm, block = 1 << 20;
  const std::size_t need = std::min(N, block) * n;
  if(buffer.size() < need) buffer.resize(need);
  for(std::size_t first = 0; first < N; first += block) {
    const std::size_t last = std::min(N, first + block);
    std::size_t k = 0;
    for(std::size_t i = first; i < last; i++) {
      MElement *e = elements[i];
      buffer[k] = e->getNum();
      for(int j = 0; j < numVertPerElm; j++)
        buffer[k + 1 + j] = e->getVertex(j)->getNum();
      k += n;
    }
    fwrite(buffer.data(), sizeof(std::size_t), k, fp);
  }
}

// First-order blocks are keyed by MSH type, so all their elements share the
// concrete vertex layout; the base getNum and getVertex avoid virtual calls
template <class E, int NumVert>
static void
writeMSH4ElementsTyped(FILE *fp, const std::vector<MElement *> &elements,
                       std::vector<std::size_t> &buffer)
{
  const std::size_t N = elements.size();
  const std::size_t n = 1 + NumVert, block = 1 << 20;
  const std::size_t need = std::min(N, block) * n;
  if(buffer.size() < need) buffer.resize(need);
  for(std::size_t first = 0; first < N; first += block) {
    const std::size_t last = std::min(N, first + block);
    std::size_t k = 0;
    for(std::size_t i = first; i < last; i++) {
      E *e = static_cast<E *>(elements[i]);
      buffer[k] = e->MElement::getNum();
      for(int j = 0; j < NumVert; j++)
        buffer[k + 1 + j] = e->E::getVertex(j)->getNum();
      k += n;
    }
    fwrite(buffer.data(), sizeof(std::size_t), k, fp);
  }
}

static void writeMSH4Elements(
  GModel *const model, FILE *fp, bool partitioned,
  const std::vector<int> &partitionsToSave, bool binary, bool saveAll,
  double version,
  const std::variant<std::monostate, CoveredElementsMap<2>,
                     CoveredElementsMap<3>> &overlapElements,
  const std::map<std::pair<int, int>, std::vector<MElement *>> &ghostElements)
{
  /**
   * If the mesh is partitioned and only one partition is saved, we save
   * 1) elements on an entity belonging to (at least) this partition
   * 2) overlap boundary elements if there is an overlap
   * 3) overlapped entities, with only the subset of elements actually used by
   * the overlaps
   */

  std::set<GRegion *, GEntityPtrLessThan> regions;
  std::set<GFace *, GEntityPtrLessThan> faces;
  std::set<GEdge *, GEntityPtrLessThan> edges;
  std::set<GVertex *, GEntityPtrLessThan> vertices;
  getEntitiesToSave(model, partitioned, partitionsToSave, saveAll, regions,
                    faces, edges, vertices);

  const int overlapDim = model->overlapDim();
  std::unordered_set<GEdge *> overlapBnd2D;
  std::unordered_set<GFace *> overlapBnd3D;

  auto addOverlapBoundaries = [&](const auto &map, auto &container) {
    using ContainerType =
      std::remove_cv_t<std::remove_reference_t<decltype(container)>>;
    for(const auto &[parent, vecOfEntities] : map) {
      for(const auto &entity : vecOfEntities) {
        auto partitions = entity->getPartitions();
        if(partitions.size() != 1)
          Msg::Error("Overlap boundary with more than one partition.");
        int partition = *partitions.begin();
        if(std::binary_search(partitionsToSave.begin(), partitionsToSave.end(), partition)) {
          if constexpr(std::is_same_v<ContainerType,
                                      std::unordered_set<GEdge *>>) {
            auto cast = static_cast<GEdge *>(entity);
            if(!cast) Msg::Error("Expected GEdge for 2D overlap boundary.");
            edges.insert(cast);
            overlapBnd2D.insert(cast);
          }
          else if constexpr(std::is_same_v<ContainerType,
                                           std::unordered_set<GFace *>>) {
            auto cast = static_cast<GFace *>(entity);
            if(!cast) Msg::Error("Expected GFace for 3D overlap boundary.");
            faces.insert(cast);
            overlapBnd3D.insert(cast);
          }
          else {
            Msg::Error("Unsupported overlap boundary type.");
          }
        }
      }
    }
  };

  for(const auto &mgr : model->getOverlapManagers()) {
    addOverlapBoundaries(mgr.getOverlapInnerBoundaries2D(), overlapBnd2D);
    addOverlapBoundaries(mgr.getOverlapOfBoundaries2D(), overlapBnd2D);
    addOverlapBoundaries(mgr.getInnerBoundariesOnInterface2D(), overlapBnd2D);
    addOverlapBoundaries(mgr.getOverlapInnerBoundaries3D(), overlapBnd3D);
    addOverlapBoundaries(mgr.getOverlapOfBoundaries3D(), overlapBnd3D);
    addOverlapBoundaries(mgr.getInnerBoundariesOnInterface3D(), overlapBnd3D);
  }

  std::map<std::pair<int, int>, std::vector<MElement *>> elementsByType[4];
  std::size_t numElements = 0;
  std::map<std::pair<int, int>, std::vector<MElement *>> polytopesByType[4];
  std::size_t numPolytopes = 0;
  msh4TagRange elementTags, polytopeTags;

  for(auto it = vertices.begin(); it != vertices.end(); ++it) {
    if(!saveAll && (*it)->physicals.size() == 0) continue;

    collectMSH4Elements((*it)->tag(), (*it)->points, elementsByType[0],
                        numElements, elementTags);
  }

  for(auto it = edges.begin(); it != edges.end(); ++it) {
    if(!saveAll && (*it)->physicals.size() == 0 && overlapBnd2D.count(*it) == 0)
      continue;

    collectMSH4Elements((*it)->tag(), (*it)->lines, elementsByType[1],
                        numElements, elementTags);
  }

  for(auto it = faces.begin(); it != faces.end(); ++it) {
    if(!saveAll && (*it)->physicals.size() == 0 &&
       overlapBnd3D.count(*it) == 0)
      continue;

    collectMSH4Elements((*it)->tag(), (*it)->triangles, elementsByType[2],
                        numElements, elementTags);
    collectMSH4Elements((*it)->tag(), (*it)->quadrangles, elementsByType[2],
                        numElements, elementTags);
    collectMSH4Elements((*it)->tag(), (*it)->polygons, polytopesByType[2],
                        numPolytopes, polytopeTags);
  }

  // Overlap faces - TODO: ensure it's exported only if not all partitions are
  // saved
  if(overlapDim == 2) {
    auto overlapFaces = std::get_if<CoveredElementsMap<2>>(&overlapElements);
    if(overlapFaces) {
      for(const auto &[pface, elements] : *overlapFaces) {
        int tag = pface->tag();
        // Skip only if the loop above actually wrote this entity's elements:
        // elements are referenced by tag in $Overlaps2D and the reader has no
        // tolerance for missing ones, so the physicals/saveAll filter must not
        // drop them
        if(faces.count(pface) && (saveAll || pface->physicals.size()))
          continue; // already saved

        numElements += elements.size();
        for(const auto &element : elements) {
          std::pair<int, int> p(tag, element->getTypeForMSH());
          elementsByType[2][p].push_back(element);
          elementTags.add(element);
        }
      }
    }
  }

  for(auto it = regions.begin(); it != regions.end(); ++it) {
    if(!saveAll && (*it)->physicals.size() == 0) continue;

    collectMSH4Elements((*it)->tag(), (*it)->tetrahedra, elementsByType[3],
                        numElements, elementTags);
    collectMSH4Elements((*it)->tag(), (*it)->hexahedra, elementsByType[3],
                        numElements, elementTags);
    collectMSH4Elements((*it)->tag(), (*it)->prisms, elementsByType[3],
                        numElements, elementTags);
    collectMSH4Elements((*it)->tag(), (*it)->pyramids, elementsByType[3],
                        numElements, elementTags);
    collectMSH4Elements((*it)->tag(), (*it)->trihedra, elementsByType[3],
                        numElements, elementTags);
    collectMSH4Elements((*it)->tag(), (*it)->polyhedra, polytopesByType[3],
                        numPolytopes, polytopeTags);
  }

  // Overlap regions - TODO: ensure it's exported only if not all partitions are
  // saved
  if(overlapDim == 3) {
    auto overlapRegions = std::get_if<CoveredElementsMap<3>>(&overlapElements);
    if(overlapRegions) {
      for(const auto &[pregion, elements] : *overlapRegions) {
        int tag = pregion->tag();
        // Skip only if the loop above actually wrote this entity's elements:
        // elements are referenced by tag in $Overlaps3D and the reader has no
        // tolerance for missing ones, so the physicals/saveAll filter must not
        // drop them
        if(regions.count(pregion) && (saveAll || pregion->physicals.size()))
          continue; // already saved

        numElements += elements.size();
        for(const auto &element : elements) {
          std::pair<int, int> p(tag, element->getTypeForMSH());
          elementsByType[3][p].push_back(element);
          elementTags.add(element);
        }
      }
    }
  }

  // the ghost cells of the partitions saved, in their partition entities
  // (unless saved there already, as elements covered by overlaps)
  for(auto &g : ghostElements) {
    const int dim = g.first.first, tag = g.first.second;
    std::unordered_set<MElement *> saved;
    for(auto &b : elementsByType[dim])
      if(b.first.first == tag) saved.insert(b.second.begin(), b.second.end());
    for(MElement *e : g.second) {
      if(saved.count(e)) continue;
      elementsByType[dim][std::make_pair(tag, e->getTypeForMSH())].push_back(e);
      elementTags.add(e);
      numElements++;
    }
  }

  if(numElements) {
    fprintf(fp, "$Elements\n");

    std::size_t numSection = 0;
    for(int dim = 0; dim <= 3; dim++) numSection += elementsByType[dim].size();

    if(binary) {
      fwrite(&numSection, sizeof(std::size_t), 1, fp);
      fwrite(&numElements, sizeof(std::size_t), 1, fp);
      fwrite(&elementTags.minTag, sizeof(std::size_t), 1, fp);
      fwrite(&elementTags.maxTag, sizeof(std::size_t), 1, fp);
    }
    else {
      if(version >= 4.1)
        fprintf(fp, "%zu %zu %zu %zu\n", numSection, numElements,
                elementTags.minTag, elementTags.maxTag);
      else
        fprintf(fp, "%zu %zu\n", numSection, numElements);
    }

    std::vector<std::size_t> tags;
    for(int dim = 0; dim <= 3; dim++) {
      for(auto it = elementsByType[dim].begin();
          it != elementsByType[dim].end(); ++it) {
        int entityTag = it->first.first;
        int elmType = it->first.second;
        std::size_t numElm = it->second.size();
        if(binary) {
          fwrite(&dim, sizeof(int), 1, fp);
          fwrite(&entityTag, sizeof(int), 1, fp);
          fwrite(&elmType, sizeof(int), 1, fp);
          fwrite(&numElm, sizeof(std::size_t), 1, fp);
        }
        else {
          fprintf(fp, "%d %d %d %zu\n", (version >= 4.1) ? dim : entityTag,
                  (version >= 4.1) ? entityTag : dim, elmType, numElm);
        }

        std::size_t N = it->second.size();
        if(binary) {
          // by blocks: a buffer for all the elements of a large mesh (16 GB
          // for 400M tets) on top of the mesh itself is what gets paged out
          switch(elmType) {
          case MSH_PNT:
            writeMSH4ElementsTyped<MPoint, 1>(fp, it->second, tags);
            break;
          case MSH_LIN_2:
            writeMSH4ElementsTyped<MLine, 2>(fp, it->second, tags);
            break;
          case MSH_TRI_3:
            writeMSH4ElementsTyped<MTriangle, 3>(fp, it->second, tags);
            break;
          case MSH_QUA_4:
            writeMSH4ElementsTyped<MQuadrangle, 4>(fp, it->second, tags);
            break;
          case MSH_TET_4:
            writeMSH4ElementsTyped<MTetrahedron, 4>(fp, it->second, tags);
            break;
          case MSH_HEX_8:
            writeMSH4ElementsTyped<MHexahedron, 8>(fp, it->second, tags);
            break;
          case MSH_PRI_6:
            writeMSH4ElementsTyped<MPrism, 6>(fp, it->second, tags);
            break;
          case MSH_PYR_5:
            writeMSH4ElementsTyped<MPyramid, 5>(fp, it->second, tags);
            break;
          case MSH_TRIH_4:
            writeMSH4ElementsTyped<MTrihedron, 4>(fp, it->second, tags);
            break;
          default:
            writeMSH4ElementsGeneric(fp, it->second, elmType, tags);
            break;
          }
        }
        else {
          std::vector<char> line;
          for(std::size_t i = 0; i < N; i++) {
            MElement *e = it->second[i];
            std::size_t nv = e->getNumVertices();
            line.resize(25 * (nv + 1) + 1);
            char *p = writeMSH4Number(line.data(), e->getNum());
            *p++ = ' ';
            for(std::size_t j = 0; j < nv; j++) {
              p = writeMSH4Number(p, e->getVertex(j)->getNum());
              *p++ = ' ';
            }
            *p++ = '\n';
            fwrite(line.data(), 1, p - line.data(), fp);
          }
        }
      }
    }

    if(binary) fprintf(fp, "\n");

    fprintf(fp, "$EndElements\n");
  }

  if(numPolytopes && version < 4.2)
    Msg::Warning("Skipping %zu polygons and polyhedra: use MSH 4.2",
                 numPolytopes);
  else if(numPolytopes)
    writeMSH4Polytopes(fp, binary, polytopesByType, numPolytopes,
                       polytopeTags);
}

// The mesh edges or faces of the elements of the partitions to save, as
// indices in the set, in its order (edgesOf(e, keys) gives the edges or faces
// of an element)
template <class Set, class F>
static void edgesOrFacesToSave(GModel *const model, const Set &set,
                               bool partitioned,
                               const std::vector<int> &partitionsToSave,
                               F edgesOf, std::vector<std::size_t> &subset)
{
  std::set<GRegion *, GEntityPtrLessThan> regions;
  std::set<GFace *, GEntityPtrLessThan> faces;
  std::set<GEdge *, GEntityPtrLessThan> edges;
  std::set<GVertex *, GEntityPtrLessThan> vertices;
  getEntitiesToSave(model, partitioned, partitionsToSave, true, regions, faces,
                    edges, vertices);
  std::vector<GEntity *> entities(vertices.begin(), vertices.end());
  entities.insert(entities.end(), edges.begin(), edges.end());
  entities.insert(entities.end(), faces.begin(), faces.end());
  entities.insert(entities.end(), regions.begin(), regions.end());
  for(const auto &mgr : model->getOverlapManagers()) {
    for(const auto &of : std::get<0>(mgr.getAllOverlaps()))
      if(std::binary_search(partitionsToSave.begin(), partitionsToSave.end(),
                            of->owningPartition()))
        entities.push_back(of);
    for(const auto &orr : std::get<1>(mgr.getAllOverlaps()))
      if(std::binary_search(partitionsToSave.begin(), partitionsToSave.end(),
                            orr->owningPartition()))
        entities.push_back(orr);
  }
  std::vector<MElement *> elements;
  for(auto ge : entities)
    for(std::size_t k = 0; k < ge->getNumMeshElements(); k++)
      elements.push_back(ge->getMeshElement(k));
  // (the lookups are read-only once the index is built)
  set.index();
  int nthreads = CTX::instance()->numThreadsFor(elements.size(), 10000);
  std::vector<std::vector<std::size_t>> found(nthreads);
#pragma omp parallel for schedule(static, 1) num_threads(nthreads)
  for(int t = 0; t < nthreads; t++) {
    std::vector<typename Set::key_type> keys;
    for(std::size_t j = elements.size() * t / nthreads;
        j < elements.size() * (t + 1) / nthreads; j++) {
      edgesOf(elements[j], keys);
      for(auto &key : keys) {
        std::size_t i = set.indexOf(key);
        if(i != Set::npos) found[t].push_back(i);
      }
    }
  }
  subset.clear();
  for(auto &f : found) subset.insert(subset.end(), f.begin(), f.end());
  std::sort(subset.begin(), subset.end());
  subset.erase(std::unique(subset.begin(), subset.end()), subset.end());
}

// f(entry) for the edges or faces to write: all of them, or those of the
// partitions to save
template <class Set, class F, class G>
static std::size_t
forEdgesOrFacesToSave(GModel *const model, const Set &set, bool partitioned,
                      const std::vector<int> &partitionsToSave, F edgesOf, G f)
{
  if(partitionsToSave.empty() || !partitioned) {
    for(const auto &entry : set) f(entry);
    return set.size();
  }
  std::vector<std::size_t> subset;
  edgesOrFacesToSave(model, set, partitioned, partitionsToSave, edgesOf,
                     subset);
  for(auto i : subset) f(set[i]);
  return subset.size();
}

static void writeMSH4Edges(GModel *const model, FILE *fp, bool binary,
                           bool partitioned,
                           const std::vector<int> &partitionsToSave)
{
  auto edgesOf = [](MElement *e, std::vector<MEdge> &keys) {
    keys.resize(e->getNumEdges());
    for(int k = 0; k < e->getNumEdges(); k++) keys[k] = e->getEdge(k);
  };
  // each edge is its tag followed by its 2 node tags
  std::vector<std::size_t> data;
  std::size_t numEdges = forEdgesOrFacesToSave(
    model, model->getMEdges(), partitioned, partitionsToSave, edgesOf,
    [&](const GModel::MEdgeSet::value_type &entry) {
      data.insert(data.end(), {entry.second, entry.first.getVertex(0)->getNum(),
                               entry.first.getVertex(1)->getNum()});
    });
  if(!numEdges) return;

  fprintf(fp, "$Edges\n");
  if(binary) {
    fwrite(&numEdges, sizeof(std::size_t), 1, fp);
    fwrite(data.data(), sizeof(std::size_t), data.size(), fp);
    fprintf(fp, "\n");
  }
  else {
    fprintf(fp, "%zu\n", numEdges);
    for(std::size_t k = 0; k < numEdges; k++)
      fprintf(fp, "%zu %zu %zu\n", data[3 * k], data[3 * k + 1],
              data[3 * k + 2]);
  }
  fprintf(fp, "$EndEdges\n");
}

static void writeMSH4Faces(GModel *const model, FILE *fp, bool binary,
                           bool partitioned,
                           const std::vector<int> &partitionsToSave,
                           double version)
{
  auto facesOf = [](MElement *e, std::vector<MFace> &keys) {
    keys.resize(e->getNumFaces());
    for(int k = 0; k < e->getNumFaces(); k++) keys[k] = e->getFace(k);
  };
  // one block per number of nodes: each face is its tag followed by its node
  // tags
  std::map<std::size_t, std::vector<std::size_t>> blocks;
  forEdgesOrFacesToSave(model, model->getMFaces(), partitioned,
                        partitionsToSave, facesOf,
                        [&](const GModel::MFaceSet::value_type &entry) {
                          std::size_t numNodes = entry.first.getNumVertices();
                          std::vector<std::size_t> &data = blocks[numNodes];
                          data.push_back(entry.second);
                          for(std::size_t j = 0; j < numNodes; j++)
                            data.push_back(entry.first.getVertex(j)->getNum());
                        });
  // (before MSH 4.2: the numbers of triangles and quadrangles, and no block
  // headers)
  if(version < 4.2) {
    if(blocks.size() > blocks.count(3) + blocks.count(4))
      Msg::Warning("Skipping faces with more than 4 nodes: use MSH 4.2");
    for(auto it = blocks.begin(); it != blocks.end();)
      it =
        (it->first == 3 || it->first == 4) ? std::next(it) : blocks.erase(it);
  }
  if(blocks.empty()) return;
  std::size_t numFaces = 0;
  for(auto &[numNodes, data] : blocks) numFaces += data.size() / (numNodes + 1);
  std::size_t header[2] = {blocks.size(), numFaces};
  if(version < 4.2) {
    header[0] = blocks.count(3) ? blocks[3].size() / 4 : 0;
    header[1] = blocks.count(4) ? blocks[4].size() / 5 : 0;
  }

  fprintf(fp, "$Faces\n");
  if(binary)
    fwrite(header, sizeof(std::size_t), 2, fp);
  else
    fprintf(fp, "%zu %zu\n", header[0], header[1]);
  for(auto &[numNodes, data] : blocks) {
    std::size_t n = data.size() / (numNodes + 1);
    if(version >= 4.2) {
      std::size_t h[2] = {numNodes, n};
      if(binary)
        fwrite(h, sizeof(std::size_t), 2, fp);
      else
        fprintf(fp, "%zu %zu\n", h[0], h[1]);
    }
    if(binary) { fwrite(data.data(), sizeof(std::size_t), data.size(), fp); }
    else {
      for(std::size_t k = 0; k < n; k++) {
        const std::size_t *d = &data[(numNodes + 1) * k];
        fprintf(fp, "%zu", d[0]);
        for(std::size_t j = 1; j <= numNodes; j++) fprintf(fp, " %zu", d[j]);
        fprintf(fp, "\n");
      }
    }
  }
  if(binary) fprintf(fp, "\n");
  fprintf(fp, "$EndFaces\n");
}

// (only the links between the entities written, if given)
static void writeMSH4PeriodicNodes(GModel *const model, FILE *fp, bool binary,
                                   double version,
                                   const msh4EntitySets *written = nullptr,
                                   const msh4EntitySets *writtenPartition =
                                     nullptr)
{
  // To avoid saving correspondences bwteen nodes that are not saved (either in
  // the same file or not at all, e.g. in the partitioned case, or simply if
  // some physical entities are not defined), we could only apply the code below
  // to the entities returned by getEntitiesForNodes().

  // The current choice is to save everything, and not complain if a node is not
  // found when reading the file. This should be reevaluated at some point.

  auto isWritten = [&](GEntity *e) {
    return !written || written->has(e) ||
           (writtenPartition && writtenPartition->has(e));
  };
  std::size_t count = 0;
  std::vector<GEntity *> entities, linked;
  model->getEntities(entities);
  for(std::size_t i = 0; i < entities.size(); i++) {
    GEntity *master = entities[i]->getMeshMaster();
    if(master != entities[i] && isWritten(entities[i]) && isWritten(master))
      linked.push_back(entities[i]);
  }
  entities.swap(linked);
  count = entities.size();

  if(!count) return;

  fprintf(fp, "$Periodic\n");

  if(binary) { fwrite(&count, sizeof(std::size_t), 1, fp); }
  else {
    fprintf(fp, "%zu\n", count);
  }

  for(std::size_t i = 0; i < entities.size(); i++) {
    GEntity *g_slave = entities[i];
    GEntity *g_master = g_slave->getMeshMaster();

    if(g_slave != g_master) {
      std::map<MVertex *, MVertex *, MVertexPtrLessThan> corrVert;
      corrVert.insert(g_slave->correspondingVertices.begin(),
                      g_slave->correspondingVertices.end());
      if(CTX::instance()->mesh.hoSavePeriodic || g_slave->getParentEntity())
        corrVert.insert(g_slave->correspondingHighOrderVertices.begin(),
                        g_slave->correspondingHighOrderVertices.end());

      if(binary) {
        int gSlaveDim = g_slave->dim();
        int gSlaveTag = g_slave->tag();
        int gMasterTag = g_master->tag();
        fwrite(&gSlaveDim, sizeof(int), 1, fp);
        fwrite(&gSlaveTag, sizeof(int), 1, fp);
        fwrite(&gMasterTag, sizeof(int), 1, fp);

        if(g_slave->affineTransform.size() == 16) {
          std::size_t numAffine = 16;
          fwrite(&numAffine, sizeof(std::size_t), 1, fp);
          for(int j = 0; j < 16; j++) {
            double value = g_slave->affineTransform[j];
            fwrite(&value, sizeof(double), 1, fp);
          }
        }
        else {
          std::size_t numAffine = 0;
          fwrite(&numAffine, sizeof(std::size_t), 1, fp);
        }

        std::size_t corrVertSize = corrVert.size();
        fwrite(&corrVertSize, sizeof(std::size_t), 1, fp);

        for(auto it = corrVert.begin(); it != corrVert.end(); ++it) {
          std::size_t numFirst = it->first->getNum();
          std::size_t numSecond = it->second->getNum();
          fwrite(&numFirst, sizeof(std::size_t), 1, fp);
          fwrite(&numSecond, sizeof(std::size_t), 1, fp);
        }
      }
      else {
        fprintf(fp, "%d %d %d\n", g_slave->dim(), g_slave->tag(),
                g_master->tag());

        if(version >= 4.1) {
          if(g_slave->affineTransform.size() == 16) {
            fprintf(fp, "16");
            for(int j = 0; j < 16; j++)
              fprintf(fp, " %.16g", g_slave->affineTransform[j]);
            fprintf(fp, "\n");
          }
          else {
            fprintf(fp, "0\n");
          }
        }
        else {
          if(g_slave->affineTransform.size() == 16) {
            fprintf(fp, "Affine");
            for(int j = 0; j < 16; j++)
              fprintf(fp, " %.16g", g_slave->affineTransform[j]);
            fprintf(fp, "\n");
          }
        }

        fprintf(fp, "%zu\n", corrVert.size());

        for(auto it = corrVert.begin(); it != corrVert.end(); ++it) {
          fprintf(fp, "%zu %zu\n", it->first->getNum(), it->second->getNum());
        }
      }
    }
  }

  if(binary) fprintf(fp, "\n");
  fprintf(fp, "$EndPeriodic\n");
}

// The ghost cells of each partition (see GModel::getGhostCells()), by the
// dimension and tag of the partition entity of their elements: only those of
// the elements saved
typedef std::vector<std::map<std::pair<int, int>, std::vector<MElement *>>>
  msh4GhostCells;
static void getMSH4GhostCells(GModel *const model, bool saveAll,
                              msh4GhostCells &ghosts)
{
  ghosts.clear();
  if(model->getGhostCells().empty()) return;
  ghosts.resize(model->getNumPartitions() + 1);
  std::vector<GEntity *> entities;
  model->getEntities(entities);
  // the partition entity of each element saved, by tag (its index plus one)
  // and the element itself
  std::vector<int> entityOf(model->getMaxElementNumber() + 1, 0);
  std::vector<MElement *> elementOf(entityOf.size(), nullptr);
  for(std::size_t k = 0; k < entities.size(); k++) {
    GEntity *ge = entities[k];
    const std::vector<int> *p = partitionsOf(ge);
    if(!p || p->empty() || (!saveAll && ge->physicals.empty())) continue;
    for(std::size_t i = 0; i < ge->getNumMeshElements(); i++) {
      MElement *e = ge->getMeshElement(i);
      std::size_t num = e->getNum();
      if(num >= entityOf.size()) {
        entityOf.resize(num + 1, 0);
        elementOf.resize(num + 1, nullptr);
      }
      entityOf[num] = k + 1;
      elementOf[num] = e;
    }
  }
  for(auto &g : model->getGhostCells()) {
    std::size_t num = g.first;
    if(num >= entityOf.size() || !entityOf[num] || g.second < 1 ||
       g.second >= (int)ghosts.size())
      continue;
    GEntity *ge = entities[entityOf[num] - 1];
    ghosts[g.second][std::make_pair(ge->dim(), ge->tag())].push_back(
      elementOf[num]);
  }
}

// The ghost cells of the partitions saved (all if partitionsToSave is empty),
// in blocks of the elements of a partition that are ghosts in another: the
// partition of an element is that of its partition entity, or, for an entity
// of several partitions, the first
static void writeMSH4GhostCells(GModel *const model, FILE *fp,
                                const std::vector<int> &partitionsToSave,
                                bool binary, double version,
                                const msh4GhostCells &ghosts)
{
  std::map<std::pair<int, int>, std::vector<std::size_t>> blocks;
  std::size_t numGhosts = 0;
  for(std::size_t q = 1; q < ghosts.size(); q++) {
    if(!partitionsToSave.empty() &&
       !std::binary_search(partitionsToSave.begin(), partitionsToSave.end(),
                           (int)q))
      continue;
    for(auto &g : ghosts[q]) {
      GEntity *ge = model->getEntityByTag(g.first.first, g.first.second);
      const std::vector<int> *p = ge ? partitionsOf(ge) : nullptr;
      if(!p || p->empty()) continue;
      std::vector<std::size_t> &tags = blocks[std::make_pair(p->front(), q)];
      for(MElement *e : g.second) tags.push_back(e->getNum());
      numGhosts += g.second.size();
    }
  }
  if(blocks.empty()) return;

  fprintf(fp, "$GhostElements\n");
  if(version >= 4.2) {
    std::size_t header[2] = {blocks.size(), numGhosts};
    if(binary)
      fwrite(header, sizeof(std::size_t), 2, fp);
    else
      fprintf(fp, "%zu %zu\n", header[0], header[1]);
    for(auto &b : blocks) {
      std::sort(b.second.begin(), b.second.end());
      std::size_t num = b.second.size();
      if(binary) {
        int part[2] = {b.first.first, b.first.second};
        fwrite(part, sizeof(int), 2, fp);
        fwrite(&num, sizeof(std::size_t), 1, fp);
        fwrite(b.second.data(), sizeof(std::size_t), num, fp);
      }
      else {
        fprintf(fp, "%d %d %zu\n", b.first.first, b.first.second, num);
        for(std::size_t k = 0; k < num; k++)
          fprintf(fp, (k % 10 == 9 || k == num - 1) ? "%zu\n" : "%zu ",
                  b.second[k]);
      }
    }
  }
  else {
    // each element with its partition, and the partitions where it is a ghost
    std::map<std::size_t, std::vector<int>> ghostCells;
    for(auto &b : blocks) {
      for(auto tag : b.second) {
        std::vector<int> &p = ghostCells[tag];
        if(p.empty()) p.push_back(b.first.first);
        p.push_back(b.first.second);
      }
    }
    if(binary) {
      std::size_t ghostCellsSize = ghostCells.size();
      fwrite(&ghostCellsSize, sizeof(std::size_t), 1, fp);
      for(auto it = ghostCells.begin(); it != ghostCells.end(); ++it) {
        std::size_t elmTag = it->first;
        int partNum = it->second[0];
        std::size_t numGhostPartitions = it->second.size() - 1;
        fwrite(&elmTag, sizeof(std::size_t), 1, fp);
        fwrite(&partNum, sizeof(int), 1, fp);
        fwrite(&numGhostPartitions, sizeof(std::size_t), 1, fp);
        fwrite(&it->second[1], sizeof(int), numGhostPartitions, fp);
      }
    }
    else {
      fprintf(fp, "%zu\n", ghostCells.size());
      for(auto it = ghostCells.begin(); it != ghostCells.end(); ++it) {
        fprintf(fp, "%zu %d %zu", it->first, it->second[0],
                it->second.size() - 1);
        for(std::size_t i = 1; i < it->second.size(); i++)
          fprintf(fp, " %d", it->second[i]);
        fprintf(fp, "\n");
      }
    }
  }
  if(binary) fprintf(fp, "\n");
  fprintf(fp, "$EndGhostElements\n");
}

static void writeMSH4Parametrizations(GModel *const model, FILE *fp,
                                      bool binary)
{
  std::size_t nParamE = 0, nParamF = 0;

  for(auto it = model->firstEdge(); it != model->lastEdge(); ++it) {
    discreteEdge *de = dynamic_cast<discreteEdge *>(*it);
    if(de && de->haveParametrization()) { nParamE++; }
  }
  for(auto it = model->firstFace(); it != model->lastFace(); ++it) {
    discreteFace *df = dynamic_cast<discreteFace *>(*it);
    if(df && df->haveParametrization()) { nParamF++; }
  }

  if(!nParamE && !nParamF) return;

  fprintf(fp, "$Parametrizations\n");

  if(binary) {
    fwrite(&nParamE, sizeof(std::size_t), 1, fp);
    fwrite(&nParamF, sizeof(std::size_t), 1, fp);
  }
  else {
    fprintf(fp, "%zu %zu\n", nParamE, nParamF);
  }

  for(auto it = model->firstEdge(); it != model->lastEdge(); ++it) {
    discreteEdge *de = dynamic_cast<discreteEdge *>(*it);
    if(de && de->haveParametrization()) {
      int t = de->tag();
      if(binary)
        fwrite(&t, sizeof(int), 1, fp);
      else
        fprintf(fp, "%d\n", t);
      de->writeParametrization(fp, binary);
    }
  }
  for(auto it = model->firstFace(); it != model->lastFace(); ++it) {
    discreteFace *df = dynamic_cast<discreteFace *>(*it);
    if(df && df->haveParametrization()) {
      int t = df->tag();
      if(binary)
        fwrite(&t, sizeof(int), 1, fp);
      else
        fprintf(fp, "%d\n", t);
      df->writeParametrization(fp, binary);
    }
  }

  if(binary) fprintf(fp, "\n");

  fprintf(fp, "$EndParametrizations\n");
}

// Overlap exports
template <int dim>
static void writeMSH4Overlaps(GModel *const model, FILE *fp,
                              const std::vector<int> &partitionsToSave,
                              bool binary)
{
  fprintf(fp, "$Overlaps%dD\n", dim);
  const auto &managers = model->getOverlapManagers();
  size_t numManagers = managers.size();
  if(binary)
    fwrite(&numManagers, sizeof(std::size_t), 1, fp);
  else
    fprintf(fp, "%zu\n", numManagers);

  for(const auto &mgr : managers) {
    const auto &allOverlaps =
      std::get<std::vector<typename EntityTraits<dim>::OverlapEntity *>>(
        mgr.getAllOverlaps());
    std::vector<typename EntityTraits<dim>::OverlapEntity *> overlapsToSave;
    for(const auto &overlap : allOverlaps) {
      if(partitionsToSave.empty() ||
         std::binary_search(partitionsToSave.begin(), partitionsToSave.end(), overlap->owningPartition())) {
        overlapsToSave.push_back(overlap);
      }
    }

    int mgrTag = mgr.tag();
    int mgrLayers = mgr.layers();
    size_t numOverlaps = overlapsToSave.size();
    if(binary) {
      fwrite(&mgrTag, sizeof(int), 1, fp);
      fwrite(&mgrLayers, sizeof(int), 1, fp);
      fwrite(&numOverlaps, sizeof(std::size_t), 1, fp);
    }
    else {
      fprintf(fp, "%d %d %zu\n", mgrTag, mgrLayers, numOverlaps);
    }

    for(const auto &overlap : overlapsToSave) {
      int tag = overlap->tag();
      int coveredTag = overlap->getCovered()->tag();
      int partition = overlap->owningPartition();
      std::size_t numElements = overlap->getNumMeshElements();
      std::vector<size_t> tags;
      tags.reserve(numElements);
      for(size_t k = 0; k < numElements; k++) {
        tags.push_back(overlap->getMeshElement(k)->getNum());
      }
      if(binary) {
        fwrite(&tag, sizeof(int), 1, fp);
        fwrite(&coveredTag, sizeof(int), 1, fp);
        fwrite(&partition, sizeof(int), 1, fp);
        fwrite(&numElements, sizeof(std::size_t), 1, fp);
        fwrite(tags.data(), sizeof(std::size_t), numElements, fp);
      }
      else {
        fprintf(fp, "%d %d %d %zu\n", tag, coveredTag, partition, numElements);
        for(size_t tag : tags) fprintf(fp, "%zu ", tag);
        fprintf(fp, "\n");
      }
    }
  }

  if(binary) fprintf(fp, "\n");
  fprintf(fp, "$EndOverlaps%dD\n", dim);
}

template <int dim>
static const auto &getInnerOverlapFromMgr(const OverlapManager &mgr)
{
  if constexpr(dim == 2) { return mgr.getOverlapInnerBoundaries2D(); }
  else if constexpr(dim == 3) {
    return mgr.getOverlapInnerBoundaries3D();
  }
  else {
    static_assert(dim == 2 || dim == 3, "Unsupported dimension for overlap");
  }
}

template <int dim>
static const auto &getOuterOverlapFromMgr(const OverlapManager &mgr)
{
  if constexpr(dim == 2) { return mgr.getOverlapOfBoundaries2D(); }
  else if constexpr(dim == 3) {
    return mgr.getOverlapOfBoundaries3D();
  }
  else {
    static_assert(dim == 2 || dim == 3, "Unsupported dimension for overlap");
  }
}

template <int dim>
static const auto &getInterfaceOverlapFromMgr(const OverlapManager &mgr)
{
  if constexpr(dim == 2) { return mgr.getInnerBoundariesOnInterface2D(); }
  else if constexpr(dim == 3) {
    return mgr.getInnerBoundariesOnInterface3D();
  }
  else {
    static_assert(dim == 2 || dim == 3, "Unsupported dimension for overlap");
  }
}

// Write one "entity -> overlap boundaries" map: per entity a header
// (dim, tag, numBoundaries) followed by (boundaryTag, creatorTag) pairs.
// The creator is only recorded for dim-1 entities (boundaries grouped by an
// existing dim-1 entity); for dim-D parents (plain inner boundaries) the
// creator field is written as 0 and ignored on read.
template <int dim, class Map>
static void writeMSH4EntityOverlapPairs(FILE *fp, bool binary,
                                        const OverlapManager &mgr,
                                        const std::vector<int> &partitionsToSave,
                                        const Map &set)
{
  // Use deterministic ordering
  std::vector<typename Map::key_type> keys;
  keys.reserve(set.size());
  for(const auto &entry : set) keys.push_back(entry.first);
  std::sort(keys.begin(), keys.end(), [](const auto &a, const auto &b) {
    return a->dim() != b->dim() ? a->dim() < b->dim() : a->tag() < b->tag();
  });

  for(const auto &entity : keys) {
    const auto &boundaries = set.at(entity);
    std::vector<typename EntityTraits<dim>::BoundaryEntity *> boundariesToSave;
    for(const auto &boundary : boundaries) {
      auto partitions = boundary->getPartitions();
      if(partitionsToSave.empty() ||
         std::any_of(partitions.begin(), partitions.end(), [&](int p) {
           return std::binary_search(partitionsToSave.begin(),
                                     partitionsToSave.end(), p);
         })) {
        boundariesToSave.push_back(boundary);
      }
    }
    std::size_t numBoundaries = boundariesToSave.size();
    int thisDim = entity->dim();
    int tag = entity->tag();
    if(binary) {
      fwrite(&thisDim, sizeof(int), 1, fp);
      fwrite(&tag, sizeof(int), 1, fp);
      fwrite(&numBoundaries, sizeof(std::size_t), 1, fp);
    }
    else {
      fprintf(fp, "%d %d %zu\n", entity->dim(), entity->tag(),
              boundariesToSave.size());
    }
    for(const auto &boundary : boundariesToSave) {
      int boundaryTag = boundary->tag();
      int creatorTag = 0;
      if(thisDim == dim - 1) {
        try {
          auto creator =
            std::get<dim - 2>(mgr.getBoundaryOfOverlapCreators()).at(boundary);
          creatorTag = creator->tag();
        } catch(const std::out_of_range &) {
          Msg::Error("No creator found for boundary %d of entity %d",
                     boundaryTag, tag);
        }
      }
      if(binary) {
        fwrite(&boundaryTag, sizeof(int), 1, fp);
        fwrite(&creatorTag, sizeof(int), 1, fp);
      }
      else {
        fprintf(fp, "%d %d\n", boundaryTag, creatorTag);
      }
    }
  }
}

template <int dim>
static void writeMSH4OverlapBoundaries(GModel *const model, FILE *fp,
                                       const std::vector<int> &partitionsToSave,
                                       bool binary)
{
  fprintf(fp, "$OverlapBoundaries%dD\n", dim);
  const auto &managers = model->getOverlapManagers();
  size_t numManagers = managers.size();
  if(binary)
    fwrite(&numManagers, sizeof(std::size_t), 1, fp);
  else
    fprintf(fp, "%zu\n", numManagers);

  for(const auto &mgr : managers) {
    const auto &overlapBoundaries = getInnerOverlapFromMgr<dim>(mgr);
    const auto &outerOverlapBoundaries = getOuterOverlapFromMgr<dim>(mgr);

    int mgrTag = mgr.tag();
    size_t numEntities =
      overlapBoundaries.size() + outerOverlapBoundaries.size();
    if(binary) {
      fwrite(&mgrTag, sizeof(int), 1, fp);
      fwrite(&numEntities, sizeof(std::size_t), 1, fp);
    }
    else {
      fprintf(fp, "%d %zu\n", mgrTag, numEntities);
    }

    writeMSH4EntityOverlapPairs<dim>(fp, binary, mgr, partitionsToSave,
                                     overlapBoundaries);
    writeMSH4EntityOverlapPairs<dim>(fp, binary, mgr, partitionsToSave,
                                     outerOverlapBoundaries);
  }

  if(binary) fprintf(fp, "\n");
  fprintf(fp, "$EndOverlapBoundaries%dD\n", dim);
}

template <int dim>
static void
writeMSH4OverlapInterfaceBoundaries(GModel *const model, FILE *fp,
                                    const std::vector<int> &partitionsToSave,
                                    bool binary)
{
  const auto &managers = model->getOverlapManagers();
  // Skip the section entirely when no manager has interface boundaries, so
  // files without internal interfaces are unchanged
  if(std::all_of(managers.begin(), managers.end(), [](const auto &mgr) {
       return getInterfaceOverlapFromMgr<dim>(mgr).empty();
     }))
    return;

  fprintf(fp, "$OverlapInterfaceBoundaries%dD\n", dim);
  size_t numManagers = managers.size();
  if(binary)
    fwrite(&numManagers, sizeof(std::size_t), 1, fp);
  else
    fprintf(fp, "%zu\n", numManagers);

  for(const auto &mgr : managers) {
    const auto &interfaceBoundaries = getInterfaceOverlapFromMgr<dim>(mgr);

    int mgrTag = mgr.tag();
    size_t numEntities = interfaceBoundaries.size();
    if(binary) {
      fwrite(&mgrTag, sizeof(int), 1, fp);
      fwrite(&numEntities, sizeof(std::size_t), 1, fp);
    }
    else {
      fprintf(fp, "%d %zu\n", mgrTag, numEntities);
    }

    writeMSH4EntityOverlapPairs<dim>(fp, binary, mgr, partitionsToSave,
                                     interfaceBoundaries);
  }

  if(binary) fprintf(fp, "\n");
  fprintf(fp, "$EndOverlapInterfaceBoundaries%dD\n", dim);
}

// In the file of some partitions, their ghost cells (elements of the others,
// saved in their partition entities, by dimension and tag) and the nodes to
// save on the entities that are not saved: those of the elements of the
// partitions and of their ghost cells (the entities of the ghost cells are
// declared even if no nodes of theirs are saved)
static void getMSH4GhostCellsToSave(
  GModel *const model, const std::vector<int> &partitionsToSave, bool saveAll,
  const msh4GhostCells &ghosts,
  std::map<std::pair<int, int>, std::vector<MElement *>> &ghostElements,
  EntityToVerticesMap &nodes)
{
  if(ghosts.empty()) return;
  std::set<GRegion *, GEntityPtrLessThan> regions;
  std::set<GFace *, GEntityPtrLessThan> faces;
  std::set<GEdge *, GEntityPtrLessThan> edges;
  std::set<GVertex *, GEntityPtrLessThan> vertices;
  getEntitiesToSave(model, true, partitionsToSave, saveAll, regions, faces,
                    edges, vertices);
  std::unordered_set<GEntity *> saved;
  saved.insert(regions.begin(), regions.end());
  saved.insert(faces.begin(), faces.end());
  saved.insert(edges.begin(), edges.end());
  saved.insert(vertices.begin(), vertices.end());
  for(int q : partitionsToSave) {
    if(q < 1 || q >= (int)ghosts.size()) continue;
    for(auto &g : ghosts[q]) {
      GEntity *ge = model->getEntityByTag(g.first.first, g.first.second);
      if(!ge || saved.count(ge)) continue;
      std::vector<MElement *> &v = ghostElements[g.first];
      v.insert(v.end(), g.second.begin(), g.second.end());
    }
  }
  if(ghostElements.empty()) return;
  auto add = [&](MElement *e) {
    for(std::size_t j = 0; j < e->getNumVertices(); j++) {
      MVertex *v = e->getVertex(j);
      if(v->onWhat() && !saved.count(v->onWhat())) nodes[v->onWhat()].insert(v);
    }
  };
  for(GEntity *ge : saved)
    if(saveAll || ge->physicals.size())
      for(std::size_t i = 0; i < ge->getNumMeshElements(); i++)
        add(ge->getMeshElement(i));
  for(auto &g : ghostElements) {
    // (a ghost cell of several of the partitions once)
    std::sort(g.second.begin(), g.second.end(), MElementPtrLessThan());
    g.second.erase(std::unique(g.second.begin(), g.second.end()),
                   g.second.end());
    nodes[model->getEntityByTag(g.first.first, g.first.second)];
    for(MElement *e : g.second) add(e);
  }
}

int GModel::_writeMSH4(
  const std::string &name, double version, bool binary, bool saveAll,
  bool saveParametric, double scalingFactor, bool append,
  const std::vector<int> &partitionsToSaveIn,
  std::map<GEntity *, SBoundingBox3d> *entityBounds,
  const std::vector<std::map<std::pair<int, int>, std::vector<MElement *>>>
    *ghostCells)
{
  FILE *fp = nullptr;
  if(append)
    fp = Fopen(name.c_str(), binary ? "ab" : "a");
  else
    fp = Fopen(name.c_str(), binary ? "wb" : "w");

  if(!fp) {
    Msg::Error("Unable to open file '%s'", name.c_str());
    return 0;
  }

  if(version < 4.1 && binary) {
    Msg::Error("Can only write MSH 4.0 format in ASCII mode");
    return 0;
  }

  // if there are no physicals we save all the elements
  if(noPhysicalGroups()) saveAll = true;

  // header
  fprintf(fp, "$MeshFormat\n");
  fprintf(fp, "%g %d %zu\n", version, (binary ? 1 : 0), sizeof(std::size_t));
  if(binary) {
    int one = 1;
    fwrite(&one, sizeof(int), 1, fp); // swapping byte
    fprintf(fp, "\n");
  }
  fprintf(fp, "$EndMeshFormat\n");

  // physicals
  if(numPhysicalNames() > 0) {
    fprintf(fp, "$PhysicalNames\n");
    fprintf(fp, "%d\n", numPhysicalNames());
    for(auto it = firstPhysicalName(); it != lastPhysicalName(); ++it) {
      std::string name = it->second;
      if(name.size() > 128) name.resize(128);
      fprintf(fp, "%d %d \"%s\"\n", it->first.first, it->first.second,
              name.c_str());
    }
    fprintf(fp, "$EndPhysicalNames\n");
  }

  // check if the mesh is partitioned... and if we actually have elements in the
  // partitioned entities
  bool partitioned = getNumPartitions() > 0;
  // Sort to enable binary search instead of std::find (faster for large lists)
  std::vector<int> partitionsToSave(partitionsToSaveIn);
  if(partitioned) {
    std::sort(partitionsToSave.begin(), partitionsToSave.end());
    std::vector<GEntity *> entities;
    getEntities(entities);
    std::size_t partEnt = 0;
    for(auto &ge : entities) {
      if(ge->geomType() == GEntity::PartitionPoint ||
         ge->geomType() == GEntity::PartitionCurve ||
         ge->geomType() == GEntity::PartitionSurface ||
         ge->geomType() == GEntity::PartitionVolume)
        partEnt++;
    }
    if(!partEnt) {
      // this can happen when e.g. loading an old MSH2 files with partition tags
      // stored in elements
      Msg::Warning("No partition entities found, saving mesh as unpartitioned");
      partitioned = false;
    }
  }

  // Optimized export in the partitioned case:
  // partitionsToSave empty -> full export
  // partitionsToSave non-empty, no overlap -> only export what is owned by the
  // partitions; non-empty, with overlap -> export what is owned + what is needed
  std::variant<std::monostate, CoveredElementsMap<2>, CoveredElementsMap<3>>
    nonOwnedEntitiesToSave;
  int overlapDim = this->overlapDim(); // 0, 2 or 3
  // Find entities of other partitions that are needed in the overlap case.
  if(!partitionsToSave.empty()) {
    if(overlapDim == 2)
      nonOwnedEntitiesToSave =
        findCoveredEntitiesAndElementsToSave<2>(this, partitionsToSave);
    else if(overlapDim == 3)
      nonOwnedEntitiesToSave =
        findCoveredEntitiesAndElementsToSave<3>(this, partitionsToSave);
  }

  // On those entities, find nodes and entities that must be saved partially.
  // Note that some owned entities will end up there.
  EntityToVerticesMap entitiesWithSubsetToExport;
  if(!partitionsToSave.empty() && overlapDim > 0) {
    if(overlapDim == 2)
      entitiesWithSubsetToExport = findNonOwnedVerticesToSave<2>(
        this, partitionsToSave, std::get<1>(nonOwnedEntitiesToSave));
    else if(overlapDim == 3)
      entitiesWithSubsetToExport = findNonOwnedVerticesToSave<3>(
        this, partitionsToSave, std::get<2>(nonOwnedEntitiesToSave));
  }

  // The ghost cells; and, in the file of some partitions only, theirs:
  // elements of the other partitions, saved in their partition entities with
  // the nodes that they need (as are the nodes of the elements of the
  // partitions on the entities of the others)
  msh4GhostCells foundGhostCells;
  if(partitioned && !ghostCells) {
    getMSH4GhostCells(this, saveAll, foundGhostCells);
    ghostCells = &foundGhostCells;
  }
  std::map<std::pair<int, int>, std::vector<MElement *>> ghostElements;
  if(partitioned && !partitionsToSave.empty())
    getMSH4GhostCellsToSave(this, partitionsToSave, saveAll, *ghostCells,
                            ghostElements, entitiesWithSubsetToExport);

  // the entities, and the partition entities (use entitiesWithSubsetToExport
  // to limit nodes); in the file of some partitions with
  // Mesh.PartitionSplitLocalBrep, only the parents of their partition entities
  const bool localBrep = partitioned && !partitionsToSave.empty() &&
                         CTX::instance()->mesh.partitionSplitLocalBrep;
  msh4EntitySets entitySets, partitionSets;
  if(partitioned)
    getMSH4EntitiesToWrite(this, true, partitionsToSave,
                           entitiesWithSubsetToExport, partitionSets);
  getMSH4EntitiesToWrite(this, false, {}, {}, entitySets,
                         localBrep ? &partitionSets : nullptr);
  writeMSH4Entities(this, fp, false, binary, scalingFactor, version,
                    entityBounds, entitySets);
  if(partitioned)
    writeMSH4Entities(this, fp, true, binary, scalingFactor, version,
                      entityBounds, partitionSets);

  // nodes
  writeMSH4Nodes(this, fp, partitioned, partitionsToSave, binary,
                 saveParametric ? 1 : 0, scalingFactor, saveAll, version,
                 entitiesWithSubsetToExport);

  // elements
  writeMSH4Elements(this, fp, partitioned, partitionsToSave, binary, saveAll,
                    version, nonOwnedEntitiesToSave, ghostElements);

  // edges
  writeMSH4Edges(this, fp, binary, partitioned, partitionsToSave);

  // faces
  writeMSH4Faces(this, fp, binary, partitioned, partitionsToSave, version);

  // periodic
  writeMSH4PeriodicNodes(this, fp, binary, version,
                         localBrep ? &entitySets : nullptr,
                         localBrep ? &partitionSets : nullptr);

  // ghostCells
  if(partitioned)
    writeMSH4GhostCells(this, fp, partitionsToSave, binary, version,
                        *ghostCells);

  // overlaps
  if(partitioned && overlapDim > 0) {
    if(overlapDim == 2) {
      writeMSH4Overlaps<2>(this, fp, partitionsToSave, binary);
      writeMSH4OverlapBoundaries<2>(this, fp, partitionsToSave, binary);
      writeMSH4OverlapInterfaceBoundaries<2>(this, fp, partitionsToSave,
                                             binary);
    }
    else if(overlapDim == 3) {
      writeMSH4Overlaps<3>(this, fp, partitionsToSave, binary);
      writeMSH4OverlapBoundaries<3>(this, fp, partitionsToSave, binary);
      writeMSH4OverlapInterfaceBoundaries<3>(this, fp, partitionsToSave,
                                             binary);
    }
  }

  // parametrizations
  writeMSH4Parametrizations(this, fp, binary);

  // attributes
  for(auto &a : _attributes) {
    fprintf(fp, "$%s\n", a.first.c_str());
    for(auto &s : a.second) fprintf(fp, "%s\n", s.c_str());
    fprintf(fp, "$End%s\n", a.first.c_str());
  }

  fclose(fp);

  return 1;
}

int GModel::_writePartitionedMSH4(const std::string &baseName, double version,
                                  bool binary, bool saveAll,
                                  bool saveParametric, double scalingFactor)
{
  int nthreads = CTX::instance()->numThreads;
  if(!nthreads) nthreads = Msg::GetMaxThreads();

  // precompute entity bounding boxes (we write the full brep in each file, so
  // otherwise we would compute the bounding boxes as many times as we have
  // partitions)
  std::vector<GEntity *> entities;
  getEntities(entities);
  std::vector<SBoundingBox3d> bounds(entities.size());
#pragma omp parallel for num_threads(nthreads)
  for(std::size_t i = 0; i < entities.size(); i++) {
    bounds[i] = entities[i]->bounds();
  }
  std::map<GEntity *, SBoundingBox3d> entityBounds;
  for(std::size_t i = 0; i < entities.size(); i++) {
    entityBounds[entities[i]] = bounds[i];
  }

  // the ghost cells of all the partitions, found once
  msh4GhostCells ghostCells;
  getMSH4GhostCells(this, saveAll || noPhysicalGroups(), ghostCells);

  // the threads only read the mesh edges and faces, once indexed
  if(!_meshEdges.empty()) _meshEdges.index();
  if(!_meshFaces.empty()) _meshFaces.index();

  bool exceptions = false;
#pragma omp parallel for num_threads(nthreads)
  for(std::size_t part = 1; part <= getNumPartitions(); part++) {
    if(exceptions) continue;
    std::ostringstream sstream;
    sstream << baseName << "_" << part << ".msh";
    if(getNumPartitions() > 100) {
      if(part % 100 == 1) {
        Msg::Info("Writing partition %d/%d in file '%s'", part,
                  getNumPartitions(), sstream.str().c_str());
      }
    }
    else {
      Msg::Info("Writing partition %d in file '%s'", part,
                sstream.str().c_str());
    }
    try { // OpenMP forbids leaving block via exception
      _writeMSH4(sstream.str(), version, binary, saveAll, saveParametric,
                 scalingFactor, false, {(int)part}, &entityBounds, &ghostCells);
    } catch(...) {
      exceptions = true;
    }
  }

  if(exceptions) throw std::runtime_error(Msg::GetLastError());

  return 1;
}

static bool getPhyscialNameInfo(const std::string &name, int &parentPhysicalTag,
                                std::vector<int> &partitions)
{
  if(name[0] != '_') return false;

  const std::string part = "_part{";
  const std::string physical = "_physical{";

  size_t firstPart = name.find(part) + part.size();
  size_t lastPart = name.find_first_of('}', firstPart);
  const std::string partString = name.substr(firstPart, lastPart - firstPart);

  size_t firstPhysical = name.find(physical) + physical.size();
  size_t lastPhysical = name.find_first_of('}', firstPhysical);
  const std::string physicalString =
    name.substr(firstPhysical, lastPhysical - firstPhysical);

  std::string number;
  for(std::size_t i = 0; i < partString.size(); ++i) {
    if(partString[i] == ',') {
      partitions.push_back(atoi(number.c_str()));
      number.clear();
    }
    else {
      number += partString[i];
    }
  }
  partitions.push_back(atoi(number.c_str()));

  parentPhysicalTag = atoi(physicalString.c_str());

  return true;
}

int GModel::writePartitionedTopology(std::string &name)
{
  Msg::Info("Writing '%s'", name.c_str());

  std::vector<std::map<int, std::pair<int, std::vector<int>>>> allParts(4);
  std::vector<GEntity *> entities;
  getEntities(entities);
  for(std::size_t i = 0; i < entities.size(); i++) {
    std::vector<int> physicals = entities[i]->getPhysicalEntities();
    for(std::size_t j = 0; j < physicals.size(); ++j) {
      const std::string phyName =
        this->getPhysicalName(entities[i]->dim(), physicals[j]);
      int parentPhysicalTag;
      std::vector<int> partitions;
      if(getPhyscialNameInfo(phyName, parentPhysicalTag, partitions)) {
        allParts[entities[i]->dim()].insert(std::make_pair(
          physicals[j], std::make_pair(parentPhysicalTag, partitions)));
      }
    }
  }

  FILE *fp = Fopen(name.c_str(), "w");
  if(!fp) {
    Msg::Error("Could not open file '%s'", name.c_str());
    return 0;
  }

  fprintf(fp, "Group{\n");
  fprintf(fp, "  // Part~{dim}~{parentPhysicalTag}~{part1}~{part2}~...\n\n");
  std::vector<std::map<int, std::string>> tagToString(4);
  for(std::size_t i = 4; i > 0; --i) {
    fprintf(fp, "  // Dim %zu\n", i - 1);
    for(auto it = allParts[i - 1].begin(); it != allParts[i - 1].end(); ++it) {
      std::string partName = "Part~{" + std::to_string(i - 1) + "}~{" +
                             std::to_string(it->second.first) + "}";
      fprintf(fp, "  Part~{%zu}~{%d}", i - 1, it->second.first);
      for(std::size_t j = 0; j < it->second.second.size(); ++j) {
        partName += "~{" + std::to_string(it->second.second[j]) + "}";
        fprintf(fp, "~{%d}", it->second.second[j]);
      }
      tagToString[i - 1].insert(std::make_pair(it->first, partName));
      fprintf(fp, " = Region[{%d}];\n", it->first);
    }
    fprintf(fp, "\n");
  }

  fprintf(fp, "  // Global names\n\n");
  std::map<int, std::vector<int>> omegas;
  std::map<std::pair<int, int>, std::vector<int>> sigmasij;
  std::map<int, std::vector<int>> sigmas;
  std::map<int, std::set<int>> neighbors;
  std::size_t omegaDim = 0;
  for(std::size_t i = 4; i > 0; --i) {
    if(allParts[i - 1].size() != 0) {
      omegaDim = i - 1;
      break;
    }
  }

  // omega
  for(auto it = allParts[omegaDim].begin(); it != allParts[omegaDim].end();
      ++it) {
    if(it->second.second.size() == 1) {
      omegas[it->second.second[0]].push_back(it->first);
    }
  }
  fprintf(fp, "  // Omega\n");
  for(auto it = omegas.begin(); it != omegas.end(); ++it) {
    fprintf(fp, "  Omega~{%d} = Region[{", it->first);
    for(std::size_t j = 0; j < it->second.size(); ++j) {
      if(j == 0)
        fprintf(fp, "%s", tagToString[omegaDim][it->second[j]].c_str());
      else
        fprintf(fp, ", %s", tagToString[omegaDim][it->second[j]].c_str());
    }
    fprintf(fp, "}];\n");
  }
  fprintf(fp, "\n");

  if(omegaDim > 0) {
    // sigma
    for(auto it = allParts[omegaDim - 1].begin();
        it != allParts[omegaDim - 1].end(); ++it) {
      if(it->second.second.size() == 2) {
        sigmasij[std::make_pair(it->second.second[0], it->second.second[1])]
          .push_back(it->first);
        sigmasij[std::make_pair(it->second.second[1], it->second.second[0])]
          .push_back(it->first);
        sigmas[it->second.second[0]].push_back(it->first);
        sigmas[it->second.second[1]].push_back(it->first);
      }
    }
    fprintf(fp, "  // Sigma\n");
    for(auto it = sigmasij.begin(); it != sigmasij.end(); ++it) {
      fprintf(fp, "  Sigma~{%d}~{%d} = Region[{", it->first.first,
              it->first.second);
      for(std::size_t j = 0; j < it->second.size(); ++j) {
        if(j == 0)
          fprintf(fp, "%s", tagToString[omegaDim - 1][it->second[j]].c_str());
        else
          fprintf(fp, ", %s", tagToString[omegaDim - 1][it->second[j]].c_str());
      }
      fprintf(fp, "}];\n");
    }
    fprintf(fp, "\n");

    for(auto it = sigmas.begin(); it != sigmas.end(); ++it) {
      fprintf(fp, "  Sigma~{%d} = Region[{", it->first);
      for(std::size_t j = 0; j < it->second.size(); ++j) {
        if(j == 0)
          fprintf(fp, "%s", tagToString[omegaDim - 1][it->second[j]].c_str());
        else
          fprintf(fp, ", %s", tagToString[omegaDim - 1][it->second[j]].c_str());
      }
      fprintf(fp, "}];\n");
    }
    fprintf(fp, "\n");
  }

  // D
  fprintf(fp, "  D() = {");
  for(std::size_t i = 1; i <= getNumPartitions(); ++i) {
    if(i != 1) fprintf(fp, ", ");
    fprintf(fp, "%zu", i);
  }
  fprintf(fp, "};\n");

  if(omegaDim > 0) {
    // D~{i}
    for(auto it = allParts[omegaDim - 1].begin();
        it != allParts[omegaDim - 1].end(); ++it) {
      if(it->second.second.size() == 2) {
        neighbors[it->second.second[0]].insert(it->second.second[1]);
        neighbors[it->second.second[1]].insert(it->second.second[0]);
      }
    }
    for(std::size_t i = 1; i <= getNumPartitions(); ++i) {
      fprintf(fp, "  D~{%zu}() = {", i);
      for(auto it = neighbors[i].begin(); it != neighbors[i].end(); ++it) {
        if(it != neighbors[i].begin()) fprintf(fp, ", ");
        fprintf(fp, "%d", *it);
      }
      fprintf(fp, "};\n");
    }
  }

  fprintf(fp, "}\n\n");

  fclose(fp);

  Msg::Info("Done writing '%s'", name.c_str());

  return 1;
}
