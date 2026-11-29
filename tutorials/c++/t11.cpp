// -----------------------------------------------------------------------------
//
//  Gmsh C++ tutorial 11
//
//  Unstructured quadrangular meshes
//
// -----------------------------------------------------------------------------

#include <set>
#include <gmsh.h>

int main(int argc, char **argv)
{
  gmsh::initialize();

  gmsh::model::add("t11");

  // We have seen in tutorials `t3.cpp' and `t6.cpp' that extruded and
  // transfinite meshes can be "recombined" into quads, prisms or
  // hexahedra. Unstructured meshes can be recombined in the same way. Let's
  // define a simple geometry with an analytical mesh size field:

  int p1 = gmsh::model::geo::addPoint(-1.25, -.5, 0);
  int p2 = gmsh::model::geo::addPoint(1.25, -.5, 0);
  int p3 = gmsh::model::geo::addPoint(1.25, 1.25, 0);
  int p4 = gmsh::model::geo::addPoint(-1.25, 1.25, 0);

  int l1 = gmsh::model::geo::addLine(p1, p2);
  int l2 = gmsh::model::geo::addLine(p2, p3);
  int l3 = gmsh::model::geo::addLine(p3, p4);
  int l4 = gmsh::model::geo::addLine(p4, p1);

  int cl = gmsh::model::geo::addCurveLoop({l1, l2, l3, l4});
  int pl = gmsh::model::geo::addPlaneSurface({cl});

  gmsh::model::geo::synchronize();

  gmsh::model::mesh::field::add("MathEval", 1);
  gmsh::model::mesh::field::setString(
    1, "F", "0.01*(1.0+30.*(y-x*x)*(y-x*x) + (1-x)*(1-x))");
  gmsh::model::mesh::field::setAsBackgroundMesh(1);

  // To generate quadrangles instead of triangles, we can simply add
  gmsh::model::mesh::setRecombine(2, pl);

  // If we'd had several surfaces, we could have used the global option
  // "Mesh.RecombineAll":
  //
  // gmsh::option::setNumber("Mesh.RecombineAll", 1);

  // The recombination can leave some triangles in the mesh. There are thus two
  // families of strategies to generate quadrangles: quad-dominant ones, where a
  // few triangles can remain, and full-quad ones, which only produce
  // quadrangles.

  // Quad-dominant meshes are obtained by recombining the triangles of an
  // unstructured mesh, two by two. The default recombination algorithm is
  // called "Blossom": it uses a minimum cost perfect matching algorithm to pair
  // the triangles. More details about the algorithm can be found in the
  // following paper: J.-F. Remacle, J. Lambrechts, B. Seny, E. Marchandise, A.
  // Johnen and C. Geuzaine, "Blossom-Quad: a non-uniform quadrilateral mesh
  // generator using a minimum cost perfect matching algorithm", International
  // Journal for Numerical Methods in Engineering 89, pp. 1102-1119, 2012.
  // Triangles are left where the pairs would lead to badly shaped quads.

  // The quality of the quads depends on the triangulation that is recombined.
  // Any 2D meshing algorithm can be used, but two of them are designed for the
  // recombination. The "Frontal-Delaunay for quads" algorithm creates right
  // triangles almost everywhere: J.-F. Remacle, F. Henrotte, T.
  // Carrier-Baudouin, E. Bechet, E. Marchandise, C. Geuzaine and T. Mouton. A
  // frontal Delaunay quad mesh generator using the L^inf norm. International
  // Journal for Numerical Methods in Engineering, 94, pp. 494-512, 2013.
  // Uncomment the following line to try it:
  //
  // gmsh::option::setNumber("Mesh.Algorithm", 8);

  // The "Packing of parallelograms" algorithm places the nodes along a cross
  // field computed on the whole model, which follows the boundaries of the
  // surfaces: the quads are aligned with the boundaries, on plane as well as on
  // curved surfaces. With this algorithm the recombined mesh is also improved
  // by a local optimization of the quads (see the `Mesh.PackOptimize' option).
  // Uncomment the following line to try it:
  //
  // gmsh::option::setNumber("Mesh.Algorithm", 9);

  // As all the 2D algorithms, it can also be selected on some surfaces only:
  //
  // gmsh::model::mesh::setAlgorithm(2, pl, 9);

  // Full-quad meshes are obtained by subdividing a quad-dominant mesh: each
  // quad is split into four quads, and each remaining triangle into three. The
  // full-quad recombination algorithms do this surface by surface: each surface
  // is meshed at twice the mesh size, on one node out of two of its bounding
  // curves, recombined (with the simple algorithm or with Blossom), then
  // subdivided. The result only contains quads, at the mesh size that was asked
  // for. Uncomment the following line to try the full-quad algorithm:
  //
  // gmsh::option::setNumber("Mesh.RecombinationAlgorithm", 2); // or 3

  // The full-quad algorithms can be combined with any 2D meshing algorithm
  // (including the two above), on plane and curved surfaces, and next to
  // transfinite or extruded meshes. They need an even number of elements on
  // each curve, which Gmsh enforces when it meshes the curves; if you impose an
  // odd number yourself (e.g. with a transfinite curve), the surfaces bounded
  // by this curve are recombined without the subdivision, and Gmsh issues a
  // warning.

  // The other way to obtain a full-quad mesh is to subdivide the whole mesh
  // once it is generated, with the `Mesh.SubdivisionAlgorithm' option. The
  // elements are then half the size that was asked for:
  //
  // gmsh::option::setNumber("Mesh.SubdivisionAlgorithm", 1);

  gmsh::model::mesh::generate(2);

  // Note that you could also apply the recombination algorithm, the subdivision
  // step and the optimization of the quads explicitly after meshing, as
  // follows:
  //
  // gmsh::model::mesh::generate(2);
  // gmsh::model::mesh::recombine();
  // gmsh::option::setNumber("Mesh.SubdivisionAlgorithm", 1);
  // gmsh::model::mesh::refine();
  // gmsh::model::mesh::optimize("OptimizeQuads");

  // Launch the GUI to see the results:
  std::set<std::string> args(argv, argv + argc);
  if(!args.count("-nopopup")) gmsh::fltk::run();

  gmsh::finalize();
  return 0;
}
