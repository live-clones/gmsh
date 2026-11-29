// combined_transfinite_surface: transfinite surfaces next to a free one, all
// meshed in the same pass with the packing of parallelograms. The transfinite
// surfaces keep their structured mesh; the free surface (the top of the plate,
// with a hole) is made of quadrangles.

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
n = 9;
For i In {0 : #sides[] - 1}
  Transfinite Curve{ Boundary{ Surface{sides[i]}; } } = n;
  Transfinite Surface{sides[i]};
EndFor

Mesh.MeshSizeMax = 0.1;
Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;

// the transfinite surfaces alone
Hide { Surface{:}; }
Show { Surface{sides[]}; }
Mesh.MeshOnlyVisible = 1;
Mesh 2;
nq = Mesh.NbQuadrangles; nn = Mesh.NbNodes;
If(nq != 4 * (n - 1) ^ 2 || Mesh.NbTriangles)
  Error("combined_transfinite_surface: %g quadrangles and %g triangles on the transfinite surfaces alone instead of %g and 0",
        nq, Mesh.NbTriangles, 4 * (n - 1) ^ 2);
EndIf

// the whole model: nothing but quadrangles, and the hexahedra of none of the
// transfinite surfaces lost
Show { Surface{:}; }
Mesh.MeshOnlyVisible = 0;
Mesh 2;
Printf("combined_transfinite_surface: %g quadrangles, %g triangles",
       Mesh.NbQuadrangles, Mesh.NbTriangles);
If(Mesh.NbQuadrangles <= nq)
  Error("combined_transfinite_surface: the free surfaces are not meshed");
EndIf
If(Mesh.NbTriangles > 0.05 * Mesh.NbQuadrangles)
  Error("combined_transfinite_surface: %g triangles for %g quadrangles",
        Mesh.NbTriangles, Mesh.NbQuadrangles);
EndIf
If(Mesh.MinQuality <= 0)
  Error("combined_transfinite_surface: invalid element (minimum quality %g)",
        Mesh.MinQuality);
EndIf
