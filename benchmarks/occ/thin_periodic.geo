// Two circular arcs on a cylinder share both topological vertices. The
// endpoints of their pcurves are 0.005 apart, within the vertex tolerance
// but enough to prevent the loop from closing in the parametric plane.
SetFactory("OpenCASCADE");
Merge "thin_periodic.brep";
Mesh.MeshSizeMin = 0.25;
Mesh.MeshSizeMax = 0.25;
Transfinite Curve {1, 2} = 9;
Mesh 2;

// All 16 boundary segments must be kept, including the two thin tips.
If(Mesh.NbTriangles != 14 || Mesh.NbNodes != 16)
  Error("Incomplete cylindrical face (%g triangles, %g nodes)",
        Mesh.NbTriangles, Mesh.NbNodes);
EndIf
