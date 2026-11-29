// combined_transfinite_volume: a transfinite box in a model meshed with the
// packing of parallelograms. The transfinite surfaces must be left alone by
// the quad finalization (patterns, optimizer), or the transfinite volume
// cannot be meshed anymore.

SetFactory("OpenCASCADE");
Box(1) = {0, 0, 0, 1, 1, 1};
n = 7;
Transfinite Curve{:} = n Using Progression 1.3;
Transfinite Surface{:};
Transfinite Volume{1};

Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;

Mesh 3;
Printf("combined_transfinite_volume: %g hexahedra, %g quadrangles",
       Mesh.NbHexahedra, Mesh.NbQuadrangles);
If(Mesh.NbQuadrangles != 6 * (n - 1) ^ 2)
  Error("combined_transfinite_volume: %g quadrangles instead of %g",
        Mesh.NbQuadrangles, 6 * (n - 1) ^ 2);
EndIf
If(Mesh.NbHexahedra != (n - 1) ^ 3)
  Error("combined_transfinite_volume: %g hexahedra instead of %g",
        Mesh.NbHexahedra, (n - 1) ^ 3);
EndIf
