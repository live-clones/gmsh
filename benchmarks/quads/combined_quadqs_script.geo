// combined_quadqs_script: a script written for the quasi-structured quad
// algorithm, which made quadrangles without Mesh.RecombineAll and half the
// mesh size asked for (it subdivided its mesh). Whatever replaces it, such a
// script should not silently give triangles.

SetFactory("OpenCASCADE");
Rectangle(1) = {0, 0, 0, 2, 1};
Disk(2) = {1, 0.5, 0, 0.25};
BooleanDifference{ Surface{1}; Delete; }{ Surface{2}; Delete; }
Mesh.MeshSizeMax = 0.1;
Mesh.Algorithm = 11;
Mesh 2;
Printf("combined_quadqs_script: %g quadrangles, %g triangles", Mesh.NbQuadrangles,
       Mesh.NbTriangles);
If(Mesh.NbQuadrangles == 0 || Mesh.NbTriangles > 0.05 * Mesh.NbQuadrangles)
  Error("combined_quadqs_script: %g quadrangles and %g triangles",
        Mesh.NbQuadrangles, Mesh.NbTriangles);
EndIf
