// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef SPOINT3_KDTREE_H
#define SPOINT3_KDTREE_H

#include "SPoint3.h"
#include <limits>
#include <vector>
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
   SPoint3CloudAdaptor<SPoint3Cloud>, 3> SPoint3KDTree;

// the same tree with a nearest-point query that visits the nodes and points in
// the same order and with the same tests as findNeighbors() with a
// KNNResultSet(1), so a tie picks the same point. The points are copied in leaf
// order, so each leaf is read as one block.
class SPoint3KDTree1NN : public SPoint3KDTree {
private:
  std::vector<double> _xyz;

  void _search(const Node *node, const double *q, double mindistsq,
               const double *dists0, std::size_t &best, double &bestDist) const
  {
    double dists[3] = {dists0[0], dists0[1], dists0[2]};
    while(node->child1 || node->child2) {
      const int f = node->node_type.sub.divfeat;
      const double val = q[f];
      const double diff1 = val - node->node_type.sub.divlow;
      const double diff2 = val - node->node_type.sub.divhigh;
      const Node *bestChild, *otherChild;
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
      _search(bestChild, q, mindistsq, dists, best, bestDist);
      mindistsq = mindistsq + cut_dist - dists[f];
      if(!(mindistsq <= bestDist)) return;
      dists[f] = cut_dist;
      node = otherChild;
    }
    const double *p = &_xyz[3 * node->node_type.lr.left];
    for(std::size_t i = node->node_type.lr.left; i < node->node_type.lr.right;
        ++i, p += 3) {
      const double d0 = q[0] - p[0];
      const double d1 = q[1] - p[1];
      const double d2 = q[2] - p[2];
      const double dist = d0 * d0 + d1 * d1 + d2 * d2;
      if(dist < bestDist) {
        bestDist = dist;
        best = i;
      }
    }
  }

public:
  SPoint3KDTree1NN(const SPoint3CloudAdaptor<SPoint3Cloud> &adaptor,
                   std::size_t leafSize)
    : SPoint3KDTree(3, adaptor,
                    nanoflann::KDTreeSingleIndexAdaptorParams(leafSize))
  {
  }
  void build()
  {
    buildIndex();
    _xyz.resize(3 * vind.size());
    for(std::size_t i = 0; i < vind.size(); i++)
      for(int d = 0; d < 3; d++)
        _xyz[3 * i + d] = dataset.kdtree_get_pt(vind[i], d);
  }
  // index of the nearest point (0 if none) and its squared distance
  // (DBL_MAX if none)
  void nearest(const double *q, std::size_t &idx, double &dist2) const
  {
    idx = 0;
    dist2 = std::numeric_limits<double>::max();
    if(!root_node) return;
    double dists[3] = {0., 0., 0.};
    double distsq = 0.;
    for(int i = 0; i < 3; ++i) {
      if(q[i] < root_bbox[i].low) {
        dists[i] = (q[i] - root_bbox[i].low) * (q[i] - root_bbox[i].low);
        distsq += dists[i];
      }
      if(q[i] > root_bbox[i].high) {
        dists[i] = (q[i] - root_bbox[i].high) * (q[i] - root_bbox[i].high);
        distsq += dists[i];
      }
    }
    std::size_t best = vind.size();
    _search(root_node, q, distsq, dists, best, dist2);
    if(best < vind.size()) idx = vind[best];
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
