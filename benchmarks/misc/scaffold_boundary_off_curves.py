import gmsh
import sys

# Frontal-Delaunay on the triangulation (Mesh.Algorithm 12) of a discrete
# surface whose triangulation has edges of its boundary on no curve: the defect
# is stated (an error) and the surface is meshed, instead of being left without
# elements

gmsh.initialize(sys.argv)
gmsh.option.setNumber("General.AbortOnError", 0)

# a square of 8 x 8 cells, its sides y = 0, x = 1 and y = 1 on three discrete
# curves, its side x = 0 on none
n = 8
tag = lambda i, j: i * (n + 1) + j + 1
xyz = lambda i, j: [i / n, j / n, 0]
corners = [(0, 0), (n, 0), (n, n), (0, n)]
for k, c in enumerate(corners):
    gmsh.model.addDiscreteEntity(0, k + 1)
    gmsh.model.mesh.addNodes(0, k + 1, [tag(*c)], xyz(*c))
sides = [[(i, 0) for i in range(n + 1)], [(n, j) for j in range(n + 1)],
         [(i, n) for i in range(n, -1, -1)]]
for k, side in enumerate(sides):
    gmsh.model.addDiscreteEntity(1, k + 1, [k + 1, k + 2])
    gmsh.model.mesh.addNodes(1, k + 1, [tag(*p) for p in side[1:-1]],
                             [x for p in side[1:-1] for x in xyz(*p)])
    gmsh.model.mesh.addElementsByType(
        k + 1, 1, [], [tag(*p) for q in zip(side[:-1], side[1:]) for p in q])
gmsh.model.addDiscreteEntity(2, 1, [1, 2, 3])
onCurves = set(p for side in sides for p in side)
inner = [(i, j) for i in range(n + 1) for j in range(n + 1)
         if (i, j) not in onCurves]
gmsh.model.mesh.addNodes(2, 1, [tag(*p) for p in inner],
                         [x for p in inner for x in xyz(*p)])
triangles = []
for i in range(n):
    for j in range(n):
        a, b, c, d = tag(i, j), tag(i + 1, j), tag(i + 1, j + 1), tag(i, j + 1)
        triangles += [a, b, c, a, c, d]
gmsh.model.mesh.addElementsByType(1, 2, [], triangles)
gmsh.model.mesh.createGeometry()

gmsh.option.setNumber("Mesh.Algorithm", 12)
gmsh.option.setNumber("Mesh.MeshSizeMin", 0.1)
gmsh.option.setNumber("Mesh.MeshSizeMax", 0.1)
gmsh.logger.start()
gmsh.model.mesh.generate(2)
errors = [m for m in gmsh.logger.get() if m.startswith("Error")]
elements = len(gmsh.model.mesh.getElementsByType(2, 1)[0])

gmsh.finalize()

failed = []
if not elements:
    failed.append("surface 1 left without elements")
if not errors:
    failed.append("no error stated for the boundary on no curve")
if failed:
    print("\n".join(failed))
    sys.exit(1)
print("OK (%d triangles, %s)" % (elements, errors[0]))
