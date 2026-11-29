// combined_periodic: periodic surfaces meshed with the packing of
// parallelograms. The mesh of the slave is a copy of the mesh of its master:
// the quad finalization must keep them identical and keep the node
// correspondences (they are written with the mesh: a correspondence with a
// node that is gone is an error, at best).

SetFactory("OpenCASCADE");
Box(1) = {0, 0, 0, 1, 1, 1};
Cylinder(2) = {0.5, 0.5, 0.3, 0, 0, 0.4, 0.2};
BooleanDifference{ Volume{1}; Delete; }{ Volume{2}; Delete; }

bottom[] = Surface In BoundingBox{-1e-3, -1e-3, -1e-3, 1 + 1e-3, 1 + 1e-3, 1e-3};
top[] = Surface In BoundingBox{-1e-3, -1e-3, 1 - 1e-3, 1 + 1e-3, 1 + 1e-3, 1 + 1e-3};
left[] = Surface In BoundingBox{-1e-3, -1e-3, -1e-3, 1e-3, 1 + 1e-3, 1 + 1e-3};
right[] = Surface In BoundingBox{1 - 1e-3, -1e-3, -1e-3, 1 + 1e-3, 1 + 1e-3, 1 + 1e-3};
Periodic Surface{top[0]} = {bottom[0]} Translate{0, 0, 1};
Periodic Surface{right[0]} = {left[0]} Translate{1, 0, 0};

Mesh.MeshSizeMax = 0.07;
Mesh.Algorithm = 9;
Mesh.RecombineAll = 1;

Mesh 2;
Printf("combined_periodic: %g quadrangles, %g triangles", Mesh.NbQuadrangles,
       Mesh.NbTriangles);
If(Mesh.NbTriangles > 0.05 * Mesh.NbQuadrangles)
  Error("combined_periodic: %g triangles for %g quadrangles", Mesh.NbTriangles,
        Mesh.NbQuadrangles);
EndIf
// (the correspondences are checked when the mesh is written, which the
// automatic tests do)
