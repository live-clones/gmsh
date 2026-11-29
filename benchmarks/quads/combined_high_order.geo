// combined_high_order: second order quadrangles on the mesh of the packing of
// parallelograms, on curved surfaces; then the quad optimizer called on the
// high-order mesh, which it must leave valid.

SetFactory("OpenCASCADE");
Cylinder(1) = {0, 0, 0, 0, 0, 1, 0.5};
Mesh.MeshSizeMax = 0.15;
Mesh.ElementOrder = 2;
Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;
Mesh 2;
nn = Mesh.NbNodes; nq = Mesh.NbQuadrangles;
Printf("combined_high_order: %g quadrangles, %g triangles, %g nodes, minimum quality %g",
       nq, Mesh.NbTriangles, nn, Mesh.MinQuality);
If(nq == 0 || Mesh.NbTriangles > 0.05 * nq)
  Error("combined_high_order: %g quadrangles and %g triangles", nq, Mesh.NbTriangles);
EndIf
// 9-node quadrangles: about 4 nodes per quadrangle
If(nn < 3.5 * nq)
  Error("combined_high_order: %g nodes for %g quadrangles: not second order", nn, nq);
EndIf
If(Mesh.MinQuality <= 0)
  Error("combined_high_order: invalid element (minimum quality %g)", Mesh.MinQuality);
EndIf
OptimizeMesh "OptimizeQuads";
If(Mesh.NbNodes < 3.5 * Mesh.NbQuadrangles || Mesh.MinQuality <= 0)
  Error("combined_high_order: %g nodes for %g quadrangles, minimum quality %g after OptimizeQuads",
        Mesh.NbNodes, Mesh.NbQuadrangles, Mesh.MinQuality);
EndIf
