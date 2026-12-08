// a torus in 2 halves, cut by two sections; one of them is on the line where
// the toroidal surface closes (u = 0 or 2 pi), so that its curve has two
// images in the parameter plane of the surface, one for each half
//
// automatic extrusion: the volumes that are sweeps are meshed in layers, with
// prisms, or with hexahedra if their sources are meshed with quadrangles only
// (fullQuad = 1)

SetFactory("OpenCASCADE");

R = 11; r = 1;
Torus(1) = {0, 0, 0, R, r};
Disk(10) = {R, 0, 0, r};
Rotate {{1, 0, 0}, {R, 0, 0}, Pi / 2} { Surface{10}; }
Disk(11) = {-R, 0, 0, r};
Rotate {{1, 0, 0}, {-R, 0, 0}, Pi / 2} { Surface{11}; }
BooleanFragments{ Volume{1}; Delete; }{ Surface{10, 11}; Delete; }

DefineConstant[
  size = {0.5, Min 0.05, Max 5, Step 0.05, Name "Parameters/Mesh size"}
  fullQuad = {0, Choices{0, 1}, Name "Parameters/Full quad (hexahedra)"}
];

Mesh.MeshSizeMax = size;
If(fullQuad)
  Mesh.Algorithm = "pack";
  Mesh.RecombineAll = 1;
  Mesh.RecombinationAlgorithm = "blossom-full-quad";
EndIf

Extrude { Volume{:}; Recombine; }
