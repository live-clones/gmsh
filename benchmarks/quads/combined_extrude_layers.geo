// combined_extrude_layers: structured extrusion (Layers, Recombine) of two
// surfaces meshed with the packing of parallelograms. The quad finalization
// runs after all the surfaces are meshed: the extruded curves and surfaces
// must match the final mesh of their sources, or the volumes cannot be
// extruded ("Could not find extruded vertex").
// (Was benchmarks/extrude/quasi_structured.geo with Mesh.Algorithm = 11.)

Point(1) = {0, 0, 0}; Point(2) = {3, 0, 0}; Point(3) = {3, 2, 0};
Point(4) = {0, 2, 0}; Point(5) = {1.5, 0, 0}; Point(6) = {1, 2, 0};
Line(1) = {1, 5}; Line(2) = {5, 2}; Line(3) = {2, 3}; Line(4) = {3, 6};
Line(5) = {6, 4}; Line(6) = {4, 1}; Line(7) = {5, 6};
Curve Loop(1) = {1, 7, 5, 6};
Plane Surface(1) = {1};
Curve Loop(2) = {2, 3, 4, -7};
Plane Surface(2) = {2};

Extrude{0, 0, -1}{ Surface{1, 2}; Layers{4}; Recombine; }

Mesh.MeshSizeMax = 0.25;
Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;
Mesh 3;

Printf("combined_extrude_layers: %g hexahedra, %g prisms, %g triangles",
       Mesh.NbHexahedra, Mesh.NbPrisms, Mesh.NbTriangles);
If(Mesh.NbHexahedra == 0)
  Error("combined_extrude_layers: no hexahedra created");
EndIf
If(Mesh.NbPrisms || Mesh.NbTriangles)
  Error("combined_extrude_layers: %g prisms and %g triangles left",
        Mesh.NbPrisms, Mesh.NbTriangles);
EndIf
