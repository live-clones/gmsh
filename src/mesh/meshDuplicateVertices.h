// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#pragma once

#include <unordered_map>
#include <vector>
#include <algorithm>

int getAppetiteForMotion(MVertex *v);

#include <unordered_map>
#include <algorithm>

class degeneratedVertices {
  // Union-Find
  std::unordered_map<MVertex *, MVertex *> parent;
  std::unordered_map<MVertex *, int> ufRank; // union-find rank (height/size)

  // best representative (largest appetite) of each root
  std::unordered_map<MVertex *, MVertex *>
    best; // root -> vertex of largest appetite
  std::unordered_map<MVertex *, int> bestAppetite; // root -> largest appetite

  degeneratedVertices() = default;

  void make_set(MVertex *x)
  {
    if(parent.count(x)) return;
    parent[x] = x;
    ufRank[x] = 0;
    best[x] = x;
    bestAppetite[x] = getAppetiteForMotion(x); // snapshot
  }

  MVertex *findRoot(MVertex *x)
  {
    auto it = parent.find(x);
    if(it == parent.end()) make_set(x);
    if(parent[x] == x) return x;
    parent[x] = findRoot(parent[x]);
    return parent[x];
  }

public:
  degeneratedVertices(const degeneratedVertices &) = delete;
  degeneratedVertices &operator=(const degeneratedVertices &) = delete;

  static degeneratedVertices &instance()
  {
    static degeneratedVertices instance_;
    return instance_;
  }

  void initialize()
  {
    parent.clear();
    ufRank.clear();
    best.clear();
    bestAppetite.clear();
  }

  // union, with priority to the largest appetite of the component
  void add(MVertex *a, MVertex *b)
  {
    MVertex *ra = findRoot(a);
    MVertex *rb = findRoot(b);
    if(ra == rb) return;

    // the winning root is the one with the larger bestAppetite
    int appA = bestAppetite[ra];
    int appB = bestAppetite[rb];

    // make ra the winning root
    if(appA < appB) {
      std::swap(ra, rb);
      std::swap(appA, appB);
    }

    // tie: broken with ufRank
    if(appA == appB && ufRank[ra] < ufRank[rb]) std::swap(ra, rb);

    // attach rb to ra
    parent[rb] = ra;
    if(appA == appB && ufRank[ra] == ufRank[rb]) ufRank[ra]++;

    // update the best vertex of component ra
    if(bestAppetite[rb] > bestAppetite[ra]) {
      best[ra] = best[rb];
      bestAppetite[ra] = bestAppetite[rb];
    }
  }

  // union-find root
  MVertex *find(MVertex *x) { return findRoot(x); }

  // the priority representative (largest appetite) of the family of x
  MVertex *representative(MVertex *x)
  {
    MVertex *r = findRoot(x);
    return best[r];
  }

  // appetite of the representative
  int representativeAppetite(MVertex *x)
  {
    MVertex *r = findRoot(x);
    return bestAppetite[r];
  }

  // optional: register a set of vertices beforehand (instead of the lazy
  // initialization)
  void seed(const std::vector<MVertex *> &vs)
  {
    for(auto *v : vs) make_set(v);
  }
};

void removeAllMeshEntitiesThatHaveSmallEdges();
