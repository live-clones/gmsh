// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef SPOINT3_KDTREE_H
#define SPOINT3_KDTREE_H

#include <cmath>
#include <limits>
#include "SPoint3.h"
#include "nanoflann.hpp"

struct SPoint3Cloud {
  std::vector<SPoint3> pts;
};

template <typename Derived> struct SPoint3CloudAdaptor {
  const Derived &obj;
  SPoint3CloudAdaptor(const Derived &obj_) : obj(obj_) {}
  inline const Derived &derived() const { return obj; }
  inline size_t kdtree_get_point_count() const { return derived().pts.size(); }
  inline double kdtree_distance(const double *p1, const size_t idx_p2,
                                size_t /*size*/) const
  {
    const double d0 = p1[0] - derived().pts[idx_p2].x();
    const double d1 = p1[1] - derived().pts[idx_p2].y();
    const double d2 = p1[2] - derived().pts[idx_p2].z();
    return d0 * d0 + d1 * d1 + d2 * d2;
  }
  inline double kdtree_get_pt(const size_t idx, int dim) const
  {
    if(dim == 0)
      return derived().pts[idx].x();
    else if(dim == 1)
      return derived().pts[idx].y();
    else
      return derived().pts[idx].z();
  }
  template <class BBOX> bool kdtree_get_bbox(BBOX & /*bb*/) const
  {
    return false;
  }
};

typedef nanoflann::KDTreeSingleIndexAdaptor
  <nanoflann::L2_Simple_Adaptor<double, SPoint3CloudAdaptor<SPoint3Cloud> >,
   SPoint3CloudAdaptor<SPoint3Cloud>, 3> SPoint3KDTreeBase;

// SPoint3KDTree adds an exact one-nearest query that avoids the generic
// KNNResultSet path. It visits the same nodes in the same order as
// findNeighbors() with a one-element KNNResultSet and eps 0, so the result
// including ties is unchanged.
class SPoint3KDTree : public SPoint3KDTreeBase {
  typedef SPoint3KDTreeBase Base;
  typedef Base::Node Node;

  struct FlatPoint {
    double x, y, z;
  };

  struct Frame {
    const Node *other;
    double mindistsq;
    double cut_dist;
    double dst;
    int dim;
    bool second;
  };

  // points in vind order so leaf scans are sequential; indices stay in vind
  std::vector<FlatPoint> _flatPts;

  void searchLeaf(const double *vec, const Node *node, double &best,
                  std::size_t &bestIdx) const
  {
    for(std::size_t i = node->node_type.lr.left;
        i < node->node_type.lr.right; i++) {
      const FlatPoint &p = _flatPts[i];
      const double d0 = vec[0] - p.x;
      const double d1 = vec[1] - p.y;
      const double d2 = vec[2] - p.z;
      const double dist = d0 * d0 + d1 * d1 + d2 * d2;
      if(dist < best) {
        best = dist;
        bestIdx = vind[i];
      }
    }
  }

  void searchRecursive(const double *vec, const Node *node, double mindistsq,
                       double *dists, double &best,
                       std::size_t &bestIdx) const
  {
    if(node->child1 == nullptr && node->child2 == nullptr) {
      searchLeaf(vec, node, best, bestIdx);
      return;
    }
    const int dim = node->node_type.sub.divfeat;
    const double val = vec[dim];
    const double diff1 = val - node->node_type.sub.divlow;
    const double diff2 = val - node->node_type.sub.divhigh;
    const Node *bestChild;
    const Node *otherChild;
    double cut_dist;
    if((diff1 + diff2) < 0) {
      bestChild = node->child1;
      otherChild = node->child2;
      cut_dist = (val - node->node_type.sub.divhigh) *
                 (val - node->node_type.sub.divhigh);
    }
    else {
      bestChild = node->child2;
      otherChild = node->child1;
      cut_dist = (val - node->node_type.sub.divlow) *
                 (val - node->node_type.sub.divlow);
    }
    searchRecursive(vec, bestChild, mindistsq, dists, best, bestIdx);
    const double dst = dists[dim];
    mindistsq = mindistsq + cut_dist - dst;
    dists[dim] = cut_dist;
    if(mindistsq <= best)
      searchRecursive(vec, otherChild, mindistsq, dists, best, bestIdx);
    dists[dim] = dst;
  }

public:
  SPoint3KDTree(int dim, const SPoint3CloudAdaptor<SPoint3Cloud> &adaptor,
                const nanoflann::KDTreeSingleIndexAdaptorParams &params)
    : Base(dim, adaptor, params)
  {
  }
  void buildIndex()
  {
    Base::buildIndex();
    const std::vector<SPoint3> &pts = dataset.obj.pts;
    _flatPts.resize(vind.size());
    for(std::size_t i = 0; i < vind.size(); i++) {
      const SPoint3 &p = pts[vind[i]];
      _flatPts[i].x = p.x();
      _flatPts[i].y = p.y();
      _flatPts[i].z = p.z();
    }
  }
  // the nearest point index and squared distance; false if no point was
  // found (empty tree or non-finite query). A hint index seeds the search;
  // (std::numeric_limits<std::size_t>::max)() means no hint.
  bool nearest(const double *query, std::size_t &index, double &dist2,
               std::size_t hint =
                 (std::numeric_limits<std::size_t>::max)()) const
  {
    index = 0;
    dist2 = (std::numeric_limits<double>::max)();
    double hintDist = 0., hintBound = 0.;
    bool seeded = false;
    if(hint < size() && hint < dataset.kdtree_get_point_count()) {
      hintDist = distance(query, hint, 3);
      if(std::isfinite(hintDist)) {
        // Nudge the seed up one ulp so an equidistant point still replaces it,
        // keeping the search's tie choice, then the hint itself lowers it back.
        hintBound =
          std::nextafter(hintDist, std::numeric_limits<double>::infinity());
        index = hint;
        dist2 = hintBound;
        seeded = true;
      }
    }
    if(_flatPts.size() != vind.size()) {
      nanoflann::KNNResultSet<double> res(1);
      res.init(&index, &dist2);
      if(seeded) res.addPoint(hintBound, hint);
      findNeighbors(res, query, nanoflann::SearchParams());
      if(seeded && dist2 == hintBound) dist2 = hintDist;
      return res.size() != 0;
    }
    if(size() == 0) return false;
    if(!root_node)
      throw std::runtime_error(
        "[nanoflann] findNeighbors() called before building the index.");
    double dists[3] = {0., 0., 0.};
    double mindistsq = 0.;
    for(int i = 0; i < 3; i++) {
      if(query[i] < root_bbox[i].low) {
        const double d = query[i] - root_bbox[i].low;
        dists[i] = d * d;
        mindistsq += dists[i];
      }
      if(query[i] > root_bbox[i].high) {
        const double d = query[i] - root_bbox[i].high;
        dists[i] = d * d;
        mindistsq += dists[i];
      }
    }
    const Node *node = root_node;
    Frame stack[64];
    int sp = 0;
    for(;;) {
      while(node) {
        if(node->child1 == nullptr && node->child2 == nullptr) {
          searchLeaf(query, node, dist2, index);
          node = nullptr;
          break;
        }
        const int dim = node->node_type.sub.divfeat;
        const double val = query[dim];
        const double diff1 = val - node->node_type.sub.divlow;
        const double diff2 = val - node->node_type.sub.divhigh;
        const Node *bestChild;
        const Node *otherChild;
        double cut_dist;
        if((diff1 + diff2) < 0) {
          bestChild = node->child1;
          otherChild = node->child2;
          cut_dist = (val - node->node_type.sub.divhigh) *
                     (val - node->node_type.sub.divhigh);
        }
        else {
          bestChild = node->child2;
          otherChild = node->child1;
          cut_dist = (val - node->node_type.sub.divlow) *
                     (val - node->node_type.sub.divlow);
        }
        if(sp == 64) { // deep trees fall back to recursion
          searchRecursive(query, node, mindistsq, dists, dist2, index);
          node = nullptr;
          break;
        }
        Frame &f = stack[sp++];
        f.other = otherChild;
        f.mindistsq = mindistsq;
        f.cut_dist = cut_dist;
        f.dst = dists[dim];
        f.dim = dim;
        f.second = false;
        node = bestChild;
      }
      bool next = false;
      while(sp > 0) {
        Frame &f = stack[sp - 1];
        if(!f.second) {
          const double other_mindist = f.mindistsq + f.cut_dist - f.dst;
          dists[f.dim] = f.cut_dist;
          if(other_mindist <= dist2) {
            f.second = true;
            mindistsq = other_mindist;
            node = f.other;
            next = true;
            break;
          }
          dists[f.dim] = f.dst;
        }
        else {
          dists[f.dim] = f.dst;
        }
        --sp;
      }
      if(!next) break;
    }
    if(seeded && dist2 == hintBound) dist2 = hintDist;
    return seeded || dist2 < (std::numeric_limits<double>::max)();
  }
};

// exact nearest neighbor search in a set of points: fill points(), call
// build(), then query (concurrent queries are safe)
class SPoint3Search {
private:
  SPoint3Cloud _pc;
  SPoint3CloudAdaptor<SPoint3Cloud> _adaptor;
  SPoint3KDTree *_tree;

public:
  SPoint3Search() : _adaptor(_pc), _tree(nullptr) {}
  SPoint3Search(const SPoint3Search &) = delete;
  SPoint3Search &operator=(const SPoint3Search &) = delete;
  ~SPoint3Search() { delete _tree; }
  std::vector<SPoint3> &points() { return _pc.pts; }
  const SPoint3 &point(std::size_t i) const { return _pc.pts[i]; }
  std::size_t size() const { return _pc.pts.size(); }
  void build()
  {
    delete _tree;
    _tree = new SPoint3KDTree(3, _adaptor,
                              nanoflann::KDTreeSingleIndexAdaptorParams(10));
    _tree->buildIndex();
  }
  void clear()
  {
    delete _tree;
    _tree = nullptr;
    _pc.pts.clear();
  }
  // the (at most) k closest points by increasing distance, with their squared
  // distances; returns how many were found
  std::size_t nearest(const SPoint3 &p, std::size_t k, std::size_t *idx,
                      double *dist2) const
  {
    if(!_tree) return 0;
    double xyz[3] = {p.x(), p.y(), p.z()};
    if(k == 1) {
      std::size_t i;
      double d;
      if(_tree->nearest(xyz, i, d)) {
        *idx = i;
        *dist2 = d;
        return 1;
      }
      *dist2 = (std::numeric_limits<double>::max)();
      return 0;
    }
    return _tree->knnSearch(xyz, k, idx, dist2);
  }
  // the same, among the points at a squared distance smaller than maxDist2:
  // the search prunes everything farther, and finds the points nearest()
  // finds (in the same order) when they are at least k in that ball
  std::size_t nearestWithin(const SPoint3 &p, std::size_t k, std::size_t *idx,
                            double *dist2, double maxDist2) const
  {
    if(!_tree || !k) return 0;
    double xyz[3] = {p.x(), p.y(), p.z()};
    nanoflann::KNNResultSet<double> result(k);
    result.init(idx, dist2);
    dist2[k - 1] = maxDist2;
    _tree->findNeighbors(result, xyz, nanoflann::SearchParams());
    return result.size();
  }
  // the closest point, or size() if there is none
  std::size_t nearest(const SPoint3 &p, double *dist2 = nullptr) const
  {
    std::size_t idx;
    double d2;
    if(!nearest(p, 1, &idx, &d2)) return size();
    if(dist2) *dist2 = d2;
    return idx;
  }
};

#endif
