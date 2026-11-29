// combined_default_size: a sphere and a torus meshed with the packing of
// parallelograms without any mesh size given: coarse meshes of periodic
// surfaces.

SetFactory("OpenCASCADE");
Sphere(1) = {0, 0, 0, 1};
Torus(2) = {4, 0, 0, 1, 0.3};

Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;
Mesh 2;
Printf("combined_default_size: %g quadrangles, %g triangles, minimum quality %g",
       Mesh.NbQuadrangles, Mesh.NbTriangles, Mesh.MinQuality);
If(Mesh.NbQuadrangles == 0)
  Error("combined_default_size: no quadrangle");
EndIf
If(Mesh.MinQuality <= 0)
  Error("combined_default_size: invalid element (minimum quality %g)", Mesh.MinQuality);
EndIf
