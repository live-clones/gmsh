// combined_full_quad_extrude: a plate with a hole meshed with quadrangles only
// (packing of parallelograms, Mesh.RecombinationAlgorithm = 3) and extruded in
// layers: hexahedra only.

SetFactory("OpenCASCADE");
Rectangle(1) = {0, 0, 0, 3, 2};
Disk(2) = {1.5, 1, 0, 0.5};
BooleanDifference{ Surface{1}; Delete; }{ Surface{2}; Delete; }
Extrude{0, 0, 1}{ Surface{1}; Layers{{2, 3}, {0.3, 1}}; Recombine; }

Mesh.MeshSizeMax = 0.2;
Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;
Mesh.RecombinationAlgorithm = 3;
Mesh 3;

Printf("combined_full_quad_extrude: %g hexahedra, %g prisms, %g quadrangles, %g triangles",
       Mesh.NbHexahedra, Mesh.NbPrisms, Mesh.NbQuadrangles, Mesh.NbTriangles);
If(Mesh.NbHexahedra == 0)
  Error("combined_full_quad_extrude: no hexahedra created");
EndIf
If(Mesh.NbPrisms || Mesh.NbTriangles || Mesh.NbTetrahedra)
  Error("combined_full_quad_extrude: %g prisms, %g triangles and %g tetrahedra left",
        Mesh.NbPrisms, Mesh.NbTriangles, Mesh.NbTetrahedra);
EndIf
