// A single planar B-spline face with a sharp tip. For 0 <= t <= 1,
// the two long edges are x = 1 + 10 t, y = 1 and y = 1 + t^2.
// The pcurve of edge 1 deviates by 0.24 t (1 - t), within the CAD
// edge tolerance of 0.061. Its UV mesh crosses edge 3 despite an
// unambiguous 3D boundary. Recover the face without splitting any edge.
SetFactory("OpenCASCADE");
Merge "thin_tip.brep";
Mesh.RepairSelfIntersecting1DMesh = 2;
Transfinite Curve {1, 3} = 11;
Transfinite Curve {2} = 2;
Mesh.MeshSizeMin = 1;
Mesh.MeshSizeMax = 1;
Mesh.Algorithm = 1;
Mesh 2;
If(Mesh.NbTriangles != 19 || Mesh.NbNodes != 21)
  Error("Expected 19 triangles with the original 21 boundary nodes");
EndIf
