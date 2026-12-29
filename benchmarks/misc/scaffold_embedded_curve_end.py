import gmsh
import math
import sys

# Frontal-Delaunay on the triangulation (Mesh.Algorithm 12) of a discrete
# surface folded flat on itself, a curve embedded along one of its folds: the
# free end of the curve, at the tip of the pocket, is in the mesh (it was left
# in no element: its two triangles, on the same three mesh nodes once the two
# sides of the curve are one, were both left out)

gmsh.initialize(sys.argv)
gmsh.option.setNumber("General.AbortOnError", 0)


# a sector of angle theta (degrees) and radius 1, in rings x nt triangles,
# folded flat along its bisector (the second half a hair above the first), the
# curve embedded along its first generatrix, from the arc to the apex
def pocket(theta, rings, nt, lift):
    gmsh.clear()

    def xyz(r, j):
        t = math.radians(theta) * (j % nt) / nt
        back = j % nt > nt // 2
        if back:
            t = math.radians(theta) - t
        return [r * math.cos(t), r * math.sin(t), lift * r if back else 0.]

    tag = lambda i, j: 1 if i == 0 else 2 + (i - 1) * nt + j % nt
    half = nt // 2
    for k, (i, j) in enumerate([(0, 0), (rings, 0), (rings, half)]):
        gmsh.model.addDiscreteEntity(0, k + 1)
        gmsh.model.mesh.addNodes(0, k + 1, [tag(i, j)], xyz(i / rings, j))
    curves = {1: (2, 3, [(rings, j) for j in range(half + 1)]),
              2: (3, 2, [(rings, j) for j in range(half, nt + 1)]),
              3: (2, 1, [(i, 0) for i in range(rings, -1, -1)])}
    on = set()
    for k, (a, b, pts) in curves.items():
        gmsh.model.addDiscreteEntity(1, k, [a, b])
        gmsh.model.mesh.addNodes(1, k, [tag(*p) for p in pts[1:-1]],
                                 [x for (i, j) in pts[1:-1]
                                  for x in xyz(i / rings, j)])
        gmsh.model.mesh.addElementsByType(
            k, 1, [], [tag(*p) for q in zip(pts[:-1], pts[1:]) for p in q])
        on.update(tag(*p) for p in pts)
    gmsh.model.addDiscreteEntity(2, 1, [1, 2])
    inner = [(i, j) for i in range(1, rings + 1) for j in range(nt)
             if tag(i, j) not in on]
    gmsh.model.mesh.addNodes(2, 1, [tag(*p) for p in inner],
                             [x for (i, j) in inner for x in xyz(i / rings, j)])
    triangles = []
    for j in range(nt):
        triangles += [1, tag(1, j), tag(1, j + 1)]
    for i in range(1, rings):
        for j in range(nt):
            a, b, c, d = tag(i, j), tag(i + 1, j), tag(i + 1, j + 1), tag(i, j + 1)
            triangles += [a, b, c, a, c, d]
    gmsh.model.mesh.addElementsByType(1, 2, [], triangles)
    gmsh.model.mesh.createGeometry()
    gmsh.model.mesh.embed(1, [3], 2, 1)


failed = []
cases = [(60, 8, 4, 0.001, 0.5, 0),  # two segments, triangles
         (30, 2, 4, 0.001, 0.25, 0),  # four segments
         (270, 8, 4, 0.05, 0.1, 0),  # ten segments
         (120, 4, 4, 0.05, 1., 0),  # one segment
         (194, 2, 6, 0.001, 1., 0),  # one segment
         (30, 2, 8, 0.05, 0.5, 1),  # quadrangles
         (30, 2, 6, 0.001, 1., 1),  # one segment, quadrangles
         (60, 4, 4, 0.05, 1., 1)]  # one segment, quadrangles
for theta, rings, nt, lift, size, recombine in cases:
    pocket(theta, rings, nt, lift)
    gmsh.option.setNumber("Mesh.Algorithm", 12)
    gmsh.option.setNumber("Mesh.MeshSizeMin", size)
    gmsh.option.setNumber("Mesh.MeshSizeMax", size)
    gmsh.option.setNumber("Mesh.RecombineAll", recombine)
    gmsh.model.mesh.generate(2)
    faces = []
    for t, tags, nodes in zip(*gmsh.model.mesh.getElements(2, 1)):
        n = gmsh.model.mesh.getElementProperties(t)[3]
        faces += [tuple(nodes[i:i + n]) for i in range(0, len(nodes), n)]
    end = gmsh.model.mesh.getNodes(0, 1)[0][0]
    edges = {}
    for f in faces:
        for k in range(len(f)):
            e = tuple(sorted((f[k], f[(k + 1) % len(f)])))
            edges[e] = edges.get(e, 0) + 1
    lines = gmsh.model.mesh.getElements(1, 3)[2][0]
    segments = [tuple(sorted(lines[i:i + 2])) for i in range(0, len(lines), 2)]
    what = "sector of %g degrees, %d x %d, size %g, %s" % (
        theta, rings, nt, size, "quadrangles" if recombine else "triangles")
    if not any(end in f for f in faces):
        failed.append("%s: the free end of the curve in no element" % what)
    bare = [s for s in segments if edges.get(s, 0) != 2]
    if bare:
        failed.append("%s: %d of the %d segments of the curve not on two "
                      "elements" % (what, len(bare), len(segments)))
    if len(set(tuple(sorted(f)) for f in faces)) != len(faces):
        failed.append("%s: elements on the same nodes" % what)

gmsh.finalize()

if failed:
    print("\n".join(failed))
    sys.exit(1)
print("OK (%d cases)" % len(cases))
