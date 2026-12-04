// automatic extrusion of 13.stp: the volumes that are sweeps are meshed in
// layers, with prisms, or with hexahedra if their sources are meshed with
// quadrangles only (fullQuad = 1)

SetFactory("OpenCASCADE");
Merge "13.stp";

// glue the volumes: their touching surfaces are shared, and meshed once
Coherence;

DefineConstant[
  size = {12, Min 1.2, Max 120, Step 1.2, Name "Parameters/Mesh size"}
  fullQuad = {0, Choices{0, 1}, Name "Parameters/Full quad (hexahedra)"}
];

Mesh.MeshSizeMax = size;
If(fullQuad)
  Mesh.Algorithm = "pack";
  Mesh.RecombineAll = 1;
  Mesh.RecombinationAlgorithm = "blossom-full-quad";
EndIf

Extrude { Volume{:}; Recombine; }
