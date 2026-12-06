// combined_threads: the same mesh with one and with four threads.

SetFactory("OpenCASCADE");
Box(1) = {0, 0, 0, 2, 2, 2};
Cylinder(2) = {1, 1, 0, 0, 0, 2, 0.5};
Cylinder(3) = {0, 1, 1, 2, 0, 0, 0.4};
BooleanDifference{ Volume{1}; Delete; }{ Volume{2, 3}; Delete; }

Mesh.MeshSizeMax = 0.12;
Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;

General.NumThreads = 1;
Mesh 2;
nn = Mesh.NbNodes; nq = Mesh.NbQuadrangles; nt = Mesh.NbTriangles;
q = Mesh.MinQuality;
General.NumThreads = 4;
Mesh 2;
Printf("combined_threads: %g nodes, %g quadrangles, %g triangles", nn, nq, nt);
If(Mesh.NbNodes != nn || Mesh.NbQuadrangles != nq || Mesh.NbTriangles != nt ||
   Mesh.MinQuality != q)
  Error("combined_threads: %g nodes, %g quadrangles, %g triangles, minimum quality %g with one thread but %g, %g, %g, %g with four",
        nn, nq, nt, q, Mesh.NbNodes, Mesh.NbQuadrangles, Mesh.NbTriangles, Mesh.MinQuality);
EndIf
If(nt > 0.05 * nq)
  Error("combined_threads: %g triangles for %g quadrangles", nt, nq);
EndIf
