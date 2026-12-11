// Gmsh Discrete CAD Modeler - Copyright (C) 2026 C. Geuzaine and J.-F. Remacle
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

#ifndef DISCRETE_CAD_ARRANGEMENT_H
#define DISCRETE_CAD_ARRANGEMENT_H

#include <array>
#include <functional>
#include <string>
#include <vector>

// Whether the mesh arrangements are available (always: they need nothing)
bool haveMeshArrangement();

// The arrangement of closed triangulations, each one oriented outwards,
// possibly with self-intersections, crossing or touching the others: all the
// triangles cut where they meet, exactly, the points where three of them meet
// included, and the winding number of each triangulation in the cells of
// space between them. The input of each triangle in label (0 to labels - 1).
// The triangles of the arrangement, each one once (those of several inputs on
// top of each other one), with the triangle of the inputs it lies in (birth),
// and the inputs inside the space behind it and in front of it (their winding
// number not 0): sets[sides[i][0]] behind triangle i, sets[sides[i][1]] in
// front of it (sets[0] the empty set); the triangles with the same inputs on
// both sides are left out, as the input triangles without area. If thickness
// is positive, the cells thinner than it (twice their volume over their area)
// are part of the cell they share most of their area with (their number in
// merged). The cells of space behind and in front of each triangle in cells
// (from 0, in the order of the triangles), the triangles left out not
// separating them: each one connected, its boundary connected (the cells
// inside another connected part of the arrangement, and that around it,
// apart). The coordinates of the points where triangles meet are rounded,
// the point of each input vertex in vertexOf (those at the same place one).
// The inputs l with embedded[l] true (if given) have no self-intersections:
// their triangles meet each other only at their common vertices and along
// their common edges, and are not tested against each other (only against
// the triangles of the other inputs). False, with the reason in error, if
// the winding numbers are not whole numbers (inputs not closed).
bool meshArrangement(const std::vector<double> &xyz,
                     const std::vector<int> &tri,
                     const std::vector<int> &label, int labels,
                     const std::vector<bool> &embedded,
                     double thickness, std::vector<double> &oxyz,
                     std::vector<int> &otri, std::vector<int> &birth,
                     std::vector<std::vector<int> > &sets,
                     std::vector<std::array<int, 2> > &sides,
                     std::vector<std::array<int, 2> > &cells,
                     std::vector<int> &vertexOf, std::size_t &merged,
                     std::string &error);

// The pairs of triangles of a soup meeting elsewhere than at the vertices and
// along the edges they share, as the arrangement cuts them: crossing each
// other (each one with vertices strictly on both sides of the plane of the
// other one, meeting along a segment), touching (meeting at a point or along
// a segment without crossing: a vertex or an edge of one on the other one),
// or overlapping in the same plane; the input triangles t < u, and for the
// first two where they meet, from a to b (a = b for a point), its coordinates
// rounded. The triangles with two vertices at the same place, those without
// area and those at the same place as another one are left out. False, with
// the reason in error, if the intersections are inconsistent.
struct MeshIntersection {
  enum { CROSSING, TOUCHING, OVERLAPPING };
  int t, u, kind;
  std::array<double, 3> a, b;
};
bool meshIntersections(const std::vector<double> &xyz,
                       const std::vector<int> &tri,
                       std::vector<MeshIntersection> &out, std::string &error);

// The outside of triangulations within closed ones around them: the inputs
// labeled 0 (triangles, open or closed, with self-intersections, crossing or
// touching each other) and those labeled 1 (closed, oriented outwards: a box
// around the others, or cutting them) arranged as meshArrangement does; the
// outside is the cell of space between them touching the inside of the inputs
// labeled 1 on the largest area (the cells thinner than thickness part of the
// cell they share most of their area with, their number in merged). Its
// triangles, pointing into it (oxyz the points of the arrangement, the input
// vertices first: vertexOf the point of each input vertex), with the input
// triangle each one is in (one labeled 0 if there is one at the same place),
// whether the outside is on its two sides (a sheet in it, or a piece it gets
// into through a hole), the number of cells and the volume of the outside.
// The outside of each component of the arrangement (its triangles connected
// by their edges, not touching the others) is part of the outside if a point
// of it is inside the inputs labeled 1 and outside the other components, by
// the crossings of rays along two of the three axes at least.
bool meshExterior(const std::vector<double> &xyz, const std::vector<int> &tri,
                  const std::vector<int> &label, double thickness,
                  std::vector<double> &oxyz, std::vector<int> &otri,
                  std::vector<int> &birth, std::vector<char> &twoSided,
                  std::vector<int> &vertexOf, std::size_t &cells,
                  std::size_t &merged, double &volume, std::string &error);

// The triangles of a soup cut where they meet (crossing, touching, overlapping
// in a plane), exactly, as meshArrangement cuts them: each one replaced by the
// triangles of the arrangement in it, oriented as it (birth: the input
// triangle of each one; those in the same plane overlapping each other are
// the same triangles in each, on top of each other); the input triangles
// without area give none. The points (oxyz, the input vertices first:
// vertexOf the point of each input vertex) where triangles meet are rounded.
bool meshIntersect(const std::vector<double> &xyz, const std::vector<int> &tri,
                   std::vector<double> &oxyz, std::vector<int> &otri,
                   std::vector<int> &birth, std::vector<int> &vertexOf,
                   std::string &error);

// The fluid domain of a flow around objects in a box, by their winding number
// (Jacobson, Kavan and Sorkine-Hornung, 2013), so that the holes and the gaps
// of the objects are closed: the inputs labeled 0 (the objects, oriented
// outwards: the winding number windingAt gives at points is theirs), 1 (the
// box, closed, oriented outwards), 2 (cuts: triangles of no input dividing
// the cells, the faces of an octree around the holes of the objects) and 3
// (sheets kept in the flow, of no winding number) and 4 (walls closing the
// holes of the objects: caps, in their winding number) arranged as
// meshArrangement
// does (the cells thinner than thickness part of the cell they share most of
// their area with, their number in merged). The fluid: the cells inside the
// box where the winding number of the objects is below inside (1/2 to close
// the holes behind which the objects are closed on more than half of what is
// around; lower, larger holes are closed) (at a point of
// each, near its largest side), reached from the cell touching the inside of
// the box on the largest area or from the cell around a component of the
// arrangement (floating in the fluid) across the cuts between such cells (the
// others: pockets inside the objects). Its triangles, pointing into it
// (oxyz the points of the arrangement, the input vertices first: vertexOf the
// point of each input vertex), with the input triangle each one is in (one of
// the objects if there is one at the same place), and their kind: 0 an
// object, 1 the box, 2 a cut (closing a hole), 3 a sheet kept (the fluid on
// its two sides), 4 an object with the fluid on its two sides (left out by
// the caller); the number of triangles of the arrangement in each input
// triangle (pieces); the numbers of cells, of cells of fluid, of pockets, and
// the volume of the fluid.
typedef std::function<void(const std::vector<std::array<double, 3> > &,
                           std::vector<double> &)>
  WindingAt;
bool meshFluid(const std::vector<double> &xyz, const std::vector<int> &tri,
               const std::vector<int> &label, double thickness, double inside,
               const WindingAt &windingAt, std::vector<double> &oxyz,
               std::vector<int> &otri, std::vector<int> &birth,
               std::vector<char> &kind, std::vector<int> &vertexOf,
               std::vector<int> &pieces, std::size_t &cells,
               std::size_t &fluid, std::size_t &pockets, std::size_t &merged,
               double &volume, std::string &error);

#endif
