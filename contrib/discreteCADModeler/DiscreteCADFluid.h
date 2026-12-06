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

#ifndef DISCRETE_CAD_FLUID_H
#define DISCRETE_CAD_FLUID_H

#include <array>
#include <functional>
#include <vector>

// The sides of the pieces of a soup of triangles seen from far away, as
// Takayama, Jacobson, Kavan and Sorkine-Hornung (2014): rays from points of
// each piece (on triangles chosen by their areas), in directions around the
// normal on each side, those leaving without meeting a triangle seen from far
// away. The pieces (piece[t] the piece of triangle t, from 0 to pieces - 1,
// its triangles oriented as their neighbors): 'f' its front seen more than
// its back, 't' its back more (to be turned over), 's' a sheet (both seen,
// the less one a third of the other at least), 'h' hidden (neither).
// If part is given (a part of its piece for each triangle: the parts of a
// piece cut where it meets others), the points spread over the parts, 4 in
// each at least, the others by their areas: a piece is hidden only if none
// of its parts is seen.
void visibleSides(const std::vector<std::array<double, 3> > &x,
                  const std::vector<std::array<int, 3> > &triangles,
                  const std::vector<int> &piece, int pieces,
                  std::vector<char> &kind,
                  const std::vector<int> *part = nullptr);

// The sides of each triangle seen from far away, triangle by triangle: rays
// from points of the triangle (random, one per ray) in directions around its
// normal on each side (cos(theta) more often), those leaving without meeting
// a triangle; more rays for the triangles none of whose first rays left (in
// the hollows). seen[t]: 1 its front seen, 2 its back, 3 both, 0 neither
void seenTriangles(const std::vector<std::array<double, 3> > &x,
                   const std::vector<std::array<int, 3> > &triangles,
                   std::vector<char> &seen, int rays = 8, int more = 32);

// The faces of an octree in a box (its axes the rows of axes, from lo to hi
// along them; its cells divided along their sides longer than half the
// longest one, so that they stay about cubes), divided down to the size h:
// the cells with one of the points in them (on the free edges of the
// objects), and those where the winding number of the objects crosses inside
// (between their corners) through space, away from the objects (the
// triangles of x: those meeting the box of a cell smaller than 8 h are not
// divided so, the cells of the arrangement following the objects there).
// The faces of its leaves inside the box, each one once, two triangles each
// (their corners in xyz); none if the box is not divided.
typedef std::function<void(const std::vector<std::array<double, 3> > &,
                           std::vector<double> &)>
  WindingOfPoints;
void octreeCuts(const double axes[3][3], const double lo[3],
                const double hi[3], double h,
                const std::vector<std::array<double, 3> > &points,
                const std::vector<std::array<double, 3> > &x,
                const std::vector<std::array<int, 3> > &triangles,
                double inside, const WindingOfPoints &windingAt,
                std::vector<std::array<double, 3> > &xyz,
                std::vector<std::array<int, 3> > &tri);

#endif
