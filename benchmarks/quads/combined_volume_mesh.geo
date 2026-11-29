// combined_volume_mesh: tetrahedra and pyramids on the quadrangles of the
// packing of parallelograms; then the quad optimizer called on its own while
// the model has a volume mesh: the volume mesh must go (or stay conforming).

SetFactory("OpenCASCADE");
Box(1) = {0, 0, 0, 1, 1, 1};
Cylinder(2) = {0.5, 0.5, 0, 0, 0, 1, 0.2};
BooleanDifference{ Volume{1}; Delete; }{ Volume{2}; Delete; }

Mesh.MeshSizeMax = 0.1;
Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;
Mesh 2;
Mesh 3;
Printf("combined_volume_mesh: %g quadrangles, %g triangles, %g tetrahedra, %g pyramids",
       Mesh.NbQuadrangles, Mesh.NbTriangles, Mesh.NbTetrahedra, Mesh.NbPyramids);
If(Mesh.NbTetrahedra == 0 || Mesh.NbPyramids != Mesh.NbQuadrangles)
  Error("combined_volume_mesh: %g tetrahedra and %g pyramids for %g quadrangles",
        Mesh.NbTetrahedra, Mesh.NbPyramids, Mesh.NbQuadrangles);
EndIf
If(Mesh.MinQuality <= 0)
  Error("combined_volume_mesh: invalid element (minimum quality %g)", Mesh.MinQuality);
EndIf

// surfaces recombined by another algorithm, a volume mesh, then the optimizer
Delete Meshes;
Mesh.Algorithm = 8;
Mesh 3;
OptimizeMesh "OptimizeQuads";
Printf("combined_volume_mesh: after OptimizeQuads, %g quadrangles, %g pyramids, %g tetrahedra",
       Mesh.NbQuadrangles, Mesh.NbPyramids, Mesh.NbTetrahedra);
If(Mesh.NbQuadrangles == 0)
  Error("combined_volume_mesh: no quadrangle after OptimizeQuads");
EndIf
If(Mesh.NbTetrahedra && Mesh.NbPyramids != Mesh.NbQuadrangles)
  Error("combined_volume_mesh: %g pyramids left on %g quadrangles after OptimizeQuads",
        Mesh.NbPyramids, Mesh.NbQuadrangles);
EndIf
