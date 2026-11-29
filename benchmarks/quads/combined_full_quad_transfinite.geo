// combined_full_quad_transfinite: quadrangles only (packing of parallelograms,
// Mesh.RecombinationAlgorithm = 3) next to transfinite surfaces. The numbers
// of nodes of the transfinite curves are those the user asked for: with an
// even number of elements the neighbours are meshed with quadrangles only;
// with an odd number they cannot be (a warning), and are recombined without
// the subdivision.

SetFactory("OpenCASCADE");
Box(1) = {0, 0, 0, 2, 1, 0.5};
Cylinder(2) = {1, 0.5, 0, 0, 0, 0.5, 0.2};
BooleanDifference{ Volume{1}; Delete; }{ Volume{2}; Delete; }

// the four sides of the plate
sides[] = {};
sides[] += Surface In BoundingBox{-1e-3, -1e-3, -1e-3, 1e-3, 1 + 1e-3, 0.5 + 1e-3};
sides[] += Surface In BoundingBox{2 - 1e-3, -1e-3, -1e-3, 2 + 1e-3, 1 + 1e-3, 0.5 + 1e-3};
sides[] += Surface In BoundingBox{-1e-3, -1e-3, -1e-3, 2 + 1e-3, 1e-3, 0.5 + 1e-3};
sides[] += Surface In BoundingBox{-1e-3, 1 - 1e-3, -1e-3, 2 + 1e-3, 1 + 1e-3, 0.5 + 1e-3};

Mesh.MeshSizeMax = 0.1;
Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;
Mesh.RecombinationAlgorithm = 3;

// 9 nodes then 8 nodes on each curve of the sides
For n In {9 : 8 : -1}
  For i In {0 : #sides[] - 1}
    Transfinite Curve{ Boundary{ Surface{sides[i]}; } } = n;
    Transfinite Surface{sides[i]};
  EndFor
  Mesh 2;
  Printf("combined_full_quad_transfinite: %g nodes on the transfinite curves: %g quadrangles, %g triangles, minimum quality %g",
         n, Mesh.NbQuadrangles, Mesh.NbTriangles, Mesh.MinQuality);
  If(Mesh.NbQuadrangles <= 4 * (n - 1) ^ 2)
    Error("combined_full_quad_transfinite: %g quadrangles", Mesh.NbQuadrangles);
  EndIf
  If(n == 9 && Mesh.NbTriangles)
    Error("combined_full_quad_transfinite: %g triangles", Mesh.NbTriangles);
  EndIf
  If(Mesh.NbTriangles > 0.05 * Mesh.NbQuadrangles)
    Error("combined_full_quad_transfinite: %g triangles for %g quadrangles",
          Mesh.NbTriangles, Mesh.NbQuadrangles);
  EndIf
  If(Mesh.MinQuality <= 0)
    Error("combined_full_quad_transfinite: invalid element (minimum quality %g)",
          Mesh.MinQuality);
  EndIf
EndFor
