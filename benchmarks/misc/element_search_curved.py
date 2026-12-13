import gmsh
import random
import sys

# The element found for a point of a coarse curved mesh contains the point: the
# Newton iterations that invert the transformation of a curved element do not
# converge for some points outside of it, and could stop at coordinates inside
# it, so that the search returned it with coordinates that do not map onto the
# point

gmsh.initialize(sys.argv)
gmsh.option.setNumber("General.Terminal", 0)
gmsh.option.setNumber("General.NumThreads", 1)

# a sphere in a sphere, meshed with large curved tetrahedra
gmsh.model.add("spheres")
gmsh.model.occ.addSphere(0, 0, 0, 1, 1)
gmsh.model.occ.addSphere(0, 0, 0, 2, 2)
gmsh.model.occ.fragment([(3, 2)], [(3, 1)])
gmsh.model.occ.synchronize()
gmsh.option.setNumber("Mesh.MeshSizeMax", 0.8)
gmsh.option.setNumber("Mesh.MeshSizeFromCurvature", 4)
gmsh.model.mesh.generate(3)
gmsh.model.mesh.setOrder(2)

random.seed(0)
errors = []
found = 0
for i in range(20000):
    p = [random.uniform(-2, 2) for k in range(3)]
    try:
        t, _, _, u, v, w = gmsh.model.mesh.getElementByCoordinates(
            p[0], p[1], p[2], 3, True)
    except Exception:
        continue  # (outside of the mesh)
    found += 1
    _, _, x = gmsh.model.mesh.getJacobian(t, [u, v, w])
    d = sum((x[k] - p[k])**2 for k in range(3))**0.5
    if d > 1e-6:
        errors.append("point %s found in element %d, at (%g, %g, %g), which "
                      "is %g away from it" % (p, t, u, v, w, d))

gmsh.finalize()

if not found:
    errors.append("no point found in the mesh")
if errors:
    print("\n".join(errors))
    sys.exit(1)
print("OK")
