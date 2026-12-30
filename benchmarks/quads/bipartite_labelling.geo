// Recombination by bipartite labelling: quadrangles only, on a plane surface
// with a hole and an embedded curve and on a cylinder

SetFactory("OpenCASCADE");
Rectangle(1) = {0, 0, 0, 4, 2};
Disk(2) = {1, 1, 0, 0.4};
BooleanDifference{ Surface{1}; Delete; }{ Surface{2}; Delete; }
p = newp; Point(p) = {2, 0.5, 0}; Point(p + 1) = {3, 1.5, 0};
l = newl; Line(l) = {p, p + 1};
Curve{l} In Surface{1};
Cylinder(1) = {6, 1, 0, 0, 0, 2, 0.7};

Mesh.MeshSizeMax = 0.15;
Mesh.RecombineAll = 1;
Mesh.RecombinationAlgorithm = 4;
