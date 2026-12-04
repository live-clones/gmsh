// a rocker arm (channel with lugs), in 18 pieces; its curved walls are swept
// through their thickness
//
// automatic extrusion: the volumes that are sweeps are meshed in layers, with
// prisms, or with hexahedra if their sources are meshed with quadrangles only
// (fullQuad = 1)

SetFactory("OpenCASCADE");
Merge "rocker_arm_2.stp";

// glue the volumes: their touching surfaces are shared, and meshed once
Coherence;

DefineConstant[
  size = {15, Min 1.5, Max 150, Step 1.5, Name "Parameters/Mesh size"}
  fullQuad = {0, Choices{0, 1}, Name "Parameters/Full quad (hexahedra)"}
];

Mesh.MeshSizeMax = size;
If(fullQuad)
  Mesh.Algorithm = "pack";
  Mesh.RecombineAll = 1;
  Mesh.RecombinationAlgorithm = "blossom-full-quad";
EndIf

Extrude { Volume{:}; Recombine; }
