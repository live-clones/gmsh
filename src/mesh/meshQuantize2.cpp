// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <iostream>
#include <vector>
#include <cstdint>
#include <algorithm>
#include <functional>
#include <limits>
#include <numeric>
#include <unordered_map>
#include "GmshMessage.h"
#include "GModel.h"
#include "GEdge.h"
#include "GFace.h"
#include "ExtrudeParams.h"
#include "meshQuantize2.h"

using namespace std;

struct GF2Matrix {
    int rows = 0, cols = 0, W = 0;    // W = number of 64-bit words per row
    vector<vector<uint64_t>> a;       // a[r][w]

    GF2Matrix(int r=0, int c=0) { reset(r,c); }
    void reset(int r, int c) {
        rows = r; cols = c; W = (cols + 63) / 64;
        a.assign(rows, vector<uint64_t>(W, 0));
    }
    static inline void setbit(vector<uint64_t>& row, int j) {
        row[j >> 6] |= (uint64_t)1 << (j & 63);
    }
    static inline int getbit(const vector<uint64_t>& row, int j) {
        return (row[j >> 6] >> (j & 63)) & 1ULL;
    }
    static inline void xorrow(vector<uint64_t>& dst, const vector<uint64_t>& src) {
        for (size_t k = 0; k < dst.size(); ++k) dst[k] ^= src[k];
    }
};

struct GF2SolveWeightedResult {
    bool ok = false;
    vector<int> z;                 // particular solution over all columns (0/1)
    vector<vector<int>> kernel;    // null-space basis (vectors 0/1 of length m)
};

// Gaussian elimination on permuted columns; pivots only on allowed columns (U)
static GF2SolveWeightedResult solve_gf2_with_kernel(const GF2Matrix& A_in,
                                                    const vector<int>& b_in,
                                                    const vector<int>& perm,    // old -> new
                                                    const vector<int>& invperm, // new -> old
                                                    const vector<int>& col_is_in_U)
{
    int n = A_in.rows, m = A_in.cols;
    GF2Matrix A = A_in;
    vector<int> b = b_in;

    // Apply column permutation
    GF2Matrix Ap(n, m);
    for (int r = 0; r < n; ++r) {
        for (int oldc = 0; oldc < m; ++oldc) {
            if (GF2Matrix::getbit(A.a[r], oldc)) {
                int newc = perm[oldc];
                GF2Matrix::setbit(Ap.a[r], newc);
            }
        }
    }
    A = std::move(Ap);

    vector<int> where(m, -1);
    int row = 0;
    for (int col = 0; col < m && row < n; ++col) {
        // only pivot on columns permitted in U (unlocked)
        if (!col_is_in_U[ invperm[col] ]) continue;

        int sel = -1;
        for (int i = row; i < n; ++i) {
            if (GF2Matrix::getbit(A.a[i], col)) { sel = i; break; }
        }
        if (sel == -1) continue;

        if (sel != row) {
            swap(A.a[sel], A.a[row]);
            swap(b[sel], b[row]);
        }
        for (int i = 0; i < n; ++i) {
            if (i != row && GF2Matrix::getbit(A.a[i], col)) {
                GF2Matrix::xorrow(A.a[i], A.a[row]);
                b[i] ^= b[row];
            }
        }
        where[col] = row;
        ++row;
    }
    int rank = row;

    // Check consistency: all-zero A row => b must be 0
    for (int i = rank; i < n; ++i) {
        bool allzero = true;
        for (int w = 0; w < A.W; ++w) if (A.a[i][w]) { allzero = false; break; }
        if (allzero && b[i]) return {false, {}, {}};
    }

    // Particular solution (free vars = 0), in permuted order
    vector<int> z_perm(m, 0);
    for (int col = 0; col < m; ++col) {
        if (where[col] != -1) {
            int r = where[col];
            z_perm[col] = b[r] & 1;
        }
    }

    // Null space basis (permuted order): for each free column
    vector<vector<int>> kernel_perm;
    for (int free_col = 0; free_col < m; ++free_col) {
        if (where[free_col] != -1) continue; // not free
        vector<int> k(m, 0);
        k[free_col] = 1;
        for (int col = 0; col < m; ++col) {
            int r = where[col];
            if (r != -1) {
                if (GF2Matrix::getbit(A.a[r], free_col)) k[col] ^= 1;
            }
        }
        kernel_perm.push_back(std::move(k));
    }

    // Un-permute back to original column order
    vector<int> z(m, 0);
    for (int oldc = 0; oldc < m; ++oldc) z[oldc] = z_perm[ perm[oldc] ];

    vector<vector<int>> kernel;
    kernel.reserve(kernel_perm.size());
    for (auto& kp : kernel_perm) {
        vector<int> kg(m, 0);
        for (int oldc = 0; oldc < m; ++oldc) kg[oldc] = kp[ perm[oldc] ];
        kernel.push_back(std::move(kg));
    }

    return {true, z, kernel};
}

struct Solution {
    vector<int> n;   // final nonnegative solution
    bool ok = false;
    int flips = 0;   // Hamming weight of z
    double cost = 0.0; // sum w_i z_i
};

// decreasing weights in N; only unmeshed (degenerate) curves are locked,
// besides the ones the caller fixes (transfinite curves): a
// single-segment curve can still be flipped up to 2 segments, and must be
// allowed to, or a face bounded only by such curves stays odd forever (and,
// since odd faces always come in pairs, forces another odd face elsewhere)
static inline double weight_from_N(int Ni) {
    if (Ni <= 0) return std::numeric_limits<double>::infinity(); // locked
    return 1.0 / double(Ni); // simple decreasing rule
}

Solution compute_weighted_even_faces(const vector<int>& N,
                                     const vector<vector<int>>& faces,
                                     const vector<int>& fixed)
{
    const int m = (int)N.size();
    const int f = (int)faces.size();

    // Build A and b = A*N mod 2
    GF2Matrix A(f, m);
    vector<int> b(f, 0);
    for (int j = 0; j < f; ++j) {
        int sum = 0;
        for (int i : faces[j]) {
            if (i < 0 || i >= m) continue;
            GF2Matrix::setbit(A.a[j], i);
            sum ^= (N[i] & 1);
        }
        b[j] = sum & 1;
    }

    // Locks and weights
    vector<int> locked(m, 0);
    vector<double> w(m, 0.0);
    for (int i = 0; i < m; ++i) {
        w[i] = weight_from_N(N[i]);
        if (!isfinite(w[i]) || fixed[i]) locked[i] = 1;
    }

    // Columns allowed for pivoting: U = not locked
    vector<int> col_is_in_U(m, 0);
    for (int i = 0; i < m; ++i) col_is_in_U[i] = !locked[i];

    // Column ordering: unlocked by increasing weight; locked last
    vector<int> order(m); iota(order.begin(), order.end(), 0);
    stable_sort(order.begin(), order.end(), [&](int a, int b){
        if (locked[a] != locked[b]) return locked[a] < locked[b];
        return w[a] < w[b];
    });
    vector<int> perm(m, 0), invperm(m, 0);
    for (int newc = 0; newc < m; ++newc) {
        int oldc = order[newc];
        perm[oldc] = newc;
        invperm[newc] = oldc;
    }

    // Solve and get kernel
    auto res = solve_gf2_with_kernel(A, b, perm, invperm, col_is_in_U);
    if (!res.ok) return {{}, false, 0, 0.0};

    // Apply locks: force z_i = 0 for locked
    vector<int> z = res.z;
    for (int i = 0; i < m; ++i) if (locked[i]) z[i] = 0;

    auto weighted_cost = [&](const vector<int>& zvec)->double{
        double c = 0.0;
        for (int i = 0; i < m; ++i) if (zvec[i]) c += w[i];
        return c;
    };
    double bestCost = weighted_cost(z);

    // Greedy improvement in kernel space
    bool improved = true;
    while (improved) {
        improved = false;
        for (const auto& k : res.kernel) {
            bool touches_locked = false;
            for (int i = 0; i < m; ++i) if (k[i] && locked[i]) { touches_locked = true; break; }
            if (touches_locked) continue;

            double delta = 0.0;
            for (int i = 0; i < m; ++i) if (k[i]) delta += (z[i] ? -w[i] : +w[i]);
            if (delta < -1e-15) {
                for (int i = 0; i < m; ++i) if (k[i]) z[i] ^= 1;
                bestCost += delta;
                improved = true;
            }
        }
    }

    // Reconstruct n with non-negativity
    vector<int> n = N;
    int flips = 0;
    for (int i = 0; i < m; ++i) {
        if (!z[i]) continue;
        ++flips;
        // prefer flipping down, but never down to a single segment: a curve
        // of 2 elements between curves of many would leave a sliver
        if (N[i] > 2) n[i] = N[i] - 1;
        else          n[i] = N[i] + 1;
    }

    return {n, true, flips, bestCost};
}

// The cycles of the graph made by the curves of a surface (its boundary, seams
// and embedded curves), from a spanning tree: any closed path along the curves
// is a combination of them
static vector<vector<GEdge *>> cyclesOfCurves(GFace *gf)
{
  vector<GEdge *> curves;
  vector<GEdge *> all = gf->edges(), embedded = gf->getEmbeddedEdges();
  all.insert(all.end(), embedded.begin(), embedded.end());
  for(GEdge *ge : all)
    if(!ge->isMeshDegenerated() &&
       find(curves.begin(), curves.end(), ge) == curves.end())
      curves.push_back(ge);

  // the path of each vertex to the root of its tree
  unordered_map<GVertex *, vector<GEdge *>> path;
  vector<bool> used(curves.size(), false);
  bool added = true;
  while(added) {
    added = false;
    for(size_t i = 0; i < curves.size(); i++) {
      GVertex *v0 = curves[i]->getBeginVertex(), *v1 = curves[i]->getEndVertex();
      if(used[i] || !v0 || !v1 || v0 == v1) continue;
      bool in0 = path.count(v0), in1 = path.count(v1);
      if(in0 == in1) continue;
      vector<GEdge *> p = path[in0 ? v0 : v1];
      p.push_back(curves[i]);
      path[in0 ? v1 : v0] = p;
      used[i] = added = true;
    }
    // a new tree
    for(size_t i = 0; i < curves.size() && !added; i++) {
      GVertex *v0 = curves[i]->getBeginVertex(), *v1 = curves[i]->getEndVertex();
      if(used[i] || !v0 || !v1 || v0 == v1 || path.count(v0)) continue;
      path[v0] = {};
      added = true;
    }
  }

  vector<vector<GEdge *>> cycles;
  for(size_t i = 0; i < curves.size(); i++) {
    if(used[i]) continue;
    vector<GEdge *> c(1, curves[i]);
    GVertex *v0 = curves[i]->getBeginVertex(), *v1 = curves[i]->getEndVertex();
    if(v0 && v1 && v0 != v1) {
      // (what the two paths share is counted twice, i.e. not at all)
      c.insert(c.end(), path[v0].begin(), path[v0].end());
      c.insert(c.end(), path[v1].begin(), path[v1].end());
    }
    cycles.push_back(c);
  }
  return cycles;
}

// fills `faces` (faces -> curve indices [0..m-1]) and `N` (number of 1D
// elements per curve)
void quantizeCurvesForEvenSurfaceSubdivision(vector<int> &curveTags,
                                             vector<int> &N, bool cycles)
{
  // --- 1. list all the surfaces (dim=2) and all the curves (dim=1)
  vector<vector<int>> faces;
  GModel *m = GModel::current();
  vector<pair<int,int>> surfaces, curves;
  for(auto it = m->firstFace(); it != m->lastFace(); ++it)
    surfaces.push_back({2, (*it)->tag()});
  for(auto it = m->firstEdge(); it != m->lastEdge(); ++it)
    curves.push_back({1, (*it)->tag()});

  //    printf("%lu %lu\n",surfaces.size(),curves.size());

  // --- 2. map curve tag -> compact index [0..m-1]
  curveTags.reserve(curves.size());
  for (const auto &c : curves) curveTags.push_back(c.second);

  unordered_map<int,int> tag2idx;
  tag2idx.reserve(curveTags.size());
  for (size_t i = 0; i < curveTags.size(); ++i) tag2idx[curveTags[i]] = (int)i;

  // A periodic curve is meshed as a copy of its master: both have the same
  // number of elements, i.e. they are the same unknown (the one of the master)
  auto master = [&](int tag) {
    GEdge *ge = m->getEdgeByTag(tag);
    for(int depth = 0; ge && ge->getMeshMaster() != ge && depth < 100; depth++)
      ge = dynamic_cast<GEdge *>(ge->getMeshMaster());
    return ge ? ge->tag() : tag;
  };
  vector<int> masterIdx(curveTags.size());
  for (size_t i = 0; i < curveTags.size(); ++i) {
    auto it = tag2idx.find(master(curveTags[i]));
    masterIdx[i] = (it != tag2idx.end()) ? it->second : (int)i;
  }

  auto extrusion = [](const ExtrudeParams *ep) {
    return (ep && ep->mesh.ExtrudeMesh) ? ep : nullptr;
  };
  // the unknowns whose sum is the number of elements of a curve: the ones of
  // its sources if it is a copy of curves of an extrusion, otherwise its own
  std::function<void(int, vector<int> &)> addUnknowns = [&](int i,
                                                            vector<int> &f) {
    i = masterIdx[i];
    GEdge *ge = m->getEdgeByTag(curveTags[i]);
    const ExtrudeParams *ep = extrusion(ge->meshAttributes.extrude);
    if(!ep || ep->geo.Mode != COPIED_ENTITY) {
      f.push_back(i);
      return;
    }
    vector<int> sources = ep->geo.chain;
    if(sources.empty()) sources.push_back(ep->geo.Source);
    for(int s : sources) {
      auto it = tag2idx.find(std::abs(s));
      if(it != tag2idx.end() && it->second != i) addUnknowns(it->second, f);
    }
  };
  // an unknown present twice (a curve and its periodic copy) does not change
  // the parity: drop the pair
  auto addEquation = [&](vector<int> &f) {
    std::sort(f.begin(), f.end());
    vector<int> odd;
    for (size_t i = 0; i < f.size(); ++i) {
      if (i + 1 < f.size() && f[i] == f[i + 1]) i++;
      else odd.push_back(f[i]);
    }
    faces.push_back(odd);
  };

  // --- 3. faces: for each surface, get its boundary curves (dim=1)
  faces.clear();
  faces.reserve(surfaces.size());
  for (const auto &s : surfaces) {
    // the transfinite surfaces are structured: their curves need no even total
    GFace *gf = m->getFaceByTag(s.second);
    if(gf && gf->meshAttributes.method == MESH_TRANSFINITE) continue;
    if(cycles) {
      // (the extruded surfaces are structured or copies as well)
      if(!gf || !gf->recombined() || extrusion(gf->meshAttributes.extrude))
        continue;
      for(auto &c : cyclesOfCurves(gf)) {
        vector<int> f;
        for(GEdge *ge : c) addUnknowns(tag2idx[ge->tag()], f);
        addEquation(f);
      }
      continue;
    }
    vector<pair<int,int>> boundary;
    // combined=true (no duplicates), oriented=true, recursive=false
    m->getBoundaryTags({s}, boundary, true, true, false);
    //    printf("face %d %lu bnd\n",s.second,boundary.size());
    vector<int> f;
    f.reserve(boundary.size());
    for (const auto &b : boundary) {
      //      printf("%d ",b.second);
      if(b.first != 1) continue; // only the 1D entities are kept
      auto it = tag2idx.find(std::abs(b.second));
      if (it != tag2idx.end()) addUnknowns(it->second, f);
    }
    addEquation(f);
  }

  // --- 4. N_i = number of 1D mesh elements on curve i
  // NB: all the 1D element types are counted (2-, 3-, 4-node lines, etc.)
  N.assign((int)curveTags.size(), 0);

  for (size_t i = 0; i < curveTags.size(); ++i) {
    int ctag = curveTags[i];

    GEdge *ge = m->getEdgeByTag(ctag);
    std::size_t count = ge ? ge->getNumMeshElements() : 0;

    N[i] = static_cast<int>(count);
  }

  //  for (auto l : faces){
  //    for (auto e : l){
  //      printf("(%d,%d) ",e,curveTags[e]);
  //    }
  //    printf("\n");
  //  }

  // the transfinite curves keep their number of elements (as in
  // makeCurveMeshesEven), and so do their periodic masters; those extruded
  // from a point have the layers of the extrusion
  vector<int> fixed(curveTags.size(), 0);
  for (size_t i = 0; i < curveTags.size(); ++i) {
    GEdge *ge = m->getEdgeByTag(curveTags[i]);
    if(!ge) continue;
    const ExtrudeParams *ep = extrusion(ge->meshAttributes.extrude);
    if(ge->meshAttributes.method == MESH_TRANSFINITE ||
       (ep && ep->geo.Mode != COPIED_ENTITY))
      fixed[masterIdx[i]] = 1;
  }

  auto sol = compute_weighted_even_faces(N, faces, fixed);
  if(!sol.ok) {
    Msg::Warning("Curve quantization for even surface subdivision failed, "
                 "keeping the current curve meshes");
    return;
  }
  Msg::Debug("Curve quantization: flips=%d, weighted cost=%g",
             sol.flips, sol.cost);
  N = sol.n;
  for (size_t i = 0; i < curveTags.size(); ++i) N[i] = N[masterIdx[i]];
}
