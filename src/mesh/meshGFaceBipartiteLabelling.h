// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef _MESHGFACEBIPARTITE_
#define _MESHGFACEBIPARTITE_

class GFace;

// Recombine the triangles of the surface into quadrangles only (if its boundary
// loops have an even number of elements)
void recombineWithBipartiteLabelling(GFace *gf);

// Replace the quadrangles with two sides on curves where these are aligned (or
// reentrant) by a smaller one and a ring of 4 others: they are unavoidable on
// some strips one element wide, whose nodes are all on curves
void surroundFlatBoundaryQuadrangles(GFace *gf);

#endif
