// combined_surface_algorithm: the packing of parallelograms selected on one
// surface only (the others are meshed with triangles by the default
// algorithm), and the opposite: selected globally, with one surface left to
// another algorithm and not recombined.

SetFactory("OpenCASCADE");
Box(1) = {0, 0, 0, 1, 1, 1};
Mesh.MeshSizeMax = 0.1;

MeshAlgorithm Surface{1} = 9;
Recombine Surface{1};
Mesh 2;
Printf("combined_surface_algorithm: %g quadrangles, %g triangles",
       Mesh.NbQuadrangles, Mesh.NbTriangles);
If(Mesh.NbQuadrangles < 80 || Mesh.NbQuadrangles > 130)
  Error("combined_surface_algorithm: %g quadrangles on the surface meshed with the packing",
        Mesh.NbQuadrangles);
EndIf
If(Mesh.NbTriangles < 1000)
  Error("combined_surface_algorithm: %g triangles on the five other surfaces",
        Mesh.NbTriangles);
EndIf

// the packing on all the surfaces but one, which is not recombined either
Delete Meshes;
Mesh.Algorithm = 9;
MeshAlgorithm Surface{2} = 6;
Recombine Surface{3:6};
Mesh 2;
Printf("combined_surface_algorithm: %g quadrangles, %g triangles",
       Mesh.NbQuadrangles, Mesh.NbTriangles);
If(Mesh.NbTriangles < 200 || Mesh.NbTriangles > 500)
  Error("combined_surface_algorithm: %g triangles on the surface meshed with triangles",
        Mesh.NbTriangles);
EndIf
If(Mesh.NbQuadrangles < 400)
  Error("combined_surface_algorithm: %g quadrangles on the five other surfaces",
        Mesh.NbQuadrangles);
EndIf
