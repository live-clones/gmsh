// combined_extrude_geometry: built-in kernel, a box made by extruding a plane
// surface (the sides are ruled "Surface" entities, not planes), meshed with the
// packing of parallelograms.

Point(1) = {0, 0, 0}; Point(2) = {1, 0, 0}; Point(3) = {1, 1, 0}; Point(4) = {0, 1, 0};
Line(1) = {1, 2}; Line(2) = {2, 3}; Line(3) = {3, 4}; Line(4) = {4, 1};
Curve Loop(1) = {1, 2, 3, 4};
Plane Surface(1) = {1};
Extrude{0, 0, 1}{ Surface{1}; }

Mesh.MeshSizeMax = 0.1;
Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;
Mesh 2;

Printf("combined_extrude_geometry: %g quadrangles, %g triangles, minimum quality %g",
       Mesh.NbQuadrangles, Mesh.NbTriangles, Mesh.MinQuality);
If(Mesh.NbQuadrangles < 400)
  Error("combined_extrude_geometry: %g quadrangles", Mesh.NbQuadrangles);
EndIf
If(Mesh.NbTriangles > 0.05 * Mesh.NbQuadrangles)
  Error("combined_extrude_geometry: %g triangles for %g quadrangles",
        Mesh.NbTriangles, Mesh.NbQuadrangles);
EndIf
