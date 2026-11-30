// combined_boundary_layer: a boundary layer field on a surface meshed with the
// packing of parallelograms: the layers must survive the quad finalization.

SetFactory("OpenCASCADE");
Rectangle(1) = {0, 0, 0, 2, 1};
Mesh.MeshSizeMax = 0.1;
Field[1] = BoundaryLayer;
Field[1].CurvesList = {1};
Field[1].Size = 0.005;
Field[1].Ratio = 1.3;
Field[1].Thickness = 0.05;
Field[1].Quads = 1;
BoundaryLayer Field = 1;

Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;
Mesh 2;
Printf("combined_boundary_layer: %g quadrangles, %g triangles, %g nodes",
       Mesh.NbQuadrangles, Mesh.NbTriangles, Mesh.NbNodes);
// 20 x 10 quadrangles without the layers, which add 20 per layer
If(Mesh.NbQuadrangles < 300)
  Error("combined_boundary_layer: %g quadrangles: the boundary layer is gone",
        Mesh.NbQuadrangles);
EndIf
If(Mesh.NbTriangles > 0.1 * Mesh.NbQuadrangles)
  Error("combined_boundary_layer: %g triangles for %g quadrangles",
        Mesh.NbTriangles, Mesh.NbQuadrangles);
EndIf
