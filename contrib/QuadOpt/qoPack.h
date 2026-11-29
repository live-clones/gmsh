// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.

#pragma once

#include "qoOptions.h"

class GFace;

namespace QuadOpt {

  // Patterns and optimization of the quad mesh that PACK and the recombination
  // produced on a face. Called by the surface mesher on each such face, so
  // that the meshes made from this one (periodic copies, extrusions) are made
  // from the final mesh. The meshes of the curves are not changed.
  void finishPackMesh(GFace *gf, const Options &options);

} // namespace QuadOpt
