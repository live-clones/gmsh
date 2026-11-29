# Content of contrib/QuadMeshingTools

Two sets of tools for unstructured quad meshes, built together
(`ENABLE_QUADMESHINGTOOLS`): the tools written by Maxence Reberol for the
quasi-structured quad mesher, which has been removed (`qmt*` files and their
helpers), and the local quad optimizer (`qo*` files, described in the second
part of this file).

What remains of the first set is used by the packing of parallelograms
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

# Quad optimizer (qo*, intrinsicTriangulation, smallCavityWinslow)

Local optimization of the triangle/quad surface meshes obtained by recombining
a triangulation (Blossom). One face at a time, on a half-edge complex.

## Flows

| Flow | How |
| --- | --- |
| PACK, Blossom, optimizer | `Mesh.Algorithm = 9` (or `MeshAlgorithm Surface{...} = 9`), `Mesh.RecombineAll = 1` (or `Recombine Surface{...}`) |
| The same, quadrangles only | add `Mesh.RecombinationAlgorithm = 3` (or `2`) |
| Optimizer alone | `OptimizeMesh "OptimizeQuads"` on a mixed mesh |

In the first flow the optimizer is called by the surface mesher, on each
surface meshed with PACK and recombined, right after the recombination
(`finishPackQuads()` in `meshGFace.cpp`): what is built on the mesh of a surface
(a periodic copy, an extrusion, the node correspondences) is built on the final
one, and the surfaces are optimized in parallel. Transfinite and extruded
surfaces, periodic copies and surfaces with a boundary layer are not touched.
The meshes of the curves are never changed, seams included.

For quadrangles only, the surface is meshed at twice the size on one node out
of two of its curves, recombined, optimized, subdivided (a quadrangle in four,
a triangle in three quadrangles) and optimized again without ever making a
triangle (`Options::quadsOnly`), in `meshGFace::operator()` with
`quadMeshRemoveHalfOfOneDMesh`. The curves keep the size asked for, so the
neighbours of the surface can be anything. Each curve needs an even number of
elements: the curves are meshed so, except the transfinite ones, whose numbers
are the user's; a surface with an odd curve is recombined without subdivision,
with a warning. These surfaces are meshed one at a time.

Alone, the optimizer deletes the volume mesh and leaves unchanged the surfaces
without quadrangles and those whose mesh is tied to another one (transfinite,
extruded, periodic, boundary layer).

## Options

The algorithms take a `QuadOpt::Options` (`qoOptions.h`) in their signatures
and do not read Gmsh's global context: `optimizeQuads`, `optimizeFace`,
`finishPackMesh`. Gmsh options are translated into it by the caller
(`finishPackQuads()`). Gmsh options in use: `Mesh.PackOptimize`,
`Mesh.PackPatterns` (off by default: the patterns do not follow the size map
inside the surfaces), `Mesh.RecombineMinimumQuality` (applied after the
optimizer), `Mesh.PackIntrinsicEdgeLengthFactor` (discrete surfaces only) and
the PACK sampling options, which belong to PACK.

## Files

- `qoHalfEdge.h`: directed-edge map, vertex stars, cavities, transactional
  replacement.
- `qoFace.h/.cpp`: `FaceMesh`, shared by everything below: import, orientation,
  protected curves, CAD projection and normals, export; and the geometric
  measures (`quality`, `shear`, `warping`, `alignment`).
- `qoOptimizer.cpp`: `FaceOptimizer`. A cavity is a small disk of cells; every
  re-meshing of it (with up to three interior points) is a candidate, accepted if
  a single energy decreases (cell shape, triangle count, valence after Kinney
  1997) and all cells are valid. The shape of a quad counts all its corners, not
  only the worst one: a quad sheared at 45 degrees costs about as much as a
  triangle. Where a node of the boundary has fewer cells than its angle
  asks for (a quad with two edges on the boundary), a row of quads along the
  boundary is a candidate too (Kinney 1997, Fig. 13). Nodal moves are
  tangent-plane Winslow. A work queue schedules cavities; at the end, invalid or
  too warped quads are split along the diagonal closest to the CAD.
- `qoPatch.h/.cpp`: search of patches with 3 to 6 corners (Bunin 2006) and the
  patterns that re-mesh them: the star (a grid for four corners) and the split,
  a straight chord cutting the patch into two stars (3 + 5 corners: a pair of
  singular vertices). A pattern must keep the cell count of the patch within
  25 %. The optimizer applies a pattern after the local rewrites have converged:
  new points from the transfinite guess, Winslow, kept only if the energy of the
  cavity decreases, undone otherwise. A cavity already seen in the same state
  (hash of its cells and positions) is not tried again.
  A face with no movable vertex (a thin strip, a small face) is only a polygon:
  its triangulation of least energy (dynamic programming over the loop) replaces
  the mesh if it is better and does not cut the CAD more.
- `qoPack.cpp`: PACK finalization of a face (pattern if it is simple and
  patterns are asked for, optimizer).
- `intrinsicTriangulation.*`, `smallCavityWinslow.*`: used by PACK and by the
  nodal smoothing.

## Limits

- Boundary, seam and embedded-curve meshes are never changed; triangles forced
  by the boundary discretization (corners, odd boundaries) remain.
- Faces without a parametrization are left unchanged with a warning.
- Not supported: high-order elements, partitioned meshes, faces with a
  non-orientable or non-manifold mesh (left unchanged with a warning).
- A quad warped above 25 degrees is split if the two triangles are acceptable.

## Tests

`benchmarks/quads` holds the cases run by the automatic tests (`ctest`); none
needs a CAD file. Each one meshes in its script and raises an error if the
result is not the expected one.

- `analytic_*`: nine analytic shapes (plates with holes, a graded size or a
  size field, a disk, a drilled cylinder, a sphere, a torus, a pipe tee, a
  notched box meshed with `Mesh.PackPatterns = 1`): quadrangles, at most 5 % of triangles, no invalid
  element.
- `combined_*`: the quad flow with the default options combined with the other
  tools: transfinite surfaces and volumes, structured extrusions (both
  kernels), periodic surfaces, boundary layers, compounds, embedded entities, size
  fields, second order, volume meshes, the algorithm selected on some surfaces
  only, meshing in several steps and only what is visible, one or several
  threads, no recombination; and quadrangles only (`combined_full_quad*`) on
  periodic surfaces, next to transfinite surfaces and under an extrusion.

`run_all.sh` meshes every case of the directory and `audit.py` checks the result
independently against the CAD normal and an element specification (angles,
warping, edge ratio, skew).
