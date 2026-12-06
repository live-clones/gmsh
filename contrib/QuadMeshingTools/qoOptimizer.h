// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.

#pragma once

#include <vector>
#include "qoOptions.h"

class GFace;
class GModel;

namespace QuadOpt {

  // Local cavity optimization of the mixed triangle/quad meshes of the given
  // faces of a model: persistent half-edge, local rewrites accepted when a
  // single energy decreases, tangent-plane Winslow smoothing, work-queue
  // scheduling. The faces without quadrangles and those whose mesh is tied to
  // another mesh (transfinite, extruded, periodic, boundary layer) are left
  // unchanged; a face meshed with quadrangles only keeps quadrangles only.
  void optimizeQuads(GModel *model, const std::vector<GFace *> &faces,
                     const Options &options = Options());

  // The same on one face. False, face untouched, if it is refused.
  bool optimizeFace(GFace *gf, const Options &options = Options());

} // namespace QuadOpt
