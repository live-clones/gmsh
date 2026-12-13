// A ring made of two pipes end to end, glued in a box. The second pipe starts
// at the end surface of the first one, whose curve is reversed in it:
// OpenCASCADE then sweeps this curve the other way round, and the pipe must
// still start at the surface itself (shared by the two pipes), with the ring
// leaving a hole in the box.

SetFactory("OpenCASCADE");

R = 1; r = 0.1;
Circle(1) = {0, 0, 0, R, 0, Pi};
Circle(2) = {0, 0, 0, R, Pi, 2 * Pi};
Wire(1) = {1}; Wire(2) = {2};
Disk(1) = {R, 0, 0, r};
Rotate {{1, 0, 0}, {R, 0, 0}, Pi / 2} { Surface{1}; }
e1() = Extrude { Surface{1}; } Using Wire {1};
e2() = Extrude { Surface{e1(0)}; } Using Wire {2};
Delete { Curve{1, 2}; }

Box(10) = {-2, -2, -1, 4, 4, 2};
BooleanFragments{ Volume{:}; Delete; }{ }

Mesh.MeshSizeMax = 0.1;
