// a tall plate, which is not a sweep
//
// automatic extrusion: no volume is a sweep, so the volume is meshed with
// tetrahedra (quadrangle-only surfaces would only add pyramids)

SetFactory("OpenCASCADE");
Merge "tall_plate.stp";

DefineConstant[
  size = {25, Min 2.5, Max 250, Step 2.5, Name "Parameters/Mesh size"}
];

Mesh.MeshSizeMax = size;

Extrude { Volume{:}; Recombine; }
