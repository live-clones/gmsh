// combined_compound: two surfaces of a box meshed as one (compound) with the
// packing of parallelograms, the others on their own; then the volume.

SetFactory("OpenCASCADE");
Box(1) = {0, 0, 0, 1, 1, 1};
Mesh.MeshSizeMax = 0.1;
Compound Surface{1, 5};

Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;
Mesh 2;
nq = Mesh.NbQuadrangles; nt = Mesh.NbTriangles;
Printf("combined_compound: %g quadrangles, %g triangles, minimum quality %g",
       nq, nt, Mesh.MinQuality);
If(nq < 400)
  Error("combined_compound: %g quadrangles", nq);
EndIf
If(nt > 0.05 * nq)
  Error("combined_compound: %g triangles for %g quadrangles", nt, nq);
EndIf
If(Mesh.MinQuality <= 0)
  Error("combined_compound: invalid element (minimum quality %g)", Mesh.MinQuality);
EndIf

Mesh 3;
If(Mesh.NbTetrahedra == 0 || Mesh.NbPyramids != Mesh.NbQuadrangles)
  Error("combined_compound: %g tetrahedra and %g pyramids for %g quadrangles",
        Mesh.NbTetrahedra, Mesh.NbPyramids, Mesh.NbQuadrangles);
EndIf

// meshed again: the same
Mesh 2;
If(Mesh.NbQuadrangles != nq || Mesh.NbTriangles != nt)
  Error("combined_compound: %g quadrangles and %g triangles, but %g and %g when meshed again",
        nq, nt, Mesh.NbQuadrangles, Mesh.NbTriangles);
EndIf
