// Algorithm 12 takes its geometry from a discrete triangulation.
// A triangulated disk with 32 boundary segments has 2V - 34 triangles.
SetFactory("Discrete");
Rectangle(1) = {0, 0, 0, 2, 2};
Transfinite Curve {1, 2, 3, 4} = 9;
Mesh.MeshSizeMin = .25;
Mesh.MeshSizeMax = .25;
Mesh.Algorithm = 12;
Mesh 2;
If(Mesh.NbNodes <= 32 || Mesh.NbTriangles != 2 * Mesh.NbNodes - 34)
  Error("Incomplete discrete mesh (%g nodes, %g triangles)",
        Mesh.NbNodes, Mesh.NbTriangles);
EndIf
