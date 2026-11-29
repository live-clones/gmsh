# Content of contrib/QuadMeshingTools

Tools written by Maxence Reberol for the quasi-structured quad mesher, which
has been removed. What remains is used by the packing of parallelograms
(`Mesh.Algorithm = 9`), through `src/mesh/meshGFaceGuidingField.{h,cpp}`:

- needed by the guiding field: the heat-based cross field solver, the conformal
  scaling and the detection of singularities (qmtCrossField.h/cpp), and the
  size map tools (distance to curves, one-way smoothing; qmtSizeMap.h/cpp);
- needed by the quad patterns of simple faces (`Mesh.PackPatterns`, off by
  default): the patterns and their matching (qmtQuadCavityRemeshing.h/cpp,
  with the integer linear algebra of row_echelon_integer.hpp/cpp), the patches
  and mesh diffs of qmtMeshUtils.h/cpp and the geometry smoothers of
  qmtMeshGeometryOptimization.h/cpp;
- needed elsewhere: `optimizeGeometryQuadMesh` and `fillSurfaceProjector` by the
  bipartite labelling recombination (`Mesh.RecombinationAlgorithm = 4`),
  `computeSICNquality` by the untangler, small helpers of cppUtils.h and
  arrayGeometry.h by the libOL octree;
- GeoLog: wrapper around Gmsh views for debugging, in geolog.h/cpp.

Removed with the quasi-structured mesher: the disk quadrangulation remeshing
and its data, the cavity remeshing (the patterns remain) and the curve
quantization.

# What the tools rely on elsewhere in Gmsh

- Eigen-based sparse solver, in src/solver/linearSystemEigen.{h,cpp}
- libOL octree, in src/common/libol1.{h,c} (MIT license), and the
  SurfaceProjector built on it, in src/mesh/meshOctreeLibOL.{h,cpp}
- Background mesh data structures, in src/mesh/BackgroundMesh.{h,cpp}
