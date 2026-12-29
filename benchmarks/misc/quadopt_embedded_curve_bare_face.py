import gmsh
import sys

# The quad optimizer on a face with no movable node (a mesh coarser than the
# face: every node on a curve) and a curve embedded inside it: the face is not
# re-meshed as the polygon of its boundary alone, which left the nodes of the
# curve in no element and its segment on none

gmsh.initialize(sys.argv)
gmsh.option.setNumber("General.AbortOnError", 0)

# a discrete unit square in 4 x 4 cells, a curve of one segment inside it
n = 4
tag = lambda i, j: i * (n + 1) + j + 1
xyz = lambda i, j: [i / n, j / n, 0]
corners = [(0, 0), (n, 0), (n, n), (0, n)]
for k, c in enumerate(corners):
    gmsh.model.addDiscreteEntity(0, k + 1)
    gmsh.model.mesh.addNodes(0, k + 1, [tag(*c)], xyz(*c))
sides = [[(i, 0) for i in range(n + 1)], [(n, j) for j in range(n + 1)],
         [(i, n) for i in range(n, -1, -1)], [(0, j) for j in range(n, -1, -1)]]
for k, side in enumerate(sides):
    gmsh.model.addDiscreteEntity(1, k + 1, [k + 1, (k + 1) % 4 + 1])
    gmsh.model.mesh.addNodes(1, k + 1, [tag(*p) for p in side[1:-1]],
                             [x for p in side[1:-1] for x in xyz(*p)])
    gmsh.model.mesh.addElementsByType(
        k + 1, 1, [], [tag(*p) for q in zip(side[:-1], side[1:]) for p in q])
ends = [(2, 1), (2, 2)]
for k, p in enumerate(ends):
    gmsh.model.addDiscreteEntity(0, 5 + k)
    gmsh.model.mesh.addNodes(0, 5 + k, [tag(*p)], xyz(*p))
gmsh.model.addDiscreteEntity(1, 5, [5, 6])
gmsh.model.mesh.addElementsByType(5, 1, [], [tag(*ends[0]), tag(*ends[1])])
gmsh.model.addDiscreteEntity(2, 1, [1, 2, 3, 4])
onCurves = set(p for side in sides for p in side) | set(ends)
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
gmsh.model.mesh.embed(1, [5], 2, 1)

gmsh.option.setNumber("Mesh.Algorithm", 12)
gmsh.option.setNumber("Mesh.MeshSizeMin", 2)
gmsh.option.setNumber("Mesh.MeshSizeMax", 2)
gmsh.option.setNumber("Mesh.RecombineAll", 1)
gmsh.model.mesh.generate(2)
gmsh.model.mesh.optimize("OptimizeQuads")

faces = []
for t, tags, nodes in zip(*gmsh.model.mesh.getElements(2, 1)):
    nn = gmsh.model.mesh.getElementProperties(t)[3]
    faces += [nodes[i:i + nn] for i in range(0, len(nodes), nn)]
a = gmsh.model.mesh.getNodes(0, 5)[0][0]
b = gmsh.model.mesh.getNodes(0, 6)[0][0]

gmsh.finalize()

failed = []
for x in (a, b):
    if not any(x in f for f in faces):
        failed.append("node %d of the curve in no element" % x)
on = sum(a in f and b in f for f in faces)
if on != 2:
    failed.append("the segment of the curve on %d elements" % on)
if failed:
    print("\n".join(failed))
    sys.exit(1)
print("OK (%d elements)" % len(faces))
