// combined_extrude_occ: the same with the OpenCASCADE kernel, on a surface with
// a hole and with layers of two different heights.

SetFactory("OpenCASCADE");
Rectangle(1) = {0, 0, 0, 3, 2};
Disk(2) = {1.5, 1, 0, 0.5};
BooleanDifference{ Surface{1}; Delete; }{ Surface{2}; Delete; }
Extrude{0, 0, 1}{ Surface{1}; Layers{{2, 3}, {0.3, 1}}; Recombine; }

Mesh.MeshSizeMax = 0.2;
Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;
Mesh 3;

Printf("combined_extrude_occ: %g hexahedra, %g prisms, %g quadrangles, %g triangles",
       Mesh.NbHexahedra, Mesh.NbPrisms, Mesh.NbQuadrangles, Mesh.NbTriangles);
If(Mesh.NbHexahedra == 0)
  Error("combined_extrude_occ: no hexahedra created");
EndIf
// a triangle of the source gives 5 prisms and its copy on the top
If(Mesh.NbPrisms != 5 * Mesh.NbTriangles / 2)
  Error("combined_extrude_occ: %g prisms for %g triangles on the source and the top",
        Mesh.NbPrisms, Mesh.NbTriangles);
EndIf
If(Mesh.NbTriangles > 0.05 * Mesh.NbQuadrangles)
  Error("combined_extrude_occ: %g triangles for %g quadrangles",
        Mesh.NbTriangles, Mesh.NbQuadrangles);
EndIf
