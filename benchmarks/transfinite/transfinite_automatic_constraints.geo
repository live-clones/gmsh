// automatic transfinite constraints (see mesh/setTransfiniteAutomatic in the
// API): two boxes meshed with hexahedra

SetFactory("OpenCASCADE");
Box(1) = {0, 0, 0, 1, 2, 3};
Box(2) = {1, 0, 0, 1, 2, 3};
Coherence;

Mesh.MeshSizeMax = 0.3;

// all the entities of the model; e.g. Transfinite { Volume{1}; } = {2.35, 0};
// for one volume, without recombination
Transfinite {};
