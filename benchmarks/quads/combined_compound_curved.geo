// combined_compound_curved: a fillet between two sides of a box, meshed as one
// surface with these two sides (a compound of a curved surface and two planes)
// with the packing of parallelograms; then the volume.

SetFactory("OpenCASCADE");
Box(1) = {0, 0, 0, 1, 1, 1};
Fillet{1}{1}{0.15}
Mesh.MeshSizeMax = 0.08;

// the fillet (along z, at x = y = 0) and the sides x = 0 and y = 0
together[] = {};
all[] = Surface{:};
For i In {0 : #all[] - 1}
  bb[] = BoundingBox Surface{all[i]};
  If(bb[3] < 0.16 || bb[4] < 0.16)
    together[] += all[i];
  EndIf
EndFor
If(#together[] != 3)
  Error("combined_compound_curved: %g surfaces found instead of 3", #together[]);
EndIf
Compound Surface{together[]};

Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;
Mesh 2;
Printf("combined_compound_curved: %g quadrangles, %g triangles, minimum quality %g",
       Mesh.NbQuadrangles, Mesh.NbTriangles, Mesh.MinQuality);
// about 150 quadrangles on each of the six sides
If(Mesh.NbQuadrangles < 700)
  Error("combined_compound_curved: %g quadrangles", Mesh.NbQuadrangles);
EndIf
If(Mesh.NbTriangles > 0.05 * Mesh.NbQuadrangles)
  Error("combined_compound_curved: %g triangles for %g quadrangles",
        Mesh.NbTriangles, Mesh.NbQuadrangles);
EndIf
If(Mesh.MinQuality <= 0)
  Error("combined_compound_curved: invalid element (minimum quality %g)",
        Mesh.MinQuality);
EndIf

Mesh 3;
If(Mesh.NbTetrahedra == 0 || Mesh.NbPyramids != Mesh.NbQuadrangles)
  Error("combined_compound_curved: %g tetrahedra and %g pyramids for %g quadrangles",
        Mesh.NbTetrahedra, Mesh.NbPyramids, Mesh.NbQuadrangles);
EndIf
