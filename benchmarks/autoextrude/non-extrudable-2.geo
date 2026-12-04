// automatic extrusion of non-extrudable-2.stp: no volume is a sweep, so the volume is
// meshed with tetrahedra (quadrangle-only surfaces would only add pyramids)

SetFactory("OpenCASCADE");
Merge "non-extrudable-2.stp";

DefineConstant[
  size = {25, Min 2.5, Max 250, Step 2.5, Name "Parameters/Mesh size"}
];

Mesh.MeshSizeMax = size;

Extrude { Volume{:}; Recombine; }
