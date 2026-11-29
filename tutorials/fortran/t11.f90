! ------------------------------------------------------------------------------
!
!  Gmsh Fortran tutorial 11
!
!  Unstructured quadrangular meshes
!
! ------------------------------------------------------------------------------

program t11

use, intrinsic :: iso_c_binding
use gmsh

implicit none
type(gmsh_t) :: gmsh
type(gmsh_model_mesh_field_t) :: field
integer(c_int) :: ret, p1, p2, p3, p4, l1, l2, l3, l4, cl, pl
real(c_double), parameter :: lc = .15
character(len=GMSH_API_MAX_STR_LEN) :: cmd

call gmsh%initialize()

call gmsh%model%add("t11")

! We have seen in tutorials `t3.f90' and `t6.f90' that extruded and transfinite
! meshes can be "recombined" into quads, prisms or hexahedra. Unstructured
! meshes can be recombined in the same way. Let's define a simple geometry with
! an analytical mesh size field:

p1 = gmsh%model%geo%addPoint(-1.25d0, -.5d0, 0d0)
p2 = gmsh%model%geo%addPoint(+1.25d0, -.5d0, 0d0)
p3 = gmsh%model%geo%addPoint(+1.25d0, 1.25d0, 0d0)
p4 = gmsh%model%geo%addPoint(-1.25d0, 1.25d0, 0d0)

l1 = gmsh%model%geo%addLine(p1, p2)
l2 = gmsh%model%geo%addLine(p2, p3)
l3 = gmsh%model%geo%addLine(p3, p4)
l4 = gmsh%model%geo%addLine(p4, p1)

cl = gmsh%model%geo%addCurveLoop([l1, l2, l3, l4])
pl = gmsh%model%geo%addPlaneSurface([cl])

call gmsh%model%geo%synchronize()

ret = field%add("MathEval", 1)
call field%setString(1, "F", "0.01*(1.0+30.*(y-x*x)*(y-x*x) + (1-x)*(1-x))")
call field%setAsBackgroundMesh(1)

! To generate quadrangles instead of triangles, we can simply add
call gmsh%model%mesh%setRecombine(2, pl)

! If we'd had several surfaces, we could have used the global option
! "Mesh.RecombineAll":
!
! gmsh%option.setNumber("Mesh.RecombineAll", 1)

! The recombination can leave some triangles in the mesh. There are thus two
! families of strategies to generate quadrangles: quad-dominant ones, where a
! few triangles can remain, and full-quad ones, which only produce quadrangles.

! Quad-dominant meshes are obtained by recombining the triangles of an
! unstructured mesh, two by two. The default recombination algorithm is called
! "Blossom": it uses a minimum cost perfect matching algorithm to pair the
! triangles. More details about the algorithm can be found in the following
! paper: J.-F. Remacle, J. Lambrechts, B. Seny, E. Marchandise, A. Johnen and C.
! Geuzaine, "Blossom-Quad: a non-uniform quadrilateral mesh generator using a
! minimum cost perfect matching algorithm", International Journal for Numerical
! Methods in Engineering 89, pp. 1102-1119, 2012. Triangles are left where the
! pairs would lead to badly shaped quads.

! The quality of the quads depends on the triangulation that is recombined. Any
! 2D meshing algorithm can be used, but two of them are designed for the
! recombination. The "Frontal-Delaunay for quads" algorithm creates right
! triangles almost everywhere: J.-F. Remacle, F. Henrotte, T. Carrier-Baudouin,
! E. Bechet, E. Marchandise, C. Geuzaine and T. Mouton. A frontal Delaunay quad
! mesh generator using the L^inf norm. International Journal for Numerical
! Methods in Engineering, 94, pp. 494-512, 2013. Uncomment the following line to
! try it:
!
! call gmsh%option%setNumber("Mesh.Algorithm", 8d0)

! The "Packing of parallelograms" algorithm places the nodes along a cross field
! computed on the whole model, which follows the boundaries of the surfaces: the
! quads are aligned with the boundaries, on plane as well as on curved surfaces.
! With this algorithm the recombined mesh is also improved by a local
! optimization of the quads (see the `Mesh.PackOptimize' option). Uncomment the
! following line to try it:
!
! call gmsh%option%setNumber("Mesh.Algorithm", 9d0)

! As all the 2D algorithms, it can also be selected on some surfaces only:
!
! call gmsh%model%mesh%setAlgorithm(2, pl, 9)

! Full-quad meshes are obtained by subdividing a quad-dominant mesh: each quad
! is split into four quads, and each remaining triangle into three. The
! full-quad recombination algorithms do this surface by surface: each surface is
! meshed at twice the mesh size, on one node out of two of its bounding curves,
! recombined (with the simple algorithm or with Blossom), then subdivided. The
! result only contains quads, at the mesh size that was asked for. Uncomment the
! following line to try the full-quad algorithm:
!
! call gmsh%option%setNumber("Mesh.RecombinationAlgorithm", 2d0) ! or 3

! The full-quad algorithms can be combined with any 2D meshing algorithm
! (including the two above), on plane and curved surfaces, and next to
! transfinite or extruded meshes. They need an even number of elements on each
! curve, which Gmsh enforces when it meshes the curves; if you impose an odd
! number yourself (e.g. with a transfinite curve), the surfaces bounded by this
! curve are recombined without the subdivision, and Gmsh issues a warning.

! The other way to obtain a full-quad mesh is to subdivide the whole mesh once
! it is generated, with the `Mesh.SubdivisionAlgorithm' option. The elements are
! then half the size that was asked for:
!
! call gmsh%option%setNumber("Mesh.SubdivisionAlgorithm", 1d0)

call gmsh%model%mesh%generate(2)

! Note that you could also apply the recombination algorithm, the subdivision
! step and the optimization of the quads explicitly after meshing, as follows:
!
! call gmsh%model%mesh%generate(2)
! call gmsh%model%mesh%recombine()
! call gmsh%option%setNumber("Mesh.SubdivisionAlgorithm", 1d0)
! call gmsh%model%mesh%refine()
! call gmsh%model%mesh%optimize("OptimizeQuads")

! Launch the GUI to see the results:
call get_command(cmd)
if (index(cmd, "-nopopup") == 0) call gmsh%fltk%run()

call gmsh%finalize()

end program t11
