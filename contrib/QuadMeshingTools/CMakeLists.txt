set(QMT_SRC
  qmtMeshGeometryOptimization.cpp
  qmtQuadCavityRemeshing.cpp
  qmtCrossField.cpp
  qmtSizeMap.cpp
  qmtMeshUtils.cpp
  arrayGeometry.cpp
  cppUtils.cpp
  geolog.cpp
  row_echelon_integer.cpp
  qoFace.cpp
  qoOptimizer.cpp
  qoPatch.cpp
  qoPack.cpp
  intrinsicTriangulation.cpp
  smallCavityWinslow.cpp
  )

file(GLOB_RECURSE HDR RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} *.h)
append_gmsh_src(contrib/QuadMeshingTools "${QMT_SRC};${HDR}")
