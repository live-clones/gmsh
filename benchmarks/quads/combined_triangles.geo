// combined_triangles: the packing of parallelograms without recombination
// gives triangles: the quad finalization must not make quadrangles nobody
// asked for.

SetFactory("OpenCASCADE");
Box(1) = {0, 0, 0, 1, 1, 1};
Mesh.MeshSizeMax = 0.1;
Mesh.Algorithm = 9;
Mesh 2;
Printf("combined_triangles: %g quadrangles, %g triangles", Mesh.NbQuadrangles,
       Mesh.NbTriangles);
If(Mesh.NbQuadrangles || Mesh.NbTriangles == 0)
  Error("combined_triangles: %g quadrangles and %g triangles without recombination",
        Mesh.NbQuadrangles, Mesh.NbTriangles);
EndIf
