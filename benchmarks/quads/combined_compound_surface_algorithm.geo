// combined_compound_surface_algorithm: the packing of parallelograms and the
// recombination asked for the surfaces of a compound only: quadrangles on the
// compound, triangles of the default algorithm on the other surfaces.

SetFactory("OpenCASCADE");
Box(1) = {0, 0, 0, 1, 1, 1};
Mesh.MeshSizeMax = 0.1;
Compound Surface{1, 5};
MeshAlgorithm Surface{1, 5} = 9;
Recombine Surface{1, 5};

Mesh 2;
Printf("combined_compound_surface_algorithm: %g quadrangles, %g triangles",
       Mesh.NbQuadrangles, Mesh.NbTriangles);
// about 2 x 100 quadrangles and 4 x 250 triangles
If(Mesh.NbQuadrangles < 150 || Mesh.NbQuadrangles > 300)
  Error("combined_compound_surface_algorithm: %g quadrangles on the compound",
        Mesh.NbQuadrangles);
EndIf
If(Mesh.NbTriangles < 800 || Mesh.NbTriangles > 1600)
  Error("combined_compound_surface_algorithm: %g triangles on the four other surfaces",
        Mesh.NbTriangles);
EndIf
If(Mesh.MinQuality <= 0)
  Error("combined_compound_surface_algorithm: invalid element (minimum quality %g)",
        Mesh.MinQuality);
EndIf
