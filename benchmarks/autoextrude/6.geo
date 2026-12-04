// automatic extrusion of 6.stp: the volumes that are sweeps are meshed in
// layers, with prisms, or with hexahedra if their sources are meshed with
// quadrangles only (fullQuad = 1)

SetFactory("OpenCASCADE");
Merge "6.stp";

DefineConstant[
  size = {25, Min 2.5, Max 250, Step 2.5, Name "Parameters/Mesh size"}
  fullQuad = {0, Choices{0, 1}, Name "Parameters/Full quad (hexahedra)"}
];

Mesh.MeshSizeMax = size;
If(fullQuad)
  Mesh.Algorithm = "pack";
  Mesh.RecombineAll = 1;
  Mesh.RecombinationAlgorithm = "blossom-full-quad";
EndIf

Extrude { Volume{:}; Recombine; }
