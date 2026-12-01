// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef MESH_THEX_H
#define MESH_THEX_H

#include <cstddef>

class GModel;

// Make the hybrid hex-tet mesh of the model conforming with THex
// (triangular-faced hexahedra, see src/numeric/THex.h and MTHexahedron.h)
// instead of trihedra: the face of a hexahedron behind a trihedron is split
// along the diagonal of the two triangles of the trihedron (those of the
// tetrahedra, pyramids or prisms on its other side), the hexahedron is replaced
// by the THex of the class of its configuration of split faces, with its nodes
// renumbered by the rotation onto the representative of the class (same
// element tag and partition, same place in its region), and the trihedron is
// deleted. A trihedron without a hexahedron behind it (e.g. on a prism), or
// whose two triangles are not faces of elements, is kept (with a warning). The
// THex are first order elements: the mesh must be of order 1 (an error is
// printed otherwise, and nothing is done). Return the number of THex made.
std::size_t CreateTHex(GModel *gm);

#endif
