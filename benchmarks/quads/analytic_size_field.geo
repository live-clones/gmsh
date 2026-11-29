// analytic_size_field: the plate with rotated rectangular holes and a size
// field of examples/boolean/full_quad.geo, meshed with the packing of
// parallelograms and its default options.
// Run: gmsh analytic_size_field.geo -2

SetFactory("OpenCASCADE");
Rectangle(1) = {0, 0, 0, 10, 10};
Rectangle(2) = {2, 4, 0, 2, 1};
Rectangle(3) = {5, 5, 0, 1, 2};
Rectangle(4) = {2, 6, 0, 1, 1};
Rectangle(5) = {7, 2, 0, 2, 2};
Rotate {{0, 0, 1}, {5, 5, 0}, Pi/4} { Surface{3}; }
Rotate {{0, 0, 1}, {2, 6, 0}, Pi/3} { Surface{4}; }
MeshSize{ PointsOf{ Surface{1}; } } = 1;
MeshSize{ PointsOf{ Surface{2:5}; } } = 0.1;
BooleanDifference{ Surface{1}; Delete; }{ Surface{2:5}; Delete; }

// sizes decreasing smoothly away from the boundaries
Field[1] = Extend;
Field[1].SurfacesList = {Surface{:}};
Field[1].SizeMax = 1;
Field[1].Ratio = 1.2;
Background Field = 1;

Mesh.MeshSizeExtendFromBoundary = 0;
Mesh.RandomSeed = 1;
Mesh.SaveAll = 1;
Mesh.SaveParametric = 1;

// A curve may be meshed with a single edge: the defaults impose at least two
// edges on a general curve and one per 60 degrees of a circle arc.
Mesh.MinCurveNodes = 2;
Mesh.MinCircleNodes = 2;

Mesh.Algorithm = 9; // PACK
Mesh.RecombineAll = 1;

// The automatic tests only look at the exit status: mesh here and check the
// result. (audit.py only reads the CAD: it strips the Mesh options, which
// skips this block.)
If(Mesh.RecombineAll)
  Mesh 2;
  nn = Mesh.NbNodes; nq = Mesh.NbQuadrangles; nt = Mesh.NbTriangles;
  Printf("analytic_size_field: %g quadrangles, %g triangles, minimum quality %g",
         nq, nt, Mesh.MinQuality);
  If(nq == 0)
    Error("analytic_size_field: no quadrangle");
  EndIf
  If(nt > 0.05 * nq)
    Error("analytic_size_field: %g triangles for %g quadrangles", nt, nq);
  EndIf
  If(Mesh.MinQuality <= 0)
    Error("analytic_size_field: invalid element (minimum quality %g)", Mesh.MinQuality);
  EndIf
EndIf
