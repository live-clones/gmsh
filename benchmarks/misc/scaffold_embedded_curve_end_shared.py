import gmsh
import math
import sys

# Frontal-Delaunay on the triangulation (Mesh.Algorithm 12) of two discrete
# surfaces with the same embedded curve: the pocket of
# scaffold_embedded_curve_end.py (a sector folded flat on itself, the curve
# along one of its folds, its free end at the tip of the pocket, where the
# triangles of the pocket are left out) and a square the pocket meets along the
# curve only. The free end is in the elements of the square: the pocket is not
# repaired there (no free end given a fan of its own; the end left out of its
# mesh, and said), and no node is left in no element

gmsh.initialize(sys.argv)
gmsh.option.setNumber("General.AbortOnError", 0)


# the sector of angle theta (degrees) and radius 1 of the other test, in rings x
# nt triangles, folded flat along its bisector, the curve along its first
# generatrix from the arc to the apex; and the square x in [-1, 2], z in [-1, 1]
# of the plane y = 0, a grid of step 1 / rings whose nodes on the curve are
# those of the curve
def model(theta, rings, nt, lift):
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
    n = rings
    grid = {}

    def g(a, c):
        if c == 0 and 0 <= a <= n:
            return tag(a, 0)
        if (a, c) not in grid:
            grid[(a, c)] = 100000 + len(grid)
        return grid[(a, c)]

    X = lambda a, c: [a / n, 0., c / n]
    for k, (a, c) in enumerate([(-n, -n), (2 * n, -n), (2 * n, n), (-n, n)]):
        gmsh.model.addDiscreteEntity(0, 4 + k)
        gmsh.model.mesh.addNodes(0, 4 + k, [g(a, c)], X(a, c))
    sides = [[(a, -n) for a in range(-n, 2 * n + 1)],
             [(2 * n, c) for c in range(-n, n + 1)],
             [(a, n) for a in range(2 * n, -n - 1, -1)],
             [(-n, c) for c in range(n, -n - 1, -1)]]
    for k, pts in enumerate(sides):
        gmsh.model.addDiscreteEntity(1, 4 + k, [4 + k, 4 + (k + 1) % 4])
        gmsh.model.mesh.addNodes(1, 4 + k, [g(*p) for p in pts[1:-1]],
                                 [x for p in pts[1:-1] for x in X(*p)])
        gmsh.model.mesh.addElementsByType(
            4 + k, 1, [], [g(*p) for q in zip(pts[:-1], pts[1:]) for p in q])
    gmsh.model.addDiscreteEntity(2, 2, [4, 5, 6, 7])
    inside = [(a, c) for a in range(-n + 1, 2 * n) for c in range(-n + 1, n)
              if not (c == 0 and 0 <= a <= n)]
    gmsh.model.mesh.addNodes(2, 2, [g(*p) for p in inside],
                             [x for p in inside for x in X(*p)])
    triangles = []
    for a in range(-n, 2 * n):
        for c in range(-n, n):
            p, q, r, s = g(a, c), g(a + 1, c), g(a + 1, c + 1), g(a, c + 1)
            triangles += [p, q, r, p, r, s]
    gmsh.model.mesh.addElementsByType(2, 2, [], triangles)
    gmsh.model.mesh.createGeometry()
    gmsh.model.mesh.embed(1, [3], 2, 1)
    gmsh.model.mesh.embed(1, [3], 2, 2)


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
    model(theta, rings, nt, lift)
    gmsh.option.setNumber("Mesh.Algorithm", 12)
    gmsh.option.setNumber("Mesh.MeshSizeMin", size)
    gmsh.option.setNumber("Mesh.MeshSizeMax", size)
    gmsh.option.setNumber("Mesh.RecombineAll", recombine)
    # (the free ends given a fan are said at the verbosity of information)
    gmsh.option.setNumber("General.Verbosity", 5)
    gmsh.logger.start()
    gmsh.model.mesh.generate(2)
    log = gmsh.logger.get()
    gmsh.logger.stop()
    fans = [m for m in log if "given a fan of their own" in m]
    said = [m for m in log if m.startswith("Info") and "Surface 1: 1 free ends"
            in m and "left out of its mesh" in m]
    faces = []
    for s in (1, 2):
        for t, tags, nodes in zip(*gmsh.model.mesh.getElements(2, s)):
            k = gmsh.model.mesh.getElementProperties(t)[3]
            faces += [tuple(nodes[i:i + k]) for i in range(0, len(nodes), k)]
    end = gmsh.model.mesh.getNodes(0, 1)[0][0]
    used = set(v for f in faces for v in f)
    what = "sector of %g degrees, %d x %d, size %g, %s" % (
        theta, rings, nt, size, "quadrangles" if recombine else "triangles")
    if end not in used:
        failed.append("%s: the free end of the curve in no element" % what)
    unused = set(gmsh.model.mesh.getNodes()[0]) - used
    if unused:
        failed.append("%s: %d nodes in no element" % (what, len(unused)))
    if len(set(tuple(sorted(f)) for f in faces)) != len(faces):
        failed.append("%s: elements on the same nodes" % what)
    if fans:
        failed.append("%s: %s" % (what, "; ".join(fans)))
    if len(said) != 1:
        failed.append("%s: the free end left out of the pocket not said" % what)

gmsh.finalize()

if failed:
    print("\n".join(failed))
    sys.exit(1)
print("OK (%d cases)" % len(cases))
