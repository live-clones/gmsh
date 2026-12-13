// Extruded (layered) meshes of the volumes that are sweeps of one of their
// surfaces to another (see examples/api/extrude_automatic.py)

SetFactory("OpenCASCADE");

// an L-shaped profile revolved by 120 degrees
Point(1) = {1, 0, 0}; Point(2) = {2, 0, 0}; Point(3) = {2, 0, 0.3};
Point(4) = {1.3, 0, 0.3}; Point(5) = {1.3, 0, 1}; Point(6) = {1, 0, 1};
Line(1) = {1, 2}; Line(2) = {2, 3}; Line(3) = {3, 4};
Line(4) = {4, 5}; Line(5) = {5, 6}; Line(6) = {6, 1};
Curve Loop(1) = {1:6}; Plane Surface(1) = {1};
Extrude {{0, 0, 1}, {0, 0, 0}, 2 * Pi / 3} { Surface{1}; }

// a square lofted to a smaller one, turned by 45 degrees
s = news; Rectangle(s) = {3, -1, 0, 2, 2};
Rectangle(s + 1) = {3.5, -0.5, 2, 1, 1};
Rotate {{0, 0, 1}, {4, 0, 2}, Pi / 4} { Surface{s + 1}; }
c1() = Boundary{ Surface{s}; }; c2() = Boundary{ Surface{s + 1}; };
ll = newll; Curve Loop(ll) = c1(); Curve Loop(ll + 1) = c2();
v = newv; ThruSections(v) = {ll, ll + 1};
Recursive Delete { Surface{s, s + 1}; }

// a cylinder, and a sphere, which is not a sweep
v = newv; Cylinder(v) = {7, 0, 0, 0, 0, 2, 0.5};
v = newv; Sphere(v) = {9, 0, 1, 0.5};

Mesh.MeshSizeMax = 0.1;

// all the volumes, 8 layers of prisms
Extrude { Volume{:}; Layers{8}; Recombine; }
