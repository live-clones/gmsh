// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.

#pragma once

#include <array>
#include <cstddef>
#include <vector>

namespace QuadOpt {

  struct SmallCavityWinslowOptions {
    // Dimensionless area regularization. Before solving, the whole UV patch
    // is translated and uniformly scaled so its oriented area is
    // #quadrangles + 0.5 * #triangles. True triangle references are equilateral
    // with area 0.5; the four corner references of each quad remain those of
    // a unit square. A zero-area starting patch uses its isotropic extent.
    double lambda = 1. / 127.;
    int maxInnerIterations = 200;
    int maxOuterIterations = 8;
    int maxLineSearchSteps = 80;
    // Tolerances apply to the normalized coordinates and dimensionless energy,
    // not the original CAD parameter units. No independent U/V scaling occurs.
    double gradientTolerance = 1.e-8;
    double functionTolerance = 1.e-12;
    double stepTolerance = 1.e-12;
    int verbose = 0;
  };

  struct SmallCavityWinslowResult {
    bool success = false;
    bool untangled = false;
    int outerIterations = 0;
    int lbfgsIterations = 0;
    int functionEvaluations = 0;
    // Energy and Jacobian are measured in the normalized solve coordinates.
    // Uniform scaling or translation of a patch does not change their units.
    double initialEnergy = 0.;
    double finalEnergy = 0.;
    double minimumJacobian = 0.;
  };

  // Optimize a local mixed triangle/quad patch in a two-dimensional
  // parametrization (Winslow energy, minimized with L-BFGS). ``fixed`` marks
  // the vertices that must remain unchanged; every other point is an unknown.
  // The orientation is the sign (+1 or -1) of the coherently oriented elements
  // in parameter space. Fixed coordinates are preserved bitwise. Throws
  // std::invalid_argument on a degenerate patch.
  SmallCavityWinslowResult optimizeLocalSurfacePatchWinslow(
    std::vector<std::array<double, 2> > &parametricPoints,
    const std::vector<bool> &fixed,
    const std::vector<std::array<std::size_t, 3> > &triangles,
    const std::vector<std::array<std::size_t, 4> > &quadrangles,
    double orientationSign,
    const SmallCavityWinslowOptions &options = SmallCavityWinslowOptions());

} // namespace QuadOpt
