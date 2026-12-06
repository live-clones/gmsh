// combined_partial_remesh: meshing a model in several steps with the packing
// of parallelograms: twice in a row (the same mesh), one surface only, then
// the rest, then the volume. A cylinder: the curved surface has a seam, whose
// nodes are given to the surface by the quad finalization.

SetFactory("OpenCASCADE");
Cylinder(1) = {0, 0, 0, 0, 0, 1, 0.5};

Mesh.MeshSizeMax = 0.1;
Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;

Mesh 2;
nn = Mesh.NbNodes; nq = Mesh.NbQuadrangles; nt = Mesh.NbTriangles;
If(nq == 0 || nt > 0.05 * nq)
  Error("combined_partial_remesh: %g quadrangles and %g triangles", nq, nt);
EndIf
Mesh 2;
If(Mesh.NbNodes != nn || Mesh.NbQuadrangles != nq || Mesh.NbTriangles != nt)
  Error("combined_partial_remesh: %g nodes, %g quadrangles, %g triangles, but %g, %g, %g when meshed again",
        nn, nq, nt, Mesh.NbNodes, Mesh.NbQuadrangles, Mesh.NbTriangles);
EndIf

// the curved surface alone
Delete Meshes;
Hide { Surface{2, 3}; }
Mesh.MeshOnlyVisible = 1;
Mesh 2;
nq1 = Mesh.NbQuadrangles;
If(nq1 == 0 || nq1 >= nq || Mesh.NbTriangles > 0.05 * nq1)
  Error("combined_partial_remesh: %g quadrangles and %g triangles on the curved surface alone (%g on the model)",
        nq1, Mesh.NbTriangles, nq);
EndIf

// then everything, and the volume
Show { Surface{2, 3}; }
Mesh.MeshOnlyVisible = 0;
Mesh 2;
Mesh 3;
Printf("combined_partial_remesh: %g quadrangles, %g triangles, %g tetrahedra, %g pyramids",
       Mesh.NbQuadrangles, Mesh.NbTriangles, Mesh.NbTetrahedra, Mesh.NbPyramids);
If(Mesh.NbQuadrangles != nq || Mesh.NbTriangles != nt)
  Error("combined_partial_remesh: %g quadrangles and %g triangles when meshed in two steps, %g and %g in one",
        Mesh.NbQuadrangles, Mesh.NbTriangles, nq, nt);
EndIf
If(Mesh.NbTetrahedra == 0 || Mesh.NbPyramids != Mesh.NbQuadrangles)
  Error("combined_partial_remesh: %g tetrahedra and %g pyramids for %g quadrangles",
        Mesh.NbTetrahedra, Mesh.NbPyramids, Mesh.NbQuadrangles);
EndIf
