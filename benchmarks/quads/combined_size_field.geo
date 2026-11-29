// combined_size_field: a size field on a simple surface (a square: four
// corners, no hole). The mesh must follow it: a quad pattern meshing the
// square with a regular grid does not.

SetFactory("OpenCASCADE");
Rectangle(1) = {0, 0, 0, 1, 1};
Point(10) = {0.5, 0.5, 0};
Field[1] = Distance;
Field[1].PointsList = {10};
Field[2] = Threshold;
Field[2].InField = 1;
Field[2].SizeMin = 0.02;
Field[2].SizeMax = 0.1;
Field[2].DistMin = 0.1;
Field[2].DistMax = 0.4;
Background Field = 2;
Mesh.MeshSizeExtendFromBoundary = 0;
Mesh.MeshSizeFromPoints = 0;
Mesh.MeshSizeFromCurvature = 0;

Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;
Mesh 2;
Printf("combined_size_field: %g quadrangles, %g triangles", Mesh.NbQuadrangles,
       Mesh.NbTriangles);
// about 300 quadrangles for this field; a uniform mesh of size 0.1 has 100
If(Mesh.NbQuadrangles < 200)
  Error("combined_size_field: %g quadrangles: the size field is not followed",
        Mesh.NbQuadrangles);
EndIf
If(Mesh.NbTriangles > 0.05 * Mesh.NbQuadrangles)
  Error("combined_size_field: %g triangles for %g quadrangles", Mesh.NbTriangles,
        Mesh.NbQuadrangles);
EndIf
