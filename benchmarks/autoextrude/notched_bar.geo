// a notched bar with countersunk holes, which is not a sweep
//
// automatic extrusion: no volume is a sweep, so the volume is meshed with
// tetrahedra (quadrangle-only surfaces would only add pyramids)

SetFactory("OpenCASCADE");
Merge "notched_bar.stp";

DefineConstant[
  size = {10, Min 1, Max 100, Step 1, Name "Parameters/Mesh size"}
];

Mesh.MeshSizeMax = size;

Extrude { Volume{:}; Recombine; }
