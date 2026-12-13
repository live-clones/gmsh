// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef BNDRYLRDATA
#define BNDRYLRDATA

#include "SVector3.h"
#include "STensor3.h"
#include "MElement.h"
#include "MEdge.h"
#include "MFace.h"
#include <map>
#include <set>

class GFace;
class GRegion;
class MTriangle;
class BoundaryLayerField;

const int USEFANS__ = 1;

struct BoundaryLayerData {
  SVector3 _n;
  std::vector<MVertex *> _column;
  BoundaryLayerData() {}
  BoundaryLayerData(const SVector3 &dir, const std::vector<MVertex *> &column)
    : _n(dir), _column(column)
  {
  }
};

struct BoundaryLayerFan {
  MEdge _e1, _e2;
  bool sense;
  int type;
  BoundaryLayerFan(MEdge e1, MEdge e2, bool s = true, int type = 0)
    : _e1(e1), _e2(e2), sense(s), type(type)
  {
  }
};

// The node containers of BoundaryLayerColumns are keyed on MVertex* but
// ordered by node number, not by raw pointer value: boundary layer
// construction iterates them, so ordering by address would make the resulting
// mesh depend on where the allocator happened to put the nodes.
//
// The element containers below must NOT do the same. quadsToTriangles() in
// meshGFaceOptimize.cpp deletes the quadrangles it splits while they are still
// keys here, and then erases them by key; comparing the addresses of freed
// pointers is fine, but a comparator that dereferences them - as
// MElementPtrLessThan does, to read getNum() - crashes. Ordering by address is
// deliberate here.
typedef std::map<MElement *, MElement *> blElemToFirst;
typedef std::map<MElement *, std::vector<MElement *>> blElemColumns;

struct edgeColumn {
  const BoundaryLayerData &_c1, &_c2;
  edgeColumn(const BoundaryLayerData &c1, const BoundaryLayerData &c2)
    : _c1(c1), _c2(c2)
  {
  }
};

class BoundaryLayerColumns {
  std::map<MVertex *, BoundaryLayerFan, MVertexPtrLessThan> _fans;

public:
  // Element columns
  blElemToFirst _toFirst;
  blElemColumns _elemColumns;
  std::map<MFace, GFace *, MFaceLessThan> _inverse_classification;
  std::multimap<MVertex *, BoundaryLayerData, MVertexPtrLessThan> _data;
  size_t size() const { return _data.size(); }
  typedef std::multimap<MVertex *, BoundaryLayerData,
                        MVertexPtrLessThan>::iterator iter;
  typedef std::map<MVertex *, BoundaryLayerFan, MVertexPtrLessThan>::iterator
    iterf;
  std::multimap<MVertex *, MVertex *, MVertexPtrLessThan> _non_manifold_edges;
  std::multimap<MEdge, SVector3, MEdgeLessThan> _normals;
  void clearData()
  {
    _toFirst.clear();
    _elemColumns.clear();
    _inverse_classification.clear();
    _data.clear();
    _normals.clear();
    _non_manifold_edges.clear();
    _elemColumns.clear();
    _fans.clear();
  }
  void clearElementData()
  {
    _toFirst.clear();
    _elemColumns.clear();
  }
  // forget the elements for which gone() is true, which leave the mesh (only
  // their addresses are used: they may be deleted already)
  template <class P> void removeElements(P gone)
  {
    blElemColumns columns;
    _toFirst.clear();
    for(auto &c : _elemColumns) {
      std::vector<MElement *> left;
      for(MElement *e : c.second)
        if(!gone(e)) left.push_back(e);
      if(left.empty()) continue;
      MElement *first = left[0];
      for(MElement *e : left) _toFirst[e] = first;
      columns[first].swap(left);
    }
    _elemColumns.swap(columns);
  }
  // forget the nodes for which gone() is true, which are deleted (idem), with
  // the columns that go through them
  template <class P> void removeVertices(P gone)
  {
    for(auto it = _data.begin(); it != _data.end();) {
      bool g = gone(it->first);
      for(MVertex *v : it->second._column) g = g || gone(v);
      it = g ? _data.erase(it) : std::next(it);
    }
    // (the rest is only used while the boundary layer is built)
    _fans.clear();
    _normals.clear();
    _non_manifold_edges.clear();
    _inverse_classification.clear();
  }
  iter begin() { return _data.begin(); }
  iter end() { return _data.end(); }
  iterf beginf() { return _fans.begin(); }
  iterf endf() { return _fans.end(); }
  BoundaryLayerColumns() {}
  inline void addColumn(const SVector3 &dir, MVertex *v,
                        const std::vector<MVertex *> &_column)
  { _data.insert(std::make_pair(v, BoundaryLayerData(dir, _column))); }
  inline void addFan(MVertex *v, MEdge e1, MEdge e2, bool s, int type)
  { _fans.insert(std::make_pair(v, BoundaryLayerFan(e1, e2, s, type))); }
  inline const BoundaryLayerFan *getFan(MVertex *v) const
  {
    auto it = _fans.find(v);
    if(it != _fans.end()) { return &it->second; }
    return nullptr;
  }
  inline const BoundaryLayerData &getColumn(MVertex *v, MEdge e) const
  {
    auto it = _fans.find(v);
    int N = getNbColumns(v);
    if(N == 1) return getColumn(v, 0);
    MEdgeEqual aaa;
    if(it != _fans.end()) {
      if(aaa(it->second._e1, e))
        return getColumn(v, 0);
      else
        return getColumn(v, N - 1);
    }
    Msg::Error("Cannot handle embedded lines in boundary layers");
    static BoundaryLayerData error;
    return error;
  }
  edgeColumn getColumns(MVertex *v1, MVertex *v2, int side);
  inline int getNbColumns(MVertex *v) const { return (int)_data.count(v); }
  inline const BoundaryLayerData &getColumn(MVertex *v, int iColumn) const
  {
    int count = 0;
    for(auto itm = _data.lower_bound(v); itm != _data.upper_bound(v); ++itm) {
      if(count++ == iColumn) return itm->second;
    }
    static BoundaryLayerData error;
    return error;
  }
};

BoundaryLayerField *getBLField(GModel *gm);
bool buildAdditionalPoints2D(GFace *gf);
bool buildAdditionalPoints3D(GRegion *gr);
void buildMeshMetric(GFace *gf, double *uv, SMetric3 &m, double metric[3]);

#endif
