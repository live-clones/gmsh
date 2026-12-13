// a channel with holes, which is not a sweep
//
// automatic extrusion: no volume is a sweep, so the volume is meshed with
// tetrahedra (quadrangle-only surfaces would only add pyramids)

SetFactory("OpenCASCADE");
Merge "channel_with_holes.stp";

DefineConstant[
  size = {8, Min 0.8, Max 80, Step 0.8, Name "Parameters/Mesh size"}
];

Mesh.MeshSizeMax = size;

Extrude { Volume{:}; Recombine; }
