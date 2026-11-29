// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.

#include "qoPack.h"
#include "qoOptimizer.h"
#include "GFace.h"
#include "meshQuadQuasiStructured.h"

namespace QuadOpt {

  void finishPackMesh(GFace *gf, const Options &options)
  {
    if(options.patterns) quadMeshingOfSimpleFaceWithPattern(gf, .02);
    if(options.optimize) optimizeFace(gf, options);
  }

} // namespace QuadOpt
