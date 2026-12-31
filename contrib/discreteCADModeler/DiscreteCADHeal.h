// Gmsh Discrete CAD Modeler - Copyright (C) 2026-2027 C. Geuzaine and J.-F.
// Remacle
//
// This program is free software: you can redistribute it and/or modify it under
// the terms of the GNU Affero General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option) any
// later version.
//
// This program is distributed in the hope that it will be useful, but WITHOUT
// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
// FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more
// details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.

#ifndef DISCRETE_CAD_HEAL_H
#define DISCRETE_CAD_HEAL_H

#include <array>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

// The healing of a soup of triangles (a STL file of separate parts, with
// holes, gaps, overlaps, duplicated triangles and triangles oriented either
// way), before the discrete CAD modeler builds its volumes:

// what the healing did
struct DiscreteCADHealReport {
  int degenerate = 0, duplicated = 0;
  // the components (the triangles connected across edges of two triangles,
  // oriented as their neighbors), and those turned over: closed ones by the
  // sign of their volume, open ones by the winding number around them
  int components = 0, closed = 0, reversedClosed = 0, reversedOpen = 0;
  // the triangles turned over in all
  int reversedTriangles = 0;
};

// Whether a triangle is degenerate: two nodes the same (a triangle without
// area is not: only its topology counts)
bool isDegenerate(const std::array<int, 3> &t);

// The degenerate triangles and the duplicated ones (the same nodes) removed;
// the index of each one kept in the input in kept
void removeBadTriangles(std::vector<std::array<int, 3> > &triangles,
                        DiscreteCADHealReport &report,
                        std::vector<std::size_t> *kept = nullptr);

// The triangles oriented as their neighbors across the edges of two
// triangles, each component (the triangles so connected) as its first
// triangle: the triangles of each component, whether it is closed (no edge of
// one triangle or of more than two), and whether each triangle is turned
// over. False if a component is not orientable (a triangle reached both
// ways). With the positions x of the nodes, the edges are crossed the
// smoothest first (the normals of their two triangles once oriented alike the
// nearest), those of last (if given) after all the others: a component that
// is not orientable then has its triangles against their neighbors along
// these edges and its sharpest folds, not on lines across smooth areas; one
// that is orientable is oriented the same.
bool orientAsNeighbors(
  std::vector<std::array<int, 3> > &triangles,
  std::vector<std::vector<std::size_t> > &components, std::vector<char> &closed,
  std::vector<char> &turned,
  const std::vector<std::array<double, 3> > *x = nullptr,
  const std::set<std::pair<int, int> > *last = nullptr);

// The triangles oriented: as their neighbors (see orientAsNeighbors), each
// component so made then outwards: a closed one so that its
// volume is positive, an open one (a part of a surface with holes, or a sheet
// closing another component) so that the winding number of all the
// triangles is the nearest to whole numbers, and not negative, at points on
// both sides of it, about a tenth of its size away (where a component turned
// over makes the winding number fractional: see Takayama, Jacobson, Kavan
// and Sorkine-Hornung, 2014). The component of each triangle in component,
// and whether each one ends turned over in turned: 0 if not, 1 against its
// neighbors, 2 with a closed component of negative volume, 3 with an open
// one against the winding number.
void orientTriangles(const std::vector<std::array<double, 3> > &x,
                     std::vector<std::array<int, 3> > &triangles,
                     DiscreteCADHealReport &report,
                     std::vector<int> *component = nullptr,
                     std::vector<char> *turned = nullptr);

// The kind of each component of a soup of triangles oriented outwards (see
// orientTriangles; the component of each triangle in component), from the
// winding numbers just behind and in front of its triangles (a fiftieth of
// their size away), on at least half of its area: 'c' closed (no edge of one
// triangle or of more than two); 'v' bounding a volume by its own triangles
// (about whole numbers one apart, not negative), with holes; 'w' bounding a
// volume with other components only (so for the winding number of all the
// triangles, not for its own); 's' a sheet (about half numbers one apart);
// 'o' other
void componentKinds(const std::vector<std::array<double, 3> > &x,
                    const std::vector<std::array<int, 3> > &triangles,
                    const std::vector<int> &component, std::vector<char> &kind);

// The triangles of a soup oriented outwards (see orientTriangles) that bound
// no volume and are outside all of them: the winding number of all the
// triangles about 0 just behind and just in front of them (a hundred
// thousandth of their size away), where they lie on other triangles the
// other way (a sheet folded on itself, a triangle on a face). Those without
// area (no side to them) never. The volumes overlapping or touching others
// (the winding number 2 behind, 1 in front) are kept as they are: the parts
// of the fragments of the volumes. The winding numbers behind and in front
// of each triangle in behind and front (NaN for those without area).
void boundingNothing(const std::vector<std::array<double, 3> > &x,
                     const std::vector<std::array<int, 3> > &triangles,
                     std::vector<char> &nothing,
                     std::vector<double> *behind = nullptr,
                     std::vector<double> *front = nullptr);

// The holes of a piece of a soup of triangles oriented outwards closed: each
// loop of its free edges (of one triangle; a loop through a node twice split
// there) triangulated without new nodes, as Barequet and Sharir (1995) and
// Liepa (2003), the triangulation of least area with none of its edges an
// edge of the triangles already (the loops of up to maxDynamic nodes; the
// longer ones by ears of least area, cut one by one), oriented as the
// triangles around it. The triangles added, and for each one the triangle of
// the piece along the first free edge of its loop; the number of loops
// closed, and of loops left (free edges not making loops).
void fillHoles(const std::vector<std::array<double, 3> > &x,
               const std::vector<std::array<int, 3> > &triangles,
               std::vector<std::array<int, 3> > &added,
               std::vector<std::size_t> &beside, int &closed, int &left,
               std::size_t maxDynamic = 400);

// The cracks of a soup of triangles zipped, as a filtration: the events from
// the closest, each one made at its level (its distance, or the level of the
// event that made it possible if that is larger), the zipping within a
// tolerance being the events of levels up to it. An event merges a node of a
// free edge (an edge of one triangle) into a node of another free edge
// (never into more than two distinct triangles along an edge: the merge is
// refused; the triangles with the two nodes collapse, the copies of a
// triangle are removed), or inserts a node of a free edge into the inside of
// another free edge, its triangle split (a T-junction; unless one of the ends
// of the edge is less than twice as far from the node as the edge, where the
// merge with it comes first). For each triangle left, the triangle of the
// input it comes from in origin; in the report, the nodes merged away, the
// nodes inserted, and the free edges before and after the zipping within the
// tolerance, and the events up to reach times the median length of the free
// edges (or the tolerance if it is larger): their kinds, levels and nodes,
// and after each one the free edges, the open pieces and the closed ones (the
// triangles connected across edges of two triangles, closed if none of their
// edges has one triangle or more than two); the level from which each free
// edge of the input is zipped (none of the free edges it is made of left:
// renamed by merges, split by insertions) and from which the piece of each
// triangle of the input is closed (0 if it is from the start; infinite if not within reach).
struct DiscreteCADZipReport {
  std::vector<int> merged, inserted;
  std::size_t freeBefore = 0, freeAfter = 0;
  struct Event {
    // 'm': a merged into b; 't': a inserted into the edge bc; 'r': the merge
    // of a and b refused
    char kind;
    double level;
    int a, b, c;
    int free, open, closed;
  };
  double reach = 0.;
  int open = 0, closed = 0;
  std::vector<Event> events;
  std::vector<std::pair<int, int> > freeEdges;
  std::vector<double> freeLevel, closedLevel;
};
void zipFreeEdges(const std::vector<std::array<double, 3> > &x,
                  std::vector<std::array<int, 3> > &triangles, double tolerance,
                  DiscreteCADZipReport &report,
                  std::vector<std::size_t> *origin = nullptr,
                  double reach = 0.);

// A tolerance for zipFreeEdges: in the distribution of the distances from the
// nodes of free edges to the nearest free edge not touching them, the
// emptiest half decade between the cracks (the first peak) and the gaps
// between parts (the main peak), its upper end; 0 if there is no free edge.
// What it is made of in why; the distribution in histogram (the number of
// nodes by half decade b, from 10^(b/2) to 10^((b+1)/2)).
double zipTolerance(const std::vector<std::array<double, 3> > &x,
                    const std::vector<std::array<int, 3> > &triangles,
                    std::string *why = nullptr,
                    std::map<int, int> *histogram = nullptr);

// The defects of a soup of triangles, as it is: the triangles degenerate (two
// nodes the same), duplicated (the nodes of one before) and needles (no area,
// or an angle smaller than a degree); the edges free (of one triangle:
// holes and gaps), non-manifold (of more than two triangles) and misoriented
// (two triangles along them the same way); the nodes of T-junctions (inside a
// free edge of other triangles); the pieces (the triangles connected across
// edges of two triangles), the piece of each triangle and whether each piece
// is closed. The edges and the pieces are those of the triangles neither
// degenerate nor duplicated (their piece is -1).
struct DiscreteCADDefects {
  std::vector<std::size_t> degenerate, duplicated, needles;
  std::vector<std::pair<int, int> > free, nonManifold, misoriented;
  std::vector<int> tJunctions;
  std::vector<int> piece;
  std::vector<char> closed;
};
void findDefects(const std::vector<std::array<double, 3> > &x,
                 const std::vector<std::array<int, 3> > &triangles,
                 DiscreteCADDefects &defects);

#endif
