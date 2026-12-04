// automatic extrusion of non-extrudable-1.stp: no volume is a sweep, so the volume is
// meshed with tetrahedra (quadrangle-only surfaces would only add pyramids)

SetFactory("OpenCASCADE");
Merge "non-extrudable-1.stp";

DefineConstant[
  size = {8, Min 0.8, Max 80, Step 0.8, Name "Parameters/Mesh size"}
];

Mesh.MeshSizeMax = size;

Extrude { Volume{:}; Recombine; }
