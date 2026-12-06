// a long tube, in 4 quarters swept round the ring (the last one closes the
// cycle of copies: its target keeps the mesh of the first source)
//
// automatic extrusion: the volumes that are sweeps are meshed in layers, with
// prisms, or with hexahedra if their sources are meshed with quadrangles only
// (fullQuad = 1)

SetFactory("OpenCASCADE");
Merge "long_tube.stp";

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
