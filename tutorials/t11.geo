// -----------------------------------------------------------------------------
//
//  Gmsh GEO tutorial 11
//
//  Unstructured quadrangular meshes
//
// -----------------------------------------------------------------------------

// We have seen in tutorials `t3.geo' and `t6.geo' that extruded and transfinite
// meshes can be "recombined" into quads, prisms or hexahedra by using the
// "Recombine" keyword. Unstructured meshes can be recombined in the same
// way. Let's define a simple geometry with an analytical mesh size field:

Point(1) = {-1.25, -.5, 0}; Point(2) = {1.25, -.5, 0};
Point(3) = {1.25, 1.25, 0};  Point(4) = {-1.25, 1.25, 0};

Line(1) = {1, 2}; Line(2) = {2, 3};
Line(3) = {3, 4}; Line(4) = {4, 1};

Curve Loop(4) = {1, 2, 3, 4}; Plane Surface(100) = {4};

Field[1] = MathEval;
Field[1].F = "0.01*(1.0+30.*(y-x*x)*(y-x*x) + (1-x)*(1-x))";
Background Field = 1;

// To generate quadrangles instead of triangles, we can simply add

Recombine Surface{100};

// If we'd had several surfaces, we could have used `Recombine Surface {:};'.
// Yet another way would be to specify the global option "Mesh.RecombineAll =
// 1;".

// The recombination can leave some triangles in the mesh. There are thus two
// families of strategies to generate quadrangles: quad-dominant ones, where a
// few triangles can remain, and full-quad ones, which only produce quadrangles.

// Quad-dominant meshes are obtained by recombining the triangles of an
// unstructured mesh, two by two. The default recombination algorithm is called
// "Blossom": it uses a minimum cost perfect matching algorithm to pair the
// triangles. More details about the algorithm can be found in the following
// paper: J.-F. Remacle, J. Lambrechts, B. Seny, E. Marchandise, A. Johnen and
// C. Geuzaine, "Blossom-Quad: a non-uniform quadrilateral mesh generator using
// a minimum cost perfect matching algorithm", International Journal for
// Numerical Methods in Engineering 89, pp. 1102-1119, 2012. Triangles are left
// where the pairs would lead to badly shaped quads.

// The quality of the quads depends on the triangulation that is recombined. Any
// 2D meshing algorithm can be used, but two of them are designed for the
// recombination. The "Frontal-Delaunay for quads" algorithm (`Mesh.Algorithm =
// 8;') creates right triangles almost everywhere: J.-F. Remacle, F. Henrotte,
// T. Carrier-Baudouin, E. Bechet, E. Marchandise, C. Geuzaine and T. Mouton. A
// frontal Delaunay quad mesh generator using the L^inf norm. International
// Journal for Numerical Methods in Engineering, 94, pp. 494-512, 2013.

// The "Packing of parallelograms" algorithm (`Mesh.Algorithm = 9;') places the
// nodes along a cross field computed on the whole model, which follows the
// boundaries of the surfaces: the quads are aligned with the boundaries, on
// plane as well as on curved surfaces. With this algorithm the recombined mesh
// is also improved by a local optimization of the quads (see the
// `Mesh.PackOptimize' option).

// As all the 2D algorithms, it can also be selected on some surfaces only, with
// `MeshAlgorithm Surface{100} = 9;'.

// Full-quad meshes are obtained by subdividing a quad-dominant mesh: each quad
// is split into four quads, and each remaining triangle into three. The
// full-quad recombination algorithms do this surface by surface: each surface
// is meshed at twice the mesh size, on one node out of two of its bounding
// curves, recombined (with the simple algorithm or with Blossom), then
// subdivided. The result only contains quads, at the mesh size that was asked
// for. The simple one is `Mesh.RecombinationAlgorithm = 2;', the one with
// Blossom `Mesh.RecombinationAlgorithm = 3;'.

// The full-quad algorithms can be combined with any 2D meshing algorithm
// (including the two above), on plane and curved surfaces, and next to
// transfinite or extruded meshes. They need an even number of elements on each
// curve, which Gmsh enforces when it meshes the curves; if you impose an odd
// number yourself (e.g. with a transfinite curve), the surfaces bounded by this
// curve are recombined without the subdivision, and Gmsh issues a warning.

// The other way to obtain a full-quad mesh is to subdivide the whole mesh once
// it is generated, with the `Mesh.SubdivisionAlgorithm' option. The elements
// are then half the size that was asked for (`Mesh.SubdivisionAlgorithm = 1;').

// To compare these strategies, the 2D meshing algorithm, the recombination
// algorithm and the subdivision are defined here as ONELAB parameters (see
// `t3.geo'), which can be changed in the graphical user interface before
// meshing again:

DefineConstant[
  algorithm = {6, Choices{6 = "Frontal-Delaunay",
                          8 = "Frontal-Delaunay for quads",
                          9 = "Packing of parallelograms"},
    Name "Parameters/1Meshing algorithm"},
  recombination = {1, Choices{0 = "Simple", 1 = "Blossom",
                              2 = "Simple full-quad", 3 = "Blossom full-quad"},
    Name "Parameters/2Recombination algorithm"},
  subdivision = {0, Choices{0 = "None", 1 = "All quadrangles"},
    Name "Parameters/3Subdivision"}
];

Mesh.Algorithm = algorithm;
Mesh.RecombinationAlgorithm = recombination;
Mesh.SubdivisionAlgorithm = subdivision;

// Note that you could also apply the recombination algorithm, the subdivision
// step and the optimization of the quads explicitly after meshing, as follows:
