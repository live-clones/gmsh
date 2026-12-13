// Extruded (layered) meshes of OpenCASCADE pipes, along a wire, and offsets,
// along the normal of surfaces (see examples/api/pipe_offset_layers.py)

SetFactory("OpenCASCADE");

// a disk along a straight curve and an arc, in 10 layers, with prisms
Point(1) = {0, 0, 0}; Point(2) = {0, 0, 2}; Point(3) = {3, 0, 5};
Point(4) = {3, 0, 2};
Line(1) = {1, 2}; Circle(2) = {2, 4, 3};
Wire(1) = {1, 2};
Disk(1) = {0, 0, 0, 0.3};
Extrude { Surface{1}; Layers{10}; Recombine; } Using Wire {1}

// two rectangles sharing a curve, along a polyline, in two layers of 3 and 5
// elements (the first one ending at 30% of the length of the wire), with
// tetrahedra
p = newp; Point(p) = {5, 0, 0}; Point(p + 1) = {5, 0, 2}; Point(p + 2) = {6, 0, 3};
Point(p + 3) = {6, 1, 4};
l = newl; Line(l) = {p, p + 1}; Line(l + 1) = {p + 1, p + 2};
Line(l + 2) = {p + 2, p + 3};
w = newll; Wire(w) = {l, l + 1, l + 2};
Rectangle(11) = {4.75, -0.2, 0, 0.3, 0.4};
Rectangle(12) = {5.05, -0.2, 0, 0.3, 0.4};
s() = BooleanFragments{ Surface{11}; Delete; }{ Surface{12}; Delete; };
Extrude { Surface{s()}; Layers{{3, 5}, {0.3, 1}}; } Using Wire {w}

// points along an arc: curves with 10 elements
p = newp; Point(p) = {-5, 0, 0}; Point(p + 1) = {-2, 0, 0}; Point(p + 2) = {-2, 0, 3};
l = newl; Circle(l) = {p, p + 1, p + 2};
w = newll; Wire(w) = {l};
Point(p + 3) = {-4.7, 0, 0}; Point(p + 4) = {-5, 0.2, 0};
Extrude { Point{p + 3, p + 4}; Layers{10}; } Using Wire {w}

// two rectangles sharing a curve, offset by 0.1 in two layers, with prisms:
// they give two volumes sharing the surface of their common curve
r = news; Rectangle(r) = {0, -3, 0, 0.5, 0.6};
Rectangle(r + 1) = {0.5, -3, 0, 0.5, 0.6};
s() = BooleanFragments{ Surface{r}; Delete; }{ Surface{r + 1}; Delete; };
Extrude { Surface{s()}; Layers{{2, 4}, {0.2, 1}}; Recombine; } Using Normal {0.1}

// the side of a cylinder, offset inwards
v = newv; Cylinder(v) = {10, 0, 0, 0, 0, 1, 0.5};
f() = Boundary{ Volume{v}; };
Delete{ Volume{v}; Surface{f(1), f(2)}; }
Extrude { Surface{f(0)}; Layers{5}; Recombine; } Using Normal {-0.1}

// a sphere, offset outwards
v = newv; Sphere(v) = {13, 0, 0, 0.5};
f() = Boundary{ Volume{v}; };
Delete{ Volume{v}; }
Extrude { Surface{f(0)}; Layers{4}; Recombine; } Using Normal {0.1}

Mesh.MeshSizeMax = 0.1;
