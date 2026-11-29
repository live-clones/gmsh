// combined_compound: two surfaces of a box meshed as one (compound) with the
// packing of parallelograms.

SetFactory("OpenCASCADE");
Box(1) = {0, 0, 0, 1, 1, 1};
Mesh.MeshSizeMax = 0.1;
Compound Surface{1, 5};

Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;
Mesh 2;
Printf("combined_compound: %g quadrangles, %g triangles, minimum quality %g",
       Mesh.NbQuadrangles, Mesh.NbTriangles, Mesh.MinQuality);
If(Mesh.NbQuadrangles < 400)
  Error("combined_compound: %g quadrangles", Mesh.NbQuadrangles);
EndIf
If(Mesh.NbTriangles > 0.05 * Mesh.NbQuadrangles)
  Error("combined_compound: %g triangles for %g quadrangles", Mesh.NbTriangles,
        Mesh.NbQuadrangles);
EndIf
