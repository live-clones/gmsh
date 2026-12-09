// a long stepped shaft, in 8 pieces (one of which closes a cycle of copies: its
// target keeps the mesh of the first source)
//
// automatic extrusion: the volumes that are sweeps are meshed in layers, with
// prisms, or with hexahedra if their sources are meshed with quadrangles only
// (fullQuad = 1)

SetFactory("OpenCASCADE");
Merge "long_shaft.stp";

// glue the volumes: their touching surfaces are shared, and meshed once
Coherence;

DefineConstant[
  size = {8, Min 0.8, Max 80, Step 0.8, Name "Parameters/Mesh size"}
  fullQuad = {0, Choices{0, 1}, Name "Parameters/Full quad (hexahedra)"}
  sweepSize = {0, Min 0, Max 80, Step 0.8,
    Name "Parameters/Mesh size along the sweeps (0: mesh size)"}
];

Mesh.MeshSizeMax = size;
If(fullQuad)
  Mesh.Algorithm = "pack";
  Mesh.RecombineAll = 1;
  Mesh.RecombinationAlgorithm = "blossom-full-quad";
EndIf

If(sweepSize > 0)
  Extrude { Volume{:}; MeshSize{sweepSize}; Recombine; }
Else
  Extrude { Volume{:}; Recombine; }
EndIf
