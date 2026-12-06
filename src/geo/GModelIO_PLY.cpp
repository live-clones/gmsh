// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <stdlib.h>
#include <string.h>
#include "GmshConfig.h"
#include "GModel.h"
#include <cstdint>
#include <sstream>
#include "MTriangle.h"
#include "MQuadrangle.h"
#include "MPolygon.h"
#include "OS.h"
#include "StringUtils.h"

#if defined(HAVE_POST)
#include "PView.h"
#endif

static bool getMeshVertices(int num, int *indices, std::vector<MVertex *> &vec,
                            std::vector<MVertex *> &vertices)
{
  for(int i = 0; i < num; i++) {
    if(indices[i] < 0 || indices[i] > (int)(vec.size() - 1)) {
      Msg::Error("Wrong node index %d", indices[i]);
      return false;
    }
    else
      vertices.push_back(vec[indices[i]]);
  }
  return true;
}

namespace {
  // the scalar types of the PLY format
  enum PlyType { PLY_NONE, PLY_I8, PLY_U8, PLY_I16, PLY_U16, PLY_I32,
                 PLY_U32, PLY_F32, PLY_F64 };

  PlyType plyType(const std::string &s)
  {
    if(s == "char" || s == "int8") return PLY_I8;
    if(s == "uchar" || s == "uint8") return PLY_U8;
    if(s == "short" || s == "int16") return PLY_I16;
    if(s == "ushort" || s == "uint16") return PLY_U16;
    if(s == "int" || s == "int32") return PLY_I32;
    if(s == "uint" || s == "uint32") return PLY_U32;
    if(s == "float" || s == "float32") return PLY_F32;
    if(s == "double" || s == "float64") return PLY_F64;
    return PLY_NONE;
  }

  struct PlyProperty {
    std::string name;
    PlyType type = PLY_NONE, countType = PLY_NONE; // countType: lists only
  };

  struct PlyElement {
    std::string name;
    std::size_t count = 0;
    std::vector<PlyProperty> properties;
  };

  // read one value of the given type, in ASCII or binary
  bool plyRead(FILE *fp, PlyType type, bool binary, bool swap, double &v)
  {
    if(!binary) return fscanf(fp, "%lf", &v) == 1;
    static const std::size_t sizes[] = {0, 1, 1, 2, 2, 4, 4, 4, 8};
    const std::size_t size = sizes[type];
    unsigned char b[8];
    if(!size || fread(b, size, 1, fp) != 1) return false;
    if(swap) SwapBytes((char *)b, size, 1);
    switch(type) {
    case PLY_I8: { int8_t x; memcpy(&x, b, 1); v = x; } break;
    case PLY_U8: { uint8_t x; memcpy(&x, b, 1); v = x; } break;
    case PLY_I16: { int16_t x; memcpy(&x, b, 2); v = x; } break;
    case PLY_U16: { uint16_t x; memcpy(&x, b, 2); v = x; } break;
    case PLY_I32: { int32_t x; memcpy(&x, b, 4); v = x; } break;
    case PLY_U32: { uint32_t x; memcpy(&x, b, 4); v = x; } break;
    case PLY_F32: { float x; memcpy(&x, b, 4); v = x; } break;
    case PLY_F64: { double x; memcpy(&x, b, 8); v = x; } break;
    default: return false;
    }
    return true;
  }

  // read one property (a scalar, or a list) of an element
  bool plyRead(FILE *fp, const PlyProperty &p, bool binary, bool swap,
               std::vector<double> &values)
  {
    values.clear();
    double v;
    if(p.countType == PLY_NONE) {
      if(!plyRead(fp, p.type, binary, swap, v)) return false;
      values.push_back(v);
      return true;
    }
    double n;
    if(!plyRead(fp, p.countType, binary, swap, n) || n < 0) return false;
    for(int i = 0; i < (int)n; i++) {
      if(!plyRead(fp, p.type, binary, swap, v)) return false;
      values.push_back(v);
    }
    return true;
  }
} // namespace

int GModel::readPLY(const std::string &name)
{
  FILE *fp = Fopen(name.c_str(), "rb");
  if(!fp) {
    Msg::Error("Unable to open file '%s'", name.c_str());
    return 0;
  }

  // header
  std::vector<PlyElement> header;
  bool binary = false, swap = false, ply = false;
  char buffer[1024];
  while(fgets(buffer, sizeof(buffer), fp)) {
    std::istringstream line(buffer);
    std::string word;
    if(!(line >> word)) continue;
    if(word == "ply")
      ply = true;
    else if(word == "format") {
      std::string format;
      line >> format;
      binary = (format != "ascii");
      bool bigEndian = (format == "binary_big_endian");
      const uint16_t one = 1;
      bool littleEndianMachine = (*(const char *)&one == 1);
      swap = binary && (bigEndian == littleEndianMachine);
    }
    else if(word == "element") {
      PlyElement e;
      line >> e.name >> e.count;
      header.push_back(e);
    }
    else if(word == "property" && header.size()) {
      PlyProperty p;
      std::string type;
      line >> type;
      if(type == "list") {
        std::string countType, itemType;
        line >> countType >> itemType;
        p.countType = plyType(countType);
        p.type = plyType(itemType);
      }
      else
        p.type = plyType(type);
      line >> p.name;
      if(p.type == PLY_NONE ||
         (type == "list" && p.countType == PLY_NONE)) {
        Msg::Error("Unknown type of PLY property '%s'", p.name.c_str());
        fclose(fp);
        return 0;
      }
      header.back().properties.push_back(p);
    }
    else if(word == "end_header")
      break;
  }
  if(!ply) {
    Msg::Error("'%s' is not a PLY file", name.c_str());
    fclose(fp);
    return 0;
  }

  std::vector<MVertex *> vertexVector;
  std::map<int, std::vector<MElement *> > elements[5];
  // the scalar properties of the nodes other than their coordinates
  std::vector<std::string> propName;
  std::vector<std::vector<double> > properties;
  int elementary = getMaxElementaryNumber(-1) + 1;
  std::vector<double> values;
  bool ok = true;
  for(auto &e : header) {
    if(e.name == "vertex") {
      int xyz[3] = {-1, -1, -1};
      std::vector<int> other;
      for(std::size_t i = 0; i < e.properties.size(); i++) {
        const PlyProperty &p = e.properties[i];
        if(p.name == "x") xyz[0] = i;
        else if(p.name == "y") xyz[1] = i;
        else if(p.name == "z") xyz[2] = i;
        else if(p.countType == PLY_NONE) {
          other.push_back(i);
          propName.push_back(p.name);
        }
      }
      properties.resize(other.size());
      for(std::size_t j = 0; j < e.count && ok; j++) {
        double x[3] = {0., 0., 0.};
        std::size_t k = 0;
        for(std::size_t i = 0; i < e.properties.size() && ok; i++) {
          ok = plyRead(fp, e.properties[i], binary, swap, values);
          if(!ok) break;
          for(int c = 0; c < 3; c++)
            if(xyz[c] == (int)i) x[c] = values[0];
          if(k < other.size() && other[k] == (int)i)
            properties[k++].push_back(values[0]);
        }
        vertexVector.push_back(new MVertex(x[0], x[1], x[2]));
      }
    }
    else if(e.name == "face") {
      int indices = -1;
      for(std::size_t i = 0; i < e.properties.size(); i++) {
        const std::string &n = e.properties[i].name;
        if(e.properties[i].countType != PLY_NONE &&
           (n == "vertex_indices" || n == "vertex_index"))
          indices = i;
      }
      for(std::size_t j = 0; j < e.count && ok; j++) {
        for(std::size_t i = 0; i < e.properties.size() && ok; i++) {
          ok = plyRead(fp, e.properties[i], binary, swap, values);
          if(!ok || (int)i != indices) continue;
          std::vector<MVertex *> v;
          for(double n : values) {
            if(n < 0 || n >= vertexVector.size()) {
              Msg::Error("Wrong node index %g in PLY face", n);
              ok = false;
              break;
            }
            v.push_back(vertexVector[(std::size_t)n]);
          }
          if(!ok || v.size() < 3) continue;
          if(v.size() == 3)
            elements[0][elementary].push_back(new MTriangle(v));
          else if(v.size() == 4)
            elements[1][elementary].push_back(new MQuadrangle(v));
          else
            elements[2][elementary].push_back(new MPolygon(v));
        }
      }
    }
    else { // skip any other element
      for(std::size_t j = 0; j < e.count && ok; j++)
        for(std::size_t i = 0; i < e.properties.size() && ok; i++)
          ok = plyRead(fp, e.properties[i], binary, swap, values);
    }
  }
  fclose(fp);
  if(!ok) {
    Msg::Error("Could not read PLY file '%s'", name.c_str());
    for(auto v : vertexVector) delete v;
    for(int i = 0; i < 5; i++)
      for(auto &it : elements[i])
        for(auto el : it.second) delete el;
    return 0;
  }

  for(int i = 0; i < (int)(sizeof(elements) / sizeof(elements[0])); i++)
    _storeElementsInEntities(elements[i]);
  _associateEntityWithMeshVertices();
  _storeVerticesInEntities(vertexVector);

#if defined(HAVE_POST)
  // one view per property of the nodes
  for(std::size_t k = 0; k < properties.size(); k++) {
    std::map<int, std::vector<double> > data;
    for(std::size_t i = 0; i < vertexVector.size(); i++)
      data[vertexVector[i]->getNum()].push_back(properties[k][i]);
    new PView(propName[k], "NodeData", this, data);
  }
#endif

  return 1;
}

int GModel::readPLY2(const std::string &name)
{
  FILE *fp = Fopen(name.c_str(), "r");
  if(!fp) {
    Msg::Error("Unable to open file '%s'", name.c_str());
    return 0;
  }

  std::vector<MVertex *> vertexVector;
  std::map<int, std::vector<MElement *> > elements[5];

  char buffer[256];
  int elementary = getMaxElementaryNumber(-1) + 1;
  int nbv, nbf;
  while(!feof(fp)) {
    if(!fgets(buffer, sizeof(buffer), fp)) break;
    if(buffer[0] != '#') { // skip comments
      sscanf(buffer, "%d", &nbv);
      if(!fgets(buffer, sizeof(buffer), fp)) break;
      sscanf(buffer, "%d", &nbf);
      Msg::Info("%d nodes", nbv);
      Msg::Info("%d triangles", nbf);
      vertexVector.resize(nbv);
      for(int i = 0; i < nbv; i++) {
        if(!fgets(buffer, sizeof(buffer), fp)) break;
        double x, y, z;
        int nb = sscanf(buffer, "%lf %lf %lf", &x, &y, &z);
        if(nb != 3) {
          if(!fgets(buffer, sizeof(buffer), fp)) break;
          sscanf(buffer, "%lf", &y);
          if(!fgets(buffer, sizeof(buffer), fp)) break;
          sscanf(buffer, "%lf", &z);
        }
        vertexVector[i] = new MVertex(x, y, z);
      }
      for(int i = 0; i < nbf; i++) {
        if(!fgets(buffer, sizeof(buffer), fp)) break;
        int n[3], nbe;
        int nb = sscanf(buffer, "%d %d %d %d", &nbe, &n[0], &n[1], &n[2]);
        if(nb != 4) {
          if(!fgets(buffer, sizeof(buffer), fp)) break;
          sscanf(buffer, "%d", &n[0]);
          if(!fgets(buffer, sizeof(buffer), fp)) break;
          sscanf(buffer, "%d", &n[1]);
          if(!fgets(buffer, sizeof(buffer), fp)) break;
          sscanf(buffer, "%d", &n[2]);
        }
        std::vector<MVertex *> vertices;
        if(!getMeshVertices(3, n, vertexVector, vertices)) {
          fclose(fp);
          return 0;
        }
        elements[0][elementary].push_back(new MTriangle(vertices));
      }
    }
  }

  for(int i = 0; i < (int)(sizeof(elements) / sizeof(elements[0])); i++)
    _storeElementsInEntities(elements[i]);
  _associateEntityWithMeshVertices();
  _storeVerticesInEntities(vertexVector);

  fclose(fp);
  return 1;
}

int GModel::writePLY2(const std::string &name)
{
  FILE *fp = Fopen(name.c_str(), "w");
  if(!fp) {
    Msg::Error("Unable to open file '%s'", name.c_str());
    return 0;
  }

  int numVertices = indexMeshVertices(true);
  int numTriangles = 0;
  for(auto it = firstFace(); it != lastFace(); ++it) {
    numTriangles += (*it)->triangles.size();
  }

  fprintf(fp, "%d\n", numVertices);
  fprintf(fp, "%d\n", numTriangles);

  std::vector<GEntity *> entities;
  getEntities(entities);
  for(std::size_t i = 0; i < entities.size(); i++)
    for(std::size_t j = 0; j < entities[i]->mesh_vertices.size(); j++)
      entities[i]->mesh_vertices[j]->writePLY2(fp);

  for(auto it = firstFace(); it != lastFace(); ++it) {
    for(std::size_t i = 0; i < (*it)->triangles.size(); i++)
      (*it)->triangles[i]->writePLY2(fp);
  }

  fclose(fp);
  return 1;
}

int GModel::writePLY(const std::string &name, bool binary, bool saveAll,
                     double scalingFactor)
{
  FILE *fp = Fopen(name.c_str(), binary ? "wb" : "w");
  if(!fp) {
    Msg::Error("Unable to open file '%s'", name.c_str());
    return 0;
  }

  if(noPhysicalGroups()) saveAll = true;
  int numVertices = indexMeshVertices(saveAll);
  std::vector<MElement *> elements;
  std::size_t maxNodes = 0;
  for(auto it = firstFace(); it != lastFace(); ++it) {
    GFace *gf = *it;
    if(!saveAll && gf->physicals.empty()) continue;
    for(std::size_t i = 0; i < gf->getNumMeshElements(); i++) {
      MElement *e = gf->getMeshElement(i);
      elements.push_back(e);
      maxNodes = std::max(maxNodes, e->getNumPrimaryVertices());
    }
  }
  // the number of nodes of a face as one byte, unless a polygon has more
  const bool countByte = (maxNodes < 256);

  const uint16_t one = 1;
  const bool littleEndian = (*(const char *)&one == 1);
  fprintf(fp, "ply\n");
  fprintf(fp, "format %s 1.0\n",
          !binary ? "ascii" :
                    (littleEndian ? "binary_little_endian" : "binary_big_endian"));
  fprintf(fp, "comment written by Gmsh\n");
  fprintf(fp, "element vertex %d\n", numVertices);
  fprintf(fp, "property double x\nproperty double y\nproperty double z\n");
  fprintf(fp, "element face %zu\n", elements.size());
  fprintf(fp, "property list %s int vertex_indices\n",
          countByte ? "uchar" : "int");
  fprintf(fp, "end_header\n");

  std::vector<GEntity *> entities;
  getEntities(entities);
  for(auto ge : entities) {
    for(auto v : ge->mesh_vertices) {
      if(v->getIndex() < 0) continue;
      double x[3] = {v->x() * scalingFactor, v->y() * scalingFactor,
                     v->z() * scalingFactor};
      if(binary)
        fwrite(x, sizeof(double), 3, fp);
      else
        fprintf(fp, "%.16g %.16g %.16g\n", x[0], x[1], x[2]);
    }
  }

  for(auto e : elements) {
    const std::size_t n = e->getNumPrimaryVertices();
    if(binary) {
      if(countByte) {
        unsigned char c = (unsigned char)n;
        fwrite(&c, 1, 1, fp);
      }
      else {
        int32_t c = (int32_t)n;
        fwrite(&c, sizeof(int32_t), 1, fp);
      }
      for(std::size_t i = 0; i < n; i++) {
        int32_t idx = (int32_t)e->getVertex(i)->getIndex() - 1;
        fwrite(&idx, sizeof(int32_t), 1, fp);
      }
    }
    else {
      fprintf(fp, "%zu", n);
      for(std::size_t i = 0; i < n; i++)
        fprintf(fp, " %ld", (long)e->getVertex(i)->getIndex() - 1);
      fprintf(fp, "\n");
    }
  }

  fclose(fp);
  return 1;
}
