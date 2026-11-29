// combined_full_quad: quadrangles only (Mesh.RecombinationAlgorithm = 2 and
// 3) on a model with plane and periodic surfaces (a cylinder, a piece of
// sphere), with the Frontal-Delaunay algorithm and with the packing of
// parallelograms: no triangle left, the size asked for (the surfaces are
// meshed at twice the size on one node out of two of their curves, recombined
// and subdivided), and pyramids on all the quadrangles in the volume mesh.

SetFactory("OpenCASCADE");
Box(1) = {0, 0, 0, 1, 1, 1};
Cylinder(2) = {0.5, 0.5, 0, 0, 0, 1, 0.2};
Sphere(3) = {1, 1, 1, 0.4};
BooleanDifference{ Volume{1}; Delete; }{ Volume{2, 3}; Delete; }
Mesh.MeshSizeMax = 0.05;
Mesh.MeshSizeMin = 0.05;
Mesh.RecombineAll = 1;

algorithms[] = {6, 9};
For a In {0 : 1}
  Mesh.Algorithm = algorithms[a];
  // the number of quadrangles of the plain recombination, for the size
  Mesh.RecombinationAlgorithm = 1;
  Mesh 2;
  nq = Mesh.NbQuadrangles;
  For r In {2 : 3}
    Mesh.RecombinationAlgorithm = r;
    Mesh 2;
    Printf("combined_full_quad: algorithm %g, recombination %g: %g quadrangles (%g with recombination 1), %g triangles, minimum quality %g",
           algorithms[a], r, Mesh.NbQuadrangles, nq, Mesh.NbTriangles, Mesh.MinQuality);
    If(Mesh.NbTriangles)
      Error("combined_full_quad: algorithm %g, recombination %g: %g triangles",
            algorithms[a], r, Mesh.NbTriangles);
    EndIf
    If(Mesh.NbQuadrangles < 0.7 * nq || Mesh.NbQuadrangles > 1.4 * nq)
      Error("combined_full_quad: algorithm %g, recombination %g: %g quadrangles, %g with recombination 1",
            algorithms[a], r, Mesh.NbQuadrangles, nq);
    EndIf
    If(Mesh.MinQuality <= 0)
      Error("combined_full_quad: algorithm %g, recombination %g: invalid element (minimum quality %g)",
            algorithms[a], r, Mesh.MinQuality);
    EndIf
  EndFor
EndFor

Mesh 3;
If(Mesh.NbTetrahedra == 0 || Mesh.NbPyramids != Mesh.NbQuadrangles)
  Error("combined_full_quad: %g tetrahedra and %g pyramids for %g quadrangles",
        Mesh.NbTetrahedra, Mesh.NbPyramids, Mesh.NbQuadrangles);
EndIf
