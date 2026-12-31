// Gmsh - Copyright (C) 1997-2027 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#pragma once

#include <vector>

// The numbers of elements N to give to the curves so that the boundary of each
// surface has an even number of elements, changing as few curves as possible.
// With cycles, only the surfaces to recombine are considered, and each closed
// path along their curves (boundary loops, seams, embedded curves) must have an
// even number of elements.
void quantizeCurvesForEvenSurfaceSubdivision(std::vector<int> &curveTags,
                                             std::vector<int> &N,
                                             bool cycles = false);
