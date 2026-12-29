// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.

// Local optimization of a mixed triangle/quad surface mesh, one face at a time.
//
//  - The face is imported into a half-edge complex (qoHalfEdge.h).
//  - A cavity is a small disk of cells. Every way of re-meshing it with the same
//    boundary (with or without one or two interior points) is a candidate, and
//    so is a row of quads along the boundary of the face where a node of it has
//    too few cells.
//  - A candidate, like a nodal move (tangent-plane Winslow projected on the CAD),
//    is applied only if the energy decreases and all its cells are valid. The
//    energy is the shape of the cells (all the corners of a quad count, as in a
//    Winslow energy) plus a valence term after Kinney (CleanUp, 1997): a node
//    should have angle/90 quads around it. It is measured in each cavity, against
//    the mean normal of its boundary: two cavities that overlap can undo each
//    other, and a cavity found again in a state it was rewritten from kCycle
//    times in a round is left as it is (see state()).
//  - A work queue schedules cavities around what changed.
//  - Warping is not in the energy: an invalid or too warped quad is finally split
//    in two triangles along the diagonal closest to the CAD.

#include "qoOptimizer.h"
#include "boundaryLayersData.h"
#include "ExtrudeParams.h"
#include "GmshDefines.h"
#include "qoFace.h"
#include "qoPatch.h"
#include "smallCavityWinslow.h"
#include "GFace.h"
#include "GModel.h"
#include "GmshMessage.h"
#include "SPoint2.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <deque>
#include <exception>
#include <functional>
#include <limits>
#include <set>
#include <unordered_map>
#include <unordered_set>

namespace QuadOpt {
  namespace {

    // ------------------------------------------------------------------------
    // Energy model
    // ------------------------------------------------------------------------

    constexpr double kTriangleCost = 0.3; // a triangle costs this much extra
    constexpr double kValenceWeight = 0.03;
    constexpr double kMinQuality = 1.e-3; // below: the cell is not valid
    constexpr double kRepairQuality = 1.e-4; // least quality of a cell in a bare polygon
    constexpr double kGain = 1.e-3; // minimal energy drop of a rewrite
    constexpr double kSmoothGain = 1.e-4; // minimal energy drop of a move
    constexpr double kCadTolerance = 0.03; // centroid-to-CAD / mean edge length
    constexpr double kCadSlack = 0.1; // a rewrite may cut the CAD this much more
    constexpr double kMinSplitQuality = 0.2; // triangles of a split: ~10 deg
    constexpr double kRegularQuality = 0.5; // of the quads of a regular zone
    constexpr double kFlatQuality = 0.1; // a quad below (angle > ~174) is split
    constexpr double kMinCadAlignment = 0.3; // cosine(cell normal, CAD normal)
    constexpr std::size_t kMaxLoop = 12; // largest cavity boundary
    constexpr int kMaxInterior = 3; // new points of a candidate
    constexpr std::size_t kMaxCandidates = 4000;
    constexpr double kPatchSizeSlack = 0.25; // a patch keeps its cell count
    constexpr double kGrowth = 1.5; // see shortEnough()
    constexpr int kCycle = 8; // rewrites of a cavity from one state in a round

    // A piece of a candidate: valid, and a quad neither nearly flat nor warped
    // beyond the limits (otherwise a merge would recreate what the final split
    // removes, forever).
    bool acceptable(double q, const SVector3 *p, int n, double maximumWarping)
    {
      return n == 3 ? q > kMinQuality
                    : q >= kFlatQuality && warpingWithin(p, maximumWarping);
    }

    // A rewrite adds no edge longer than the longest edge of the cells it
    // replaces, or than kGrowth times the median edge of the face before the
    // optimization: the quality is blind to the size, and merges would
    // otherwise stretch the mesh step by step.
    bool shortEnough(const SVector3 *p, int n, double longest)
    {
      for(int i = 0; i < n; ++i)
        if((p[(i + 1) % n] - p[i]).norm() > longest) return false;
      return true;
    }

    // Cost of a cell of quality q. The quality only sees the worst corner of a
    // quad: its shear, computed from the corners p, adds the others (qoFace.h).
    double cost(double q, int n, const SVector3 *p = nullptr)
    {
      q = q > kMinQuality ? std::min(q, 1.) : -1.; // an invalid cell is invalid
      const double bad = std::max(0., 0.3 - q);
      return (1. - q) * (1. - q) + 10. * bad * bad +
             (n == 3 ? kTriangleCost : p && q > 0. ? shear(p) : 0.);
    }

    // A node with n cells around an angle theta (degrees) should have theta/90
    // of them. Ignored if a triangle touches the node.
    double valenceCost(int n, double theta)
    {
      const double d = n - theta / 90.;
      return kValenceWeight * d * d;
    }

    // ------------------------------------------------------------------------
    // Candidates and cavities
    // ------------------------------------------------------------------------

    struct Piece {
      int n;
      std::array<int, 4> v; // indices in the cavity loop; loop size = interior 1
    };

    // At most twelve pieces: a candidate allocates nothing.
    struct Pieces {
      Piece p[12];
      int n = 0;
      void push_back(const Piece &piece) { p[n++] = piece; }
      void pop_back() { --n; }
      const Piece *begin() const { return p; }
      const Piece *end() const { return p + n; }
    };

    struct Candidate {
      Pieces pieces;
      int interior = 0; // new points, at indices loop.size(), loop.size() + 1...
      SVector3 center[kMaxInterior]; // first guesses for them
    };

    // A disk of cells, with everything needed to judge a replacement.
    struct Cavity {
      std::vector<int> cells;
      std::vector<int> loop; // oriented boundary
      std::vector<int> inner; // vertices strictly inside (all movable)
      Points P; // loop positions
      SVector3 normal; // mean normal of the loop
      std::vector<int> count; // old cells at each loop vertex
      std::vector<double> theta; // angle around each loop vertex, degrees
      std::vector<char> triangle; // a triangle outside the cavity touches it
      std::vector<char> border; // the loop edge leaving the vertex bounds the face
      Points N; // CAD normals at the loop vertices, then at the interior points
      int triangles = 0;
      double longest = 0.; // longest edge of the cells, see shortEnough()
      double energy = 0.; // current energy, valence included
      double deviation = -1.; // CAD deviation of the cells, computed lazily
      int size() const { return int(loop.size()); }
    };

    // Laplacian relaxation of the interior points of a candidate, loop fixed: a
    // cheap stand-in for judging it after smoothing.
    void relax(Candidate &candidate, const Points &P)
    {
      const int m = int(P.size());
      Points Q = P;
      for(int k = 0; k < candidate.interior; ++k) Q.push_back(candidate.center[k]);
      for(int iteration = 0; iteration < 4; ++iteration)
        for(int k = 0; k < candidate.interior; ++k) {
          SVector3 sum(0., 0., 0.);
          int n = 0;
          for(const Piece &piece : candidate.pieces)
            for(int i = 0; i < piece.n; ++i)
              if(piece.v[i] == m + k) {
                sum += Q[piece.v[(i + 1) % piece.n]] + Q[piece.v[(i + piece.n - 1) % piece.n]];
                n += 2;
              }
          if(n) Q[m + k] = sum * (1. / n);
        }
      for(int k = 0; k < candidate.interior; ++k) candidate.center[k] = Q[m + k];
    }

    class FaceOptimizer : public FaceMesh {
    public:
      FaceOptimizer(GFace *gf, const Options &options)
        : FaceMesh(gf), _options(options)
      {
      }
      void run();
      void finish(); // write the result back and report

    private:
      const Options _options;
      std::deque<int> _cellQueue, _vertexQueue;
      std::vector<char> _cellQueued, _vertexQueued;
      std::unordered_set<std::uint64_t> _tried; // cavities seen, see fingerprint()
      // the states of the cavities rewritten in this round, how many times
      // (see state())
      std::unordered_map<std::uint64_t, int> _rewritten;
      std::size_t _vertices0 = 0; // those made after are known by their position
      bool _final = false; // terminal phase: quads may be split
      std::size_t _patches = 0, _patchTries = 0;
      std::size_t _rewrites = 0, _splits = 0, _moves = 0, _cells0 = 0, _tri0 = 0;
      double _typical = 0.; // kGrowth times the median edge before, see shortEnough()
      double limit(const Cavity &cavity) const { return std::max(cavity.longest, _typical); }
      std::size_t _attempts = 0, _attemptBudget = 0; // of cavity rewrites

      double energyOf(const std::vector<int> &cells, const SVector3 &nref,
                      bool *valid = nullptr);
      double angleAround(int w) const;
      bool touchesTriangle(int w) const;

      // -- nodal smoothing -------------------------------------------------
      bool winslowProposal(int w, SVector3 &normal, SVector3 &proposal);
      bool smoothVertex(int w);

      // -- cavity rewrites -------------------------------------------------
      bool describe(const std::vector<int> &cells, Cavity &cavity,
                    std::size_t maxLoop = kMaxLoop);
      void partitions(const Cavity &cavity, int maxTriangles,
                      std::vector<Candidate> &out) const;
      void stars(const Cavity &cavity, std::vector<Candidate> &out) const;
      void rows(const Cavity &cavity, std::vector<Candidate> &out) const;
      double energyOf(const Cavity &cavity, const Candidate &candidate,
                      const Points &Q, int *triangles) const;
      bool placeInterior(Cavity &cavity, const Candidate &candidate,
                         SVector3 *points, double (*uv)[2]);
      bool commit(Cavity &cavity, const Candidate &candidate,
                  const SVector3 *points, double (*uv)[2]);
      bool tryCavity(const std::vector<int> &cells);
      bool regular(const Cell &cell) const;
      bool needsSplit(const Cell &c) const;
      bool splitQuad(int c);
      std::vector<int> pathToTriangle(int c, int depth) const;
      bool attempt(int c);

      // -- patches (qoPatch.h) ---------------------------------------------
      std::uint64_t fingerprint(const Cavity &cavity) const;
      std::uint64_t state(const Cavity &cavity) const;
      bool tryPatch(const Patch &patch);
      std::size_t patchPass();
      bool retriangulateBare();

      // -- scheduler -------------------------------------------------------
      void pushCell(int c)
      {
        if(c >= 0 && !_cellQueued[c]) _cellQueued[c] = 1, _cellQueue.push_back(c);
      }
      void pushVertex(int w)
      {
        if(!_v[w].fixed && !_vertexQueued[w])
          _vertexQueued[w] = 1, _vertexQueue.push_back(w);
      }
      void growQueues()
      {
        _cellQueued.resize(_he.cells.size(), 0);
        _vertexQueued.resize(_v.size(), 0);
      }
      // Queue the cells created by a rewrite, and their neighbors.
      void pushAround(const std::vector<int> &created)
      {
        growQueues();
        for(int c : created) {
          pushCell(c);
          for(int i = 0; i < _he.cells[c].n; ++i) pushCell(_he.across(c, i));
        }
      }
      // Invalid cells first (Kinney: chevrons and bowties before the rest).
      void pushAllCells()
      {
        for(int pass = 0; pass < 2; ++pass)
          for(std::size_t c = 0; c < _he.cells.size(); ++c)
            if(_he.cells[c].alive &&
               (selfQuality(_he.cells[c]) <= kMinQuality) == (pass == 0))
              pushCell(int(c));
      }
      void smoothQueued();
      void rounds(int maximum);
      void smoothAll();
    };

    // ------------------------------------------------------------------------
    // Energy of existing cells
    // ------------------------------------------------------------------------

    // Sum of cell costs; valid is false if one cell is not valid.
    double FaceOptimizer::energyOf(const std::vector<int> &cells,
                                   const SVector3 &nref, bool *valid)
    {
      double energy = 0.;
      if(valid) *valid = true;
      for(int id : cells) {
        const Cell &c = _he.cells[id];
        const Corners p = pointsOf(c);
        const double q = quality(p.data(), c.n, nref);
        energy += cost(align(c) > kMinCadAlignment ? q : -1., c.n, p.data());
        if(valid && !(q > kMinQuality)) *valid = false;
      }
      return energy;
    }

    // Sum of the corner angles of the cells around w, in degrees.
    double FaceOptimizer::angleAround(int w) const
    {
      double theta = 0.;
      for(int id : _he.star[w]) {
        const Cell &c = _he.cells[id];
        const Corners p = pointsOf(c);
        for(int i = 0; i < c.n; ++i)
          if(c.v[i] == w) theta += cornerAngle(p.data(), c.n, i);
      }
      return theta;
    }

    bool FaceOptimizer::touchesTriangle(int w) const
    {
      for(int id : _he.star[w])
        if(_he.cells[id].n == 3) return true;
      return false;
    }

    // ------------------------------------------------------------------------
    // Nodal smoothing
    // ------------------------------------------------------------------------

    // Winslow in the tangent plane of the star of w: w is the only unknown, the
    // other vertices of the star are fixed. Returns the new position of w (not
    // yet on the CAD) and the mean normal of the star.
    bool FaceOptimizer::winslowProposal(int w, SVector3 &normal,
                                        SVector3 &proposal)
    {
      const std::vector<int> &star = _he.star[w];
      normal = SVector3(0., 0., 0.);
      for(int c : star)
        normal += areaNormal(pointsOf(_he.cells[c]).data(), _he.cells[c].n);
      if(!(normal.norm() > 0.)) return false;
      normal.normalize();
      const SVector3 axis =
        std::abs(normal.x()) < 0.6 ? SVector3(1, 0, 0) : SVector3(0, 1, 0);
      SVector3 t1 = axis - normal * dot(axis, normal);
      t1.normalize();
      const SVector3 t2 = crossprod(normal, t1); // (t1, t2, normal) is direct

      // Local chart: coordinates in the tangent plane, orientation +1.
      std::unordered_map<int, std::size_t> local;
      std::vector<std::array<double, 2> > uv;
      std::vector<bool> fixed;
      std::vector<std::array<std::size_t, 3> > tris;
      std::vector<std::array<std::size_t, 4> > quads;
      const SVector3 origin = _v[w].p;
      auto localId = [&](int v) {
        auto it = local.find(v);
        if(it != local.end()) return it->second;
        const SVector3 d = _v[v].p - origin;
        local.emplace(v, uv.size());
        uv.push_back({{dot(d, t1), dot(d, t2)}});
        fixed.push_back(v != w);
        return uv.size() - 1;
      };
      for(int c : star) {
        const Cell &cell = _he.cells[c];
        if(cell.n == 3)
          tris.push_back({{localId(cell.v[0]), localId(cell.v[1]),
                           localId(cell.v[2])}});
        else
          quads.push_back({{localId(cell.v[0]), localId(cell.v[1]),
                            localId(cell.v[2]), localId(cell.v[3])}});
      }
      // One unknown vertex: a few iterations from the current position suffice.
      QuadOpt::SmallCavityWinslowOptions options;
      options.maxInnerIterations = 25;
      options.maxOuterIterations = 2;
      options.maxLineSearchSteps = 20;
      // (a degenerate star is refused by an exception: no move then)
      try {
        const auto result = QuadOpt::optimizeLocalSurfacePatchWinslow(
          uv, fixed, tris, quads, 1., options);
        if(!result.success) return false;
      } catch(const std::exception &) {
        return false;
      }
      const std::size_t k = local[w];
      proposal = origin + t1 * uv[k][0] + t2 * uv[k][1];
      return true;
    }

    // Move w to the Winslow position projected on the CAD, if the energy of its
    // star decreases, its cells stay valid and it does not leave the CAD.
    bool FaceOptimizer::smoothVertex(int w)
    {
      if(_v[w].fixed || _he.star[w].empty() || !ensureUV(w)) return false;
      const std::vector<int> star = _he.star[w];
      SVector3 normal, proposal, projected;
      double uv[2];
      if(!winslowProposal(w, normal, proposal) ||
         !project(proposal, _v[w].uv, projected, uv))
        return false;

      std::vector<Cell> cells;
      for(int c : star) cells.push_back(_he.cells[c]);
      const double before = energyOf(star, normal);
      const Vert saved = _v[w];
      _v[w].p = projected;
      _v[w].uv[0] = uv[0], _v[w].uv[1] = uv[1];
      _v[w].hasN = false;
      bool valid;
      const double after = energyOf(star, normal, &valid);
      if(valid && after < before - kSmoothGain) {
        // Projections on the CAD are costly: only measured for improving moves.
        const Vert moved = _v[w];
        const double deviationAfter = maxDeviation(cells);
        _v[w] = saved;
        if(deviationAfter <= std::max(maxDeviation(cells), kCadTolerance)) {
          _v[w] = moved;
          return true;
        }
        return false;
      }
      _v[w] = saved;
      return false;
    }

    // ------------------------------------------------------------------------
    // Cavity rewrites
    // ------------------------------------------------------------------------

    // Collect everything about a set of cells that candidates are judged on.
    // False if the set is not a small disk, or cannot be re-meshed freely.
    bool FaceOptimizer::describe(const std::vector<int> &cells, Cavity &cavity,
                                 std::size_t maxLoop)
    {
      cavity.cells = cells;
      if(!_he.loop(cells, cavity.loop) || cavity.size() < 3 ||
         cavity.size() > int(maxLoop))
        return false;
      auto indexOf = [](const std::vector<int> &v, int x) {
        return int(std::find(v.begin(), v.end(), x) - v.begin());
      };
      auto inCavity = [&](int c) { return indexOf(cells, c) < int(cells.size()); };
      cavity.count.assign(cavity.size(), 0);
      for(int id : cells) {
        const Cell &c = _he.cells[id];
        cavity.triangles += c.n == 3;
        for(int i = 0; i < c.n; ++i) {
          const int w = c.v[i], k = indexOf(cavity.loop, w);
          cavity.longest = std::max(
            cavity.longest, (_v[_he.next(c, i)].p - _v[w].p).norm() * (1. + 1.e-12));
          if(k < cavity.size())
            ++cavity.count[k];
          else if(indexOf(cavity.inner, w) == int(cavity.inner.size())) {
            if(_v[w].fixed) return false;
            cavity.inner.push_back(w);
          }
          // An edge of an embedded curve must not disappear.
          if(_protected.count(edgeKey(w, _he.next(c, i))) &&
             inCavity(_he.across(id, i)))
            return false;
        }
      }
      for(int k = 0; k < cavity.size(); ++k) {
        const int w = cavity.loop[k];
        cavity.P.push_back(_v[w].p);
        cavity.theta.push_back(angleAround(w));
        char outside = 0;
        for(int id : _he.star[w])
          if(_he.cells[id].n == 3 && !inCavity(id)) outside = 1;
        cavity.triangle.push_back(outside);
        cavity.border.push_back(
          _he.cellAt(cavity.loop[(k + 1) % cavity.size()], w) < 0);
      }
      cavity.normal = meanNormal(cavity.P.data(), cavity.size());
      if(!(cavity.normal.norm() > 0.)) return false;
      SVector3 mean(0., 0., 0.);
      for(int w : cavity.loop) {
        cavity.N.push_back(normalOf(w, cavity.normal));
        mean += cavity.N.back() * (1. / cavity.size());
      }
      const SVector3 inner =
        mean.norm() > 0. ? mean * (1. / mean.norm()) : cavity.normal;
      for(int k = 0; k < kMaxInterior; ++k) cavity.N.push_back(inner);

      cavity.energy = energyOf(cells, cavity.normal);
      for(int k = 0; k < cavity.size(); ++k)
        if(!touchesTriangle(cavity.loop[k]))
          cavity.energy += valenceCost(int(_he.star[cavity.loop[k]].size()),
                                       cavity.theta[k]);
      for(int w : cavity.inner)
        if(!touchesTriangle(w))
          cavity.energy += valenceCost(int(_he.star[w].size()), angleAround(w));
      return true;
    }

    // All ways to split the loop polygon into triangles and quads by
    // non-crossing diagonals. Pieces are costed on their own; every cost is
    // non-negative, so a partial sum above the current energy is cut off.
    void FaceOptimizer::partitions(const Cavity &cavity, int maxTriangles,
                                   std::vector<Candidate> &out) const
    {
      using Interval = std::pair<int, int>; // sub-polygon i..j, closed by (j,i)
      const Points &P = cavity.P;
      const double bound = cavity.energy - kGain;
      auto pieceCost = [&](int a, int b, int c, int d) {
        const SVector3 p[4] = {P[a], P[b], P[c], d < 0 ? SVector3() : P[d]};
        const int n = d < 0 ? 3 : 4;
        const double q = quality(p, n, cavity.normal);
        const SVector3 nv[4] = {cavity.N[a], cavity.N[b], cavity.N[c],
                                d < 0 ? SVector3() : cavity.N[d]};
        return acceptable(q, p, n, _options.maximumWarping) &&
                       alignment(p, nv, n) > kMinCadAlignment &&
                       shortEnough(p, n, limit(cavity))
                 ? cost(q, n, p)
                 : std::numeric_limits<double>::infinity();
      };
      std::function<void(std::vector<Interval>, Pieces &, double, int)>
        split = [&](std::vector<Interval> todo, Pieces &current,
                    double energy, int triangles) {
          if(out.size() >= kMaxCandidates) return;
          while(!todo.empty() && todo.back().second - todo.back().first < 2)
            todo.pop_back();
          if(todo.empty()) {
            out.emplace_back();
            out.back().pieces = current;
            return;
          }
          const int i = todo.back().first, j = todo.back().second;
          todo.pop_back();
          // The piece on edge (i,j) is a triangle (i,k,j) or a quad (i,k,l,j).
          for(int k = i + 1; k < j && triangles < maxTriangles; ++k) {
            const double e = energy + pieceCost(i, k, j, -1);
            if(!(e < bound)) continue;
            auto rest = todo;
            rest.push_back({i, k});
            rest.push_back({k, j});
            current.push_back({3, {{i, k, j, -1}}});
            split(rest, current, e, triangles + 1);
            current.pop_back();
          }
          for(int k = i + 1; k < j; ++k)
            for(int l = k + 1; l < j; ++l) {
              const double e = energy + pieceCost(i, k, l, j);
              if(!(e < bound)) continue;
              auto rest = todo;
              rest.push_back({i, k});
              rest.push_back({k, l});
              rest.push_back({l, j});
              current.push_back({4, {{i, k, l, j}}});
              split(rest, current, e, triangles);
              current.pop_back();
            }
        };
      Pieces current;
      split({{0, cavity.size() - 1}}, current, 0., 0);
    }

    // One new interior point joined to a subset S of the loop, with gaps of 1
    // (triangle) or 2 (quad) between consecutive members of S; or two adjacent
    // interior points, each joined to every second vertex of an arc, all quads.
    void FaceOptimizer::stars(const Cavity &cavity,
                              std::vector<Candidate> &out) const
    {
      const int m = cavity.size();
      std::vector<int> S;
      std::function<void(int)> grow = [&](int last) {
        if(out.size() >= kMaxCandidates) return;
        if(S.size() >= 3 && m - last + S.front() <= 2) {
          Candidate candidate;
          candidate.interior = 1;
          SVector3 center(0., 0., 0.);
          for(std::size_t a = 0; a < S.size(); ++a) {
            const int s = S[a], t = S[(a + 1) % S.size()];
            if((t - s + m) % m == 1)
              candidate.pieces.push_back({3, {{m, s, t, -1}}});
            else
              candidate.pieces.push_back({4, {{m, s, (s + 1) % m, t}}});
            center += cavity.P[s] * (1. / S.size());
          }
          candidate.center[0] = center;
          out.push_back(candidate);
        }
        for(int gap = 1; gap <= 2 && last + gap < m; ++gap) {
          S.push_back(last + gap);
          grow(last + gap);
          S.pop_back();
        }
      };
      for(int first = 0; first <= 1; ++first) { // the smallest member is 0 or 1
        S.assign(1, first);
        grow(first);
      }
      // Arc 1 is a..b, arc 2 is b+1..a-1+m; two quads join the new points. Only
      // useful to remove triangles around a large cavity.
      for(int a = 0; a < m && m % 2 == 0 && m >= 6 && cavity.triangles > 0; ++a)
        for(int b = a + 2; b + 3 <= a + m - 1 && out.size() < kMaxCandidates;
            b += 2) {
          Candidate candidate;
          candidate.interior = 2;
          for(int k = 0; k < 2; ++k) {
            const int first = k ? b + 1 : a, last = k ? a - 1 + m : b;
            for(int s = first; s < last; s += 2)
              candidate.pieces.push_back(
                {4, {{m + k, s % m, (s + 1) % m, (s + 2) % m}}});
            candidate.center[k] = (cavity.P[first % m] + cavity.P[last % m]) * 0.5;
          }
          candidate.pieces.push_back({4, {{m, b % m, (b + 1) % m, m + 1}}});
          candidate.pieces.push_back(
            {4, {{m + 1, (a + m - 1) % m, a % m, m}}});
          relax(candidate, cavity.P);
          out.push_back(candidate);
        }
    }

    // A row of quads along a run of boundary edges of the face, when a vertex
    // inside the run has fewer cells than its angle asks for: the quad with two
    // edges on the boundary, which Kinney replaces by a transition (CleanUp,
    // Fig. 13). A new point faces every vertex inside the run, and what is left
    // of the cavity, a polygon with two vertices less, is cut into quads in
    // every way.
    void FaceOptimizer::rows(const Cavity &cavity,
                             std::vector<Candidate> &out) const
    {
      const int m = cavity.size();
      for(int first = 0; first < m; ++first) {
        if(!cavity.border[first] || cavity.border[(first + m - 1) % m]) continue;
        int length = 1; // edges of the run starting at `first`
        while(length < m && cavity.border[(first + length) % m]) ++length;
        if(length < 2 || length > kMaxInterior + 1 || m < length + 3 || m < 6)
          continue;
        auto at = [&](int k) { return (first + k + m) % m; };
        bool lacking = false;
        for(int k = 1; k < length; ++k)
          lacking = lacking ||
                    cavity.count[at(k)] < std::lround(cavity.theta[at(k)] / 90.);
        if(!lacking) continue;

        Candidate row;
        row.interior = length - 1;
        for(int k = 1; k < length; ++k) // new point k - 1 faces vertex k
          row.center[k - 1] =
            cavity.P[at(k)] +
            crossprod(cavity.normal, cavity.P[at(k + 1)] - cavity.P[at(k - 1)]) * 0.35;
        for(int k = 0; k < length; ++k)
          row.pieces.push_back(
            {4,
             {{at(k), at(k + 1), k == length - 1 ? at(length + 1) : m + k,
               k == 0 ? at(-1) : m + k - 1}}});
        std::vector<int> rest = {at(-1)}; // the polygon left above the row
        for(int k = 1; k < length; ++k) rest.push_back(m + k - 1);
        for(int i = at(length + 1); i != at(-1); i = (i + 1) % m) rest.push_back(i);

        using Interval = std::pair<int, int>; // sub-polygon i..j of `rest`
        std::function<void(std::vector<Interval>)> cut =
          [&](std::vector<Interval> todo) {
            if(out.size() >= kMaxCandidates) return;
            while(!todo.empty() && todo.back().second - todo.back().first < 2)
              todo.pop_back();
            if(todo.empty()) {
              out.push_back(row);
              relax(out.back(), cavity.P);
              return;
            }
            const int i = todo.back().first, j = todo.back().second;
            todo.pop_back();
            // The quad (i,k,l,j) on edge (i,j) leaves three polygons with an
            // even number of vertices, or edges.
            for(int k = i + 1; k < j; k += 2)
              for(int l = k + 1; l < j; l += 2) {
                if((j - l) % 2 == 0) continue;
                auto next = todo;
                next.push_back({i, k});
                next.push_back({k, l});
                next.push_back({l, j});
                row.pieces.push_back({4, {{rest[i], rest[k], rest[l], rest[j]}}});
                cut(next);
                row.pieces.pop_back();
              }
          };
        cut({{0, int(rest.size()) - 1}});
      }
    }

    // Energy of the cavity after the candidate; Q = loop positions followed by
    // the interior points. Infinite if a cell is invalid.
    double FaceOptimizer::energyOf(const Cavity &cavity,
                                   const Candidate &candidate, const Points &Q,
                                   int *triangles) const
    {
      const int m = cavity.size();
      int count[kMaxLoop + kMaxInterior] = {};
      char hasTriangle[kMaxLoop + kMaxInterior] = {};
      double energy = 0., theta[kMaxInterior] = {}; // angles at the interior points
      const double bound = cavity.energy - kGain; // every term is non-negative
      *triangles = 0;
      for(const Piece &piece : candidate.pieces) {
        SVector3 p[4];
        for(int i = 0; i < piece.n; ++i) {
          p[i] = Q[piece.v[i]];
          ++count[piece.v[i]];
          if(piece.n == 3) hasTriangle[piece.v[i]] = 1;
        }
        for(int i = 0; i < piece.n; ++i)
          if(piece.v[i] >= m)
            theta[piece.v[i] - m] += cornerAngle(p, piece.n, i);
        const double q = quality(p, piece.n, cavity.normal);
        SVector3 nv[4];
        for(int i = 0; i < piece.n; ++i) nv[i] = cavity.N[piece.v[i]];
        if(!acceptable(q, p, piece.n, _options.maximumWarping) ||
           alignment(p, nv, piece.n) <= kMinCadAlignment ||
           !shortEnough(p, piece.n, limit(cavity)))
          return std::numeric_limits<double>::infinity();
        energy += cost(q, piece.n, p);
        *triangles += piece.n == 3;
        if(!(energy < bound)) return std::numeric_limits<double>::infinity();
      }
      for(int i = 0; i < m; ++i)
        if(!cavity.triangle[i] && !hasTriangle[i])
          energy += valenceCost(
            int(_he.star[cavity.loop[i]].size()) - cavity.count[i] + count[i],
            cavity.theta[i]);
      for(int k = 0; k < candidate.interior; ++k)
        if(!hasTriangle[m + k]) energy += valenceCost(count[m + k], theta[k]);
      return energy;
    }

    // Put the interior points on the CAD, and check that the candidate still
    // improves the energy there.
    bool FaceOptimizer::placeInterior(Cavity &cavity, const Candidate &candidate,
                                      SVector3 *points, double (*uv)[2])
    {
      double guess[2] = {0., 0.};
      int known = 0;
      for(int w : cavity.loop)
        if(!_v[w].fixed && ensureUV(w)) {
          guess[0] += _v[w].uv[0], guess[1] += _v[w].uv[1], ++known;
        }
      if(!known) return false;
      guess[0] /= known, guess[1] /= known;
      Points Q = cavity.P;
      for(int k = 0; k < candidate.interior; ++k) {
        if(!project(candidate.center[k], guess, points[k], uv[k])) return false;
        Q.push_back(points[k]);
        // Judge the candidate with the true CAD normal of the new point.
        SVector3 n = surfaceNormal(uv[k]);
        if(n.norm() > 0.) cavity.N[cavity.size() + k] = n * (1. / n.norm());
      }
      int triangles;
      return energyOf(cavity, candidate, Q, &triangles) < cavity.energy - kGain;
    }

    // Replace the cavity by the candidate, unless it cuts the CAD more than the
    // cells it replaces.
    bool FaceOptimizer::commit(Cavity &cavity, const Candidate &candidate,
                               const SVector3 *points, double (*uv)[2])
    {
      const int m = cavity.size();
      std::vector<int> ids = cavity.loop;
      ids.resize(m + kMaxInterior, -1);
      for(int k = 0; k < candidate.interior; ++k)
        ids[m + k] = addVertex(points[k], uv[k]);
      std::vector<Cell> fresh;
      for(const Piece &piece : candidate.pieces) {
        Cell cell;
        cell.n = piece.n;
        for(int i = 0; i < piece.n; ++i) cell.v[i] = ids[piece.v[i]];
        fresh.push_back(cell);
      }
      if(cavity.deviation < 0.) {
        std::vector<Cell> old;
        for(int c : cavity.cells) old.push_back(_he.cells[c]);
        cavity.deviation = maxDeviation(old);
      }
      std::vector<int> created;
      if(maxDeviation(fresh) <= cavity.deviation + kCadSlack &&
         _he.replace(cavity.cells, fresh, created)) {
        pushAround(created);
        for(int w : cavity.loop) pushVertex(w);
        for(int k = 0; k < candidate.interior; ++k) pushVertex(ids[m + k]);
        return true;
      }
      for(int k = 0; k < candidate.interior; ++k) { // undo the new vertices
        _v.pop_back();
        _he.star.pop_back();
      }
      return false;
    }

    // Best improving candidate for a set of cells: rank by energy, then try the
    // first few (the interior point is only placed on the CAD for those).
    bool FaceOptimizer::tryCavity(const std::vector<int> &cells)
    {
      Cavity cavity;
      if(!describe(cells, cavity)) return false;
      if(!_tried.insert(fingerprint(cavity)).second) return false;
      std::vector<Candidate> candidates;
      partitions(cavity, cavity.triangles, candidates); // never add triangles
      stars(cavity, candidates);
      rows(cavity, candidates);

      std::vector<std::pair<double, int> > ranked;
      Points Q = cavity.P;
      Q.resize(cavity.size() + kMaxInterior);
      for(std::size_t k = 0; k < candidates.size(); ++k) {
        for(int j = 0; j < candidates[k].interior; ++j)
          Q[cavity.size() + j] = candidates[k].center[j];
        int triangles;
        const double e = energyOf(cavity, candidates[k], Q, &triangles);
        if(e < cavity.energy - kGain && triangles <= cavity.triangles)
          ranked.push_back({e, int(k)});
      }
      std::sort(ranked.begin(), ranked.end());
      std::uint64_t now = 0; // the state of the cavity, see state()
      for(std::size_t r = 0; r < ranked.size() && r < 4; ++r) {
        const Candidate &candidate = candidates[ranked[r].second];
        SVector3 points[kMaxInterior];
        for(int j = 0; j < kMaxInterior; ++j) points[j] = candidate.center[j];
        double uv[kMaxInterior][2] = {};
        if(candidate.interior && !placeInterior(cavity, candidate, points, uv))
          continue;
        // a cavity found again in a state it was rewritten from kCycle times
        // in this round is in a cycle that _tried does not see (see state()):
        // it is left as it is
        if(!now) {
          now = state(cavity);
          const auto seen = _rewritten.find(now);
          if(seen != _rewritten.end() && seen->second >= kCycle) return false;
        }
        if(commit(cavity, candidate, points, uv)) {
          ++_rewrites;
          ++_rewritten[now];
          return true;
        }
      }
      return false;
    }

    // Cells from triangle c to the nearest other triangle through edge
    // neighbors, at most `depth` steps away (empty if there is none).
    std::vector<int> FaceOptimizer::pathToTriangle(int c, int depth) const
    {
      std::vector<int> order = {c}, parent = {-1}, level = {0};
      for(std::size_t h = 0; h < order.size() && level[h] < depth; ++h)
        for(int i = 0; i < _he.cells[order[h]].n; ++i) {
          const int d = _he.across(order[h], i);
          if(d < 0 || std::find(order.begin(), order.end(), d) != order.end())
            continue;
          order.push_back(d), parent.push_back(int(h)), level.push_back(level[h] + 1);
          if(_he.cells[d].n != 3) continue;
          std::vector<int> path;
          for(int k = int(order.size()) - 1; k >= 0; k = parent[k])
            path.push_back(order[k]);
          return path;
        }
      return {};
    }

    // Cavities seeded by cell c, from the smallest to the largest.
    // Is the neighbourhood of a quad regular: quads only, well shaped, four
    // around each of its vertices, none on a curve? No rewrite can improve it.
    bool FaceOptimizer::regular(const Cell &cell) const
    {
      if(cell.n != 4) return false;
      for(int i = 0; i < 4; ++i) {
        const int w = cell.v[i];
        if(_v[w].fixed || _he.star[w].size() != 4) return false;
        for(int d : _he.star[w])
          if(_he.cells[d].n != 4 ||
             !(selfQuality(_he.cells[d]) > kRegularQuality))
            return false;
      }
      return true;
    }

    bool FaceOptimizer::attempt(int c)
    {
      const Cell cell = _he.cells[c];
      // (most of the cells: the cavities below are not even built)
      if(regular(cell)) return false;
      auto unite = [&](int a, int b) { // union of the stars of two vertices
        std::vector<int> both = _he.star[a];
        for(int d : _he.star[b])
          if(std::find(both.begin(), both.end(), d) == both.end())
            both.push_back(d);
        return both;
      };
      for(int i = 0; i < cell.n; ++i) { // the cell and one neighbor
        const int d = _he.across(c, i);
        if(d >= 0 && tryCavity({c, d})) return true;
      }
      if(cell.n == 3) { // the triangle and its neighbors
        std::vector<int> ring = {c};
        for(int i = 0; i < 3; ++i) {
          const int d = _he.across(c, i);
          if(d >= 0 && std::find(ring.begin(), ring.end(), d) == ring.end())
            ring.push_back(d);
        }
        if(ring.size() > 2 && tryCavity(ring)) return true;
        // The strip of cells to the nearest other triangle: re-meshing it moves
        // a triangle through the quads, as a chain of TQ -> QT swaps would.
        const std::vector<int> path = pathToTriangle(c, 4);
        if(path.size() > 2 && tryCavity(path)) return true;
      }
      for(int i = 0; i < cell.n; ++i) // star of a vertex, boundary ones included
        if(tryCavity(_he.star[cell.v[i]])) return true;
      for(int i = 0; i < cell.n; ++i) { // stars of both ends of an edge
        const int a = cell.v[i], b = _he.next(cell, i);
        if(_v[a].fixed || _v[b].fixed) continue;
        const std::vector<int> both = unite(a, b);
        if(both.size() <= 8 && tryCavity(both)) return true;
      }
      if(cell.n == 4) // stars of two opposite corners: diagonal collapse
        for(int d = 0; d < 2; ++d) {
          const std::vector<int> both = unite(cell.v[d], cell.v[d + 2]);
          if(both.size() <= 8 && tryCavity(both)) return true;
        }
      return _final && !_options.quadsOnly && cell.n == 4 && needsSplit(cell) &&
             splitQuad(c);
    }

    // A quad is split if it is invalid, nearly flat at a corner (Kinney: angles
    // above 160 degrees must go) or too warped.
    bool FaceOptimizer::needsSplit(const Cell &c) const
    {
      const Corners p = pointsOf(c);
      return selfQuality(c) < kFlatQuality || warping(p.data()) > _options.maximumWarping;
    }

    // Replace a quad by two triangles along the diagonal that stays closest to
    // the CAD, among the diagonals giving two valid triangles.
    bool FaceOptimizer::splitQuad(int id)
    {
      const Cell quad = _he.cells[id];
      const Corners p = pointsOf(quad);
      const SVector3 normal = meanNormal(p.data(), 4);
      const double limit = deviation(quad) + kCadSlack;
      // The triangles must be better than the quad, but not necessarily good:
      // validity first.
      const double minQuality =
        std::max(kMinQuality, std::min(kMinSplitQuality, selfQuality(quad)));
      std::vector<Cell> best;
      double bestChord = 0.;
      for(int d = 0; d < 2; ++d) {
        std::vector<Cell> pair(2);
        pair[0].n = pair[1].n = 3;
        for(int k = 0; k < 3; ++k) pair[0].v[k] = quad.v[(d + k) % 4];
        pair[1].v = {{quad.v[d], quad.v[(d + 2) % 4], quad.v[(d + 3) % 4], -1}};
        bool valid = true;
        for(const Cell &t : pair)
          valid = valid &&
                  quality(pointsOf(t).data(), 3, normal) > minQuality &&
                  align(t) > kMinCadAlignment;
        if(!valid || maxDeviation(pair) > limit) continue;
        // The new edge is the diagonal: keep the one closest to the CAD.
        const SVector3 mid = (p[d] + p[d + 2]) * 0.5;
        SVector3 q;
        double uv[2];
        const double chord =
          project(mid, _v[quad.v[d]].uv, q, uv)
            ? (q - mid).norm() / (p[d + 2] - p[d]).norm()
            : 1.e9;
        if(best.empty() || chord < bestChord) best = pair, bestChord = chord;
      }
      std::vector<int> created;
      if(best.empty() || !_he.replace({id}, best, created)) return false;
      pushAround(created);
      ++_splits;
      return true;
    }

    // ------------------------------------------------------------------------
    // Scheduler
    // ------------------------------------------------------------------------

    // Smooth the queued vertices; a move queues its neighbors and cells.
    void FaceOptimizer::smoothQueued()
    {
      std::size_t budget = 20 * _v.size() + 1000;
      while(!_vertexQueue.empty() && budget--) {
        const int w = _vertexQueue.front();
        _vertexQueue.pop_front();
        _vertexQueued[w] = 0;
        if(!smoothVertex(w)) continue;
        ++_moves;
        for(int c : _he.star[w]) {
          pushCell(c);
          for(int i = 0; i < _he.cells[c].n; ++i) pushVertex(_he.cells[c].v[i]);
        }
      }
      for(int w : _vertexQueue) _vertexQueued[w] = 0;
      _vertexQueue.clear();
    }

    // Alternate rewrites and queued smoothing until nothing changes.
    void FaceOptimizer::rounds(int maximum)
    {
      for(int round = 0; round < maximum; ++round) {
        std::size_t changed = 0;
        _rewritten.clear();
        for(; !_cellQueue.empty(); _cellQueue.pop_front()) {
          const int c = _cellQueue.front();
          _cellQueued[c] = 0;
          // the energy of a cavity is local: its decrease does not bound the
          // number of rewrites; the cycles are cut (see state()), a budget
          // bounds the rest
          if(_he.cells[c].alive && _attempts++ < _attemptBudget && attempt(c))
            ++changed;
        }
        smoothQueued();
        if(!changed && _cellQueue.empty()) break;
      }
    }

    // Smooth every vertex, until nothing moves.
    void FaceOptimizer::smoothAll()
    {
      for(int w = 0; w < int(_v.size()); ++w) pushVertex(w);
      smoothQueued();
    }

    void FaceOptimizer::run()
    {
      growQueues();
      std::vector<double> lengths;
      for(const Cell &c : _he.cells) {
        _cells0 += c.alive;
        _tri0 += c.alive && c.n == 3;
        for(int i = 0; c.alive && i < c.n; ++i)
          lengths.push_back((_v[c.v[(i + 1) % c.n]].p - _v[c.v[i]].p).norm());
      }
      if(!lengths.empty()) {
        std::nth_element(lengths.begin(), lengths.begin() + lengths.size() / 2, lengths.end());
        _typical = kGrowth * lengths[lengths.size() / 2];
      }
      _attemptBudget = 200 * _cells0 + 10000;
      _vertices0 = _v.size();
      if(!_options.quadsOnly) retriangulateBare();
      smoothAll();
      pushAllCells();
      rounds(50);
      for(int pass = 0; _options.maximumPatchCells && pass < 3; ++pass) {
        if(!patchPass()) break;
        rounds(50);
      }
      // Terminal phase: Winslow sweeps, then the quads that must be split.
      smoothAll();
      _final = true;
      pushAllCells();
      rounds(10);
    }

    // ------------------------------------------------------------------------
    // Patches
    // ------------------------------------------------------------------------

    std::uint64_t mix(std::uint64_t h, std::uint64_t x)
    {
      h ^= x + 0x9e3779b97f4a7c15ull + (h << 6) + (h >> 2);
      h *= 0xff51afd7ed558ccdull;
      return h ^ (h >> 33);
    }

    // Everything the outcome of a rewrite depends on: the cells with the exact
    // position of their vertices, and what the energy reads around the loop. The
    // cells are combined by a sum, so that their order does not matter. A cavity
    // seen again in the same state would fail again (a success changes the
    // state): it is not tried twice.
    std::uint64_t FaceOptimizer::fingerprint(const Cavity &cavity) const
    {
      auto bits = [](double x) {
        std::uint64_t b;
        std::memcpy(&b, &x, sizeof b);
        return b;
      };
      std::uint64_t sum = 0;
      for(int id : cavity.cells) {
        std::uint64_t h = 0;
        const Cell &c = _he.cells[id];
        int first = 0;
        for(int i = 1; i < c.n; ++i)
          if(c.v[i] < c.v[first]) first = i;
        for(int i = 0; i < c.n; ++i) {
          const int w = c.v[(first + i) % c.n];
          h = mix(mix(mix(mix(h, w), bits(_v[w].p.x())), bits(_v[w].p.y())),
                  bits(_v[w].p.z()));
        }
        sum += h;
      }
      std::uint64_t h = sum;
      for(int k = 0; k < cavity.size(); ++k)
        h = mix(mix(mix(h, _he.star[cavity.loop[k]].size()),
                    bits(cavity.theta[k])),
                cavity.triangle[k]);
      return h;
    }

    // The state of a cavity for its rewrites (see tryCavity): what fingerprint()
    // reads, but whatever the vertex its loop starts at, with the angle around
    // each vertex of the loop summed in increasing order of its corners, and
    // with the vertices made by the optimizer known by their position only.
    // The energy of a cavity is measured against the mean normal of its loop:
    // two cavities that overlap can each find a cell of the other one invalid,
    // or worse than the cells that replace it, and rewrite each other again and
    // again, back to the same cells at the same places. Their loops then start
    // at another vertex from one time to the next, the angles around their
    // vertices are summed in another order of the cells (a last bit apart), a
    // vertex made again has another index: fingerprint() sees a new cavity
    // every time, and _tried lets the cycle run up to the budget. (The face 1
    // of a part, 8 510 cells, its vertices moved by 1 % of the edges: 492 983
    // rewrites, 490 000 of them in one round of the terminal phase; 489 975
    // from a state already rewritten in the same round, one state 104 997
    // times. In the faces that converge, a cavity is rewritten from the same
    // state at most 3 times in a round.)
    std::uint64_t FaceOptimizer::state(const Cavity &cavity) const
    {
      auto bits = [](double x) {
        std::uint64_t b;
        std::memcpy(&b, &x, sizeof b);
        return b;
      };
      auto vertex = [&](int w) {
        const SVector3 &p = _v[w].p;
        const std::uint64_t h =
          std::size_t(w) < _vertices0 ? mix(1, std::uint64_t(w)) : 2;
        return mix(mix(mix(h, bits(p.x())), bits(p.y())), bits(p.z()));
      };
      // (sums: whatever the order of the cells and of the loop)
      std::uint64_t sum = 0;
      for(int id : cavity.cells) {
        const Cell &c = _he.cells[id];
        std::uint64_t v[4];
        int first = 0;
        for(int i = 0; i < c.n; ++i) {
          v[i] = vertex(c.v[i]);
          if(v[i] < v[first]) first = i;
        }
        std::uint64_t h = std::uint64_t(c.n);
        for(int i = 0; i < c.n; ++i) h = mix(h, v[(first + i) % c.n]);
        sum += h;
      }
      std::vector<double> angles;
      for(int k = 0; k < cavity.size(); ++k) {
        const int w = cavity.loop[k];
        // the angle around it summed in increasing order of its corners
        angles.clear();
        for(int id : _he.star[w]) {
          const Cell &c = _he.cells[id];
          const Corners p = pointsOf(c);
          for(int i = 0; i < c.n; ++i)
            if(c.v[i] == w) angles.push_back(cornerAngle(p.data(), c.n, i));
        }
        std::sort(angles.begin(), angles.end());
        double theta = 0.;
        for(double a : angles) theta += a;
        sum += mix(mix(mix(mix(3, vertex(w)), _he.star[w].size()), bits(theta)),
                   std::uint64_t(cavity.triangle[k]));
      }
      return mix(sum, cavity.cells.size()) | 1;
    }

    // Re-mesh a patch with its pattern: new points from the transfinite guess
    // put on the CAD, Winslow on them, then kept if the energy of the cavity
    // decreased and all its cells are acceptable, undone otherwise.
    bool FaceOptimizer::tryPatch(const Patch &patch)
    {
      Cavity cavity;
      if(!describe(patch.cells, cavity, patch.loop.size()) ||
         cavity.loop != patch.loop)
        return false;
      if(!_tried.insert(mix(fingerprint(cavity), 1)).second) return false;
      ++_patchTries;
      Rewrite rewrite;
      patterns()[patch.pattern].build(patch, rewrite);

      const int B = cavity.size(), I = int(rewrite.weight.size());
      std::vector<int> ids = cavity.loop;
      double h = 0.;
      for(int k = 0; k < B; ++k)
        h += (cavity.P[(k + 1) % B] - cavity.P[k]).norm() / B;
      int added = 0;
      auto undoVertices = [&]() {
        for(; added > 0; --added) {
          _v.pop_back();
          _he.star.pop_back();
        }
      };
      for(int k = 0; k < I; ++k) {
        SVector3 guess(0., 0., 0.);
        for(int i = 0; i < B; ++i) guess += cavity.P[i] * rewrite.weight[k][i];
        int near = 0; // the loop vertex closest to the guess starts the projection
        for(int i = 1; i < B; ++i)
          if((cavity.P[i] - guess).norm() < (cavity.P[near] - guess).norm())
            near = i;
        SVector3 point;
        double uv[2];
        if(!ensureUV(cavity.loop[near]) ||
           !project(guess, _v[cavity.loop[near]].uv, point, uv)) {
          undoVertices();
          return false;
        }
        ids.push_back(addVertex(point, uv));
        ++added;
      }
      std::vector<Cell> fresh, old;
      for(const std::array<int, 4> &quad : rewrite.quad) {
        Cell cell;
        cell.n = 4;
        for(int i = 0; i < 4; ++i) cell.v[i] = ids[quad[i]];
        fresh.push_back(cell);
      }
      for(int id : cavity.cells) old.push_back(_he.cells[id]);
      std::vector<int> created;
      if(!_he.replace(cavity.cells, fresh, created)) {
        undoVertices();
        return false;
      }

      for(int sweep = 0; sweep < 30; ++sweep) { // Winslow on the new points
        double moved = 0.;
        for(int k = B; k < B + I; ++k) {
          SVector3 normal, proposal, projected;
          double uv[2];
          const int w = ids[k];
          if(!winslowProposal(w, normal, proposal) ||
             !project(proposal, _v[w].uv, projected, uv))
            continue;
          moved = std::max(moved, (projected - _v[w].p).norm());
          _v[w].p = projected;
          _v[w].uv[0] = uv[0], _v[w].uv[1] = uv[1];
          _v[w].hasN = false;
        }
        if(moved < 1.e-3 * h) break;
      }

      Cavity after;
      bool better = describe(created, after, patch.loop.size()) &&
                    after.energy < cavity.energy - kGain;
      for(int id : created) {
        const Cell &c = _he.cells[id];
        const Corners p = pointsOf(c);
        better = better &&
                 acceptable(quality(p.data(), 4, cavity.normal), p.data(), 4,
                            _options.maximumWarping) &&
                 align(c) > kMinCadAlignment &&
                 shortEnough(p.data(), 4, limit(cavity));
      }
      if(better) { // it must not cut the CAD more than the cells it replaces
        std::vector<Cell> now;
        for(int id : created) now.push_back(_he.cells[id]);
        better = maxDeviation(now) <= maxDeviation(old) + kCadSlack;
      }
      if(better) {
        pushAround(created);
        for(int w : cavity.loop) pushVertex(w);
        for(int k = B; k < B + I; ++k) pushVertex(ids[k]);
        ++_patches;
        return true;
      }
      std::vector<int> restored;
      _he.replace(created, old, restored); // the old cells cannot clash
      undoVertices();
      growQueues();
      return false;
    }

    // A face with no movable vertex (a thin strip, a small face) is only a polygon
    // to triangulate: no local rewrite can improve it, since the boundary nodes
    // are fixed and every cavity is a sliver. The triangulation of least energy
    // (dynamic programming over the loop, O(m^3)) replaces the mesh if it is
    // better, as it is when the boundary triangulation has degenerate cells.
    bool FaceOptimizer::retriangulateBare()
    {
      std::vector<int> cells;
      for(std::size_t c = 0; c < _he.cells.size(); ++c)
        if(_he.cells[c].alive) cells.push_back(int(c));
      for(std::size_t w = 0; w < _v.size(); ++w)
        if(!_he.star[w].empty() && !_v[w].fixed) return false;
      // (at most 80 sides: the size is tested first, loop() being quadratic)
      std::vector<int> loop;
      if(cells.empty() || cells.size() > 80 || !_he.loop(cells, loop) ||
         loop.size() < 4 || loop.size() > 80)
        return false;
      // Only the loop is triangulated: a vertex inside it (the free end of a
      // curve embedded in the face) would be in no cell, and an edge of an
      // embedded curve inside would disappear.
      for(int id : cells) {
        const Cell &c = _he.cells[id];
        for(int i = 0; i < c.n; ++i) {
          if(std::find(loop.begin(), loop.end(), c.v[i]) == loop.end())
            return false;
          if(_protected.count(edgeKey(c.v[i], _he.next(c, i))) &&
             _he.across(id, i) >= 0)
            return false;
        }
      }
      const int m = int(loop.size());
      auto normal = [&](int i) { return normalOf(loop[i], SVector3(0., 0., 1.)); };
      const double inf = std::numeric_limits<double>::infinity();
      auto triangle = [&](int i, int k, int j) {
        const SVector3 p[3] = {_v[loop[i]].p, _v[loop[k]].p, _v[loop[j]].p};
        const SVector3 n = normal(i) + normal(k) + normal(j);
        const double q = quality(p, 3, n * (1. / std::max(n.norm(), 1.e-300)));
        return q > kRepairQuality ? cost(q, 3) : inf;
      };
      std::vector<double> best(m * m, 0.);
      std::vector<int> split(m * m, -1);
      for(int length = 2; length < m; ++length)
        for(int i = 0; i + length < m; ++i) {
          const int j = i + length;
          best[i * m + j] = inf;
          for(int k = i + 1; k < j; ++k) {
            const double e = best[i * m + k] + best[k * m + j];
            if(e < best[i * m + j]) {
              const double t = triangle(i, k, j);
              if(e + t < best[i * m + j]) best[i * m + j] = e + t, split[i * m + j] = k;
            }
          }
        }
      // Without the shear of the quads: the triangles that would replace a
      // sheared quad of such a face are seldom better than it.
      double before = 0.;
      for(int id : cells) {
        const Cell &c = _he.cells[id];
        before += cost(fit(c), c.n);
      }
      if(!(best[m - 1] < before - kGain)) return false;
      std::vector<Cell> fresh;
      std::vector<std::pair<int, int> > todo = {{0, m - 1}};
      while(!todo.empty()) {
        const auto [i, j] = todo.back();
        todo.pop_back();
        if(j - i < 2) continue;
        const int k = split[i * m + j];
        Cell cell;
        cell.n = 3;
        cell.v = {{loop[i], loop[k], loop[j], -1}};
        fresh.push_back(cell);
        todo.push_back({i, k});
        todo.push_back({k, j});
      }
      // The CAD normal at the middle of a cell, not only at its vertices: a
      // triangle may join three points of a sharply curved face.
      auto cutting = [&](const std::vector<Cell> &set) {
        int count = 0;
        for(const Cell &c : set) {
          const Corners p = pointsOf(c);
          SVector3 centroid(0., 0., 0.), projected;
          for(int i = 0; i < c.n; ++i) centroid += p[i] * (1. / c.n);
          double uv[2];
          if(!ensureUV(c.v[0]) || !project(centroid, _v[c.v[0]].uv, projected, uv)) {
            ++count;
            continue;
          }
          SVector3 n = surfaceNormal(uv);
          count += !(quality(p.data(), c.n, n) > 0.);
        }
        return count;
      };
      std::vector<Cell> old;
      for(int id : cells) old.push_back(_he.cells[id]);
      if(cutting(fresh) > cutting(old)) return false;
      std::vector<int> created;
      if(!_he.replace(cells, fresh, created)) return false;
      growQueues();
      pushAround(created);
      ++_rewrites;
      return true;
    }

    // Look for a patch around every defect; returns how many were re-meshed.
    std::size_t FaceOptimizer::patchPass()
    {
      const Probe probe = {[&](int id, int k) {
                             const Cell &c = _he.cells[id];
                             const Corners p = pointsOf(c);
                             return cornerAngle(p.data(), c.n, k);
                           },
                           [&](int w) { return !_v[w].fixed; }};
      std::vector<std::vector<int> > seeds; // each triangle, each irregular vertex
      for(const Cell &c : _he.cells)
        if(c.alive && c.n == 3) seeds.push_back({c.v[0], c.v[1], c.v[2]});
      for(int w = 0; w < int(_v.size()); ++w)
        if(!_v[w].fixed && !_he.star[w].empty() && _he.star[w].size() != 4)
          seeds.push_back({w});
      std::size_t done = 0;
      Patch patch;
      for(const std::vector<int> &seed : seeds) {
        bool alive = true;
        for(int w : seed) alive = alive && !_he.star[w].empty();
        if(alive && findPatch(_he, probe, seed, _options.maximumPatchCells,
                      kPatchSizeSlack, patch))
          done += tryPatch(patch);
      }
      return done;
    }

    void FaceOptimizer::finish()
    {
      sync();
      Msg::Info("QuadOpt face %d: cells %zu -> %zu, triangles %zu -> %zu, "
                "rewrites=%zu patches=%zu/%zu splits=%zu moves=%zu",
                _gf->tag(), _cells0,
                _gf->triangles.size() + _gf->quadrangles.size(), _tri0,
                _gf->triangles.size(), _rewrites, _patches, _patchTries,
                _splits, _moves);
    }

  } // namespace

  bool optimizeFace(GFace *gf, const Options &options)
  {
    FaceOptimizer optimizer(gf, options);
    if(!optimizer.build()) return false;
    optimizer.run();
    optimizer.finish();
    return true;
  }

  // The faces whose mesh other meshes were built from, or which was built
  // from another one, are left alone: optimizing one side only would break
  // the match.
  static const char *constrained(GFace *gf, const std::set<GFace *> &masters)
  {
    if(gf->meshAttributes.method == MESH_TRANSFINITE) return "transfinite";
    if(gf->meshAttributes.extrude && gf->meshAttributes.extrude->mesh.ExtrudeMesh)
      return "extruded";
    if(gf->getMeshMaster() != gf || masters.count(gf)) return "periodic";
    if(gf->getColumns()->size()) return "boundary layer";
    return nullptr;
  }

  void optimizeQuads(GModel *model, const std::vector<GFace *> &faces,
                     const Options &options)
  {
    std::set<GFace *> masters, sources;
    for(GFace *gf : model->getFaces()) {
      if(gf->getMeshMaster() != gf)
        masters.insert(static_cast<GFace *>(gf->getMeshMaster()));
      // the source of an extruded copy
      ExtrudeParams *ep = gf->meshAttributes.extrude;
      if(ep && ep->mesh.ExtrudeMesh && ep->geo.Mode == COPIED_ENTITY) {
        GFace *source = model->getFaceByTag(std::abs(ep->geo.Source));
        if(source) sources.insert(source);
      }
    }
    // the numbered mesh edges and faces of the model hold nodes
    model->clearMeshEdgeAndFaceMaps();
    for(GFace *gf : faces) {
      if(gf->quadrangles.empty()) continue;
      const char *why = sources.count(gf) ? "extruded" : constrained(gf, masters);
      if(why)
        Msg::Info("QuadOpt: surface %d left unchanged (%s)", gf->tag(), why);
      else {
        // a mesh made of quadrangles only stays so
        Options faceOptions = options;
        if(gf->triangles.empty()) faceOptions.quadsOnly = true;
        optimizeFace(gf, faceOptions);
      }
    }
    model->destroyMeshCaches();
    model->deleteVertexArrays();
  }

} // namespace QuadOpt
