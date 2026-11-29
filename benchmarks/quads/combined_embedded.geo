// combined_embedded: a point and a curve embedded in a surface meshed with the
// packing of parallelograms: the surface is still made of valid
// quadrangles.

SetFactory("OpenCASCADE");
Rectangle(1) = {0, 0, 0, 2, 1};
Point(10) = {0.5, 0.5, 0};
Point(11) = {1.5, 0.3, 0}; Point(12) = {1.5, 0.7, 0};
Line(20) = {11, 12};
Point{10} In Surface{1};
Curve{20} In Surface{1};

Mesh.MeshSizeMax = 0.08;
Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;
Mesh 2;
Printf("combined_embedded: %g quadrangles, %g triangles, minimum quality %g",
       Mesh.NbQuadrangles, Mesh.NbTriangles, Mesh.MinQuality);
If(Mesh.NbQuadrangles < 250)
  Error("combined_embedded: %g quadrangles", Mesh.NbQuadrangles);
EndIf
If(Mesh.NbTriangles > 0.05 * Mesh.NbQuadrangles)
  Error("combined_embedded: %g triangles for %g quadrangles", Mesh.NbTriangles,
        Mesh.NbQuadrangles);
EndIf
If(Mesh.MinQuality <= 0)
  Error("combined_embedded: invalid element (minimum quality %g)", Mesh.MinQuality);
EndIf
