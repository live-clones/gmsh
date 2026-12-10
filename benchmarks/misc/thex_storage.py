import os
import sys
import tempfile
import gmsh

# The storage of the THex (GRegion::thexahedra, by MSH type) seen through the
# API, on THex added by hand (their nodes need not be a valid configuration):
#
# (a) the by-type functions (getElementTypes, getElements, getElementsByType,
#     getNodesByElementType, getElement) see each THex type on its own, with
#     its elements in their order, next to hexahedra, tetrahedra and prisms;
#     the statistics count the THex with the hexahedra;
# (b) the face and edge counts of the split topology;
# (c) reorderElements and removeElements on a THex type;
# (d) the MSH 4.1, 3.0 and 2.2 round trips, ASCII and binary, keep types, tags
#     and nodes (MSH 2.2 numbers the elements in the order it writes them, the
#     THex with the hexahedra: that of a mesh renumbered by gmsh here);
# (e) the other mesh formats refuse a mesh with THex;
# (f) reversing is refused and leaves the THex as they are; removeElements on a
#     volume, clear and remeshing leave no THex;
# (g) overlaps share the THex of the partitions (and do not delete them), and
#     createTHex refuses a mesh with overlaps.

F1_1, F6_8 = 2000, 2049  # MSH_THEX_F1_1, MSH_THEX_F6_8
errors = []


def check(ok, what):
    if not ok:
        errors.append(what)


def make_mesh():
    # nodes of a 3 x 3 x 3 grid, the 8 cells of volume 1 and 3 of volume 2
    n = 3
    tags, coords = [], []
    for k in range(n):
        for j in range(n):
            for i in range(n):
                tags.append(1 + i + n * j + n * n * k)
                coords += [i, j, k]

    def cell(i, j, k):
        c = [(0, 0, 0), (1, 0, 0), (1, 1, 0), (0, 1, 0),
             (0, 0, 1), (1, 0, 1), (1, 1, 1), (0, 1, 1)]
        return [1 + (i + a) + n * (j + b) + n * n * (k + d) for a, b, d in c]

    cells = [cell(i, j, k)
             for k in range(2) for j in range(2) for i in range(2)]
    v1 = gmsh.model.addDiscreteEntity(3)
    v2 = gmsh.model.addDiscreteEntity(3)
    gmsh.model.mesh.addNodes(3, v1, tags, coords)
    # volume 1: a hexahedron, a tetrahedron and THex of 3 types
    added = {v1: [(5, 101, cells[0]), (4, 102, cells[1][:4]),
                  (F1_1, 103, cells[2]), (F6_8, 104, cells[3]),
                  (2017, 105, cells[4]), (F1_1, 106, cells[5]),
                  (F6_8, 107, cells[6]), (F1_1, 108, cells[7])],
             v2: [(2017, 201, cells[0]), (2005, 202, cells[1]),
                  (6, 203, [cells[2][i] for i in (0, 1, 3, 4, 5, 7)])]}
    for v, elements in added.items():
        for t, tag, nodes in elements:
            gmsh.model.mesh.addElements(3, v, [t], [[tag]], [nodes])
    return added


def elements_of(added, v=None):
    # the expected (tags, nodes) by type, entity by entity, in order
    out = {}
    for w in sorted(added):
        if v is not None and w != v:
            continue
        for t, tag, nodes in added[w]:
            out.setdefault(t, ([], []))
            out[t][0].append(tag)
            out[t][1].extend(nodes)
    return out


def got_elements(dim, tag=-1):
    types, tags, nodes = gmsh.model.mesh.getElements(dim, tag)
    return {t: (list(e), list(n)) for t, e, n in zip(types, tags, nodes)}


gmsh.initialize(sys.argv)
gmsh.option.setNumber("General.Terminal", 0)
gmsh.model.add("thex_storage")
added = make_mesh()

# (a) by-type access
for v in [-1] + sorted(added):
    expected = elements_of(added, None if v < 0 else v)
    types = list(gmsh.model.mesh.getElementTypes(3, v))
    check(types == sorted(expected), "getElementTypes(3, %d): %s" % (v, types))
    check(got_elements(3, v) == expected, "getElements(3, %d)" % v)
    for t, (tags, nodes) in expected.items():
        e, n = gmsh.model.mesh.getElementsByType(t, v)
        check((list(e), list(n)) == (tags, nodes),
              "getElementsByType(%d, %d)" % (t, v))
        n, _, _ = gmsh.model.mesh.getNodesByElementType(t, v, False)
        check(list(n) == nodes, "getNodesByElementType(%d, %d)" % (t, v))
for v, elements in added.items():
    for t, tag, nodes in elements:
        got = gmsh.model.mesh.getElement(tag)
        check((got[0], list(got[1]), got[2], got[3]) == (t, nodes, 3, v),
              "getElement(%d)" % tag)
for t, name in [(F1_1, "THex F1.1"), (F6_8, "THex F6.8")]:
    p = gmsh.model.mesh.getElementProperties(t)
    check((p[0], p[1], p[2], p[3]) == (name, 3, 1, 8),
          "getElementProperties(%d): %s" % (t, p[:4]))
numbers = {t: len(e[0]) for t, e in elements_of(added).items()}
for option, n in [("Mesh.NbHexahedra",
                   sum(n for t, n in numbers.items() if t == 5 or t >= F1_1)),
                  ("Mesh.NbTetrahedra", numbers[4]),
                  ("Mesh.NbPrisms", numbers[6])]:
    check(gmsh.option.getNumber(option) == n, option)

# (b) faces and edges: each split face is 2 triangles and adds a diagonal
for t, (tags, _) in elements_of(added).items():
    if t < F1_1:
        continue
    ne = len(tags)
    _, sizes = gmsh.model.mesh.getElementFaceNodes(t)
    ntri, nquad = list(sizes).count(3), list(sizes).count(4)
    quad = gmsh.model.mesh.getElementFaceNodesByType(t, 4)
    edges = gmsh.model.mesh.getElementEdgeNodes(t)
    split = ntri // (2 * ne)
    check(ntri + nquad == len(sizes) and ntri == 2 * split * ne and
          nquad == (6 - split) * ne and split >= 1 and len(quad) == 4 * nquad,
          "faces of type %d: %d triangles, %d quadrangles" % (t, ntri, nquad))
    check(len(edges) == 2 * (12 + split) * ne, "edges of type %d" % t)

# (c) reorder and remove one THex type
tags = list(gmsh.model.mesh.getElementsByType(F1_1, 1)[0])
gmsh.model.mesh.reorderElements(F1_1, 1, [2, 0, 1])
check(list(gmsh.model.mesh.getElementsByType(F1_1, 1)[0]) ==
      [tags[2], tags[0], tags[1]], "reorderElements")
gmsh.model.mesh.reorderElements(F1_1, 1, [1, 2, 0])
gmsh.model.mesh.removeElements(3, 1, [104, 107])
check(F6_8 not in gmsh.model.mesh.getElementTypes(3, 1), "removeElements")
gmsh.model.mesh.addElements(3, 1, [F6_8], [[104, 107]],
                            [elements_of(added, 1)[F6_8][1]])
check(got_elements(3) == elements_of(added), "elements added back")

# (d) MSH round trips
gmsh.model.mesh.renumberElements()
before = {v: got_elements(3, v) for v in added}
tmp = tempfile.TemporaryDirectory()
for version in [4.1, 3.0, 2.2]:
    for binary in [0, 1]:
        name = os.path.join(tmp.name, "thex_%g_%d.msh" % (version, binary))
        gmsh.option.setNumber("Mesh.MshFileVersion", version)
        gmsh.option.setNumber("Mesh.Binary", binary)
        gmsh.write(name)
        gmsh.clear()
        gmsh.open(name)
        check({v: got_elements(3, v) for v in added} == before,
              "MSH %g round trip (binary %d)" % (version, binary))
gmsh.option.setNumber("Mesh.Binary", 0)

# (e) other formats
for ext in ["vtk", "vtu", "unv", "inp", "bdf", "mesh", "su2", "key", "neu"]:
    name = os.path.join(tmp.name, "thex." + ext)
    try:
        gmsh.write(name)
        errors.append("%s: no error" % ext)
    except Exception as e:
        check("THex can only be saved in the MSH format" in str(e),
              "%s: %s" % (ext, e))
    check(not os.path.exists(name), "%s: a file was written" % ext)
gmsh.write(os.path.join(tmp.name, "thex.stl"))  # no volume elements: allowed

# (f) reverse, remove, clear, remesh
kept = {t: e for t, e in got_elements(3, 2).items() if t >= F1_1}
try:
    gmsh.model.mesh.reverse([(3, 2)])
    errors.append("reverse: no error")
except Exception as e:
    check("Reversing a THex is not supported yet" in str(e), "reverse: %s" % e)
check({t: e for t, e in got_elements(3, 2).items() if t >= F1_1} == kept,
      "reverse changed the THex")
gmsh.model.mesh.removeElements(3, 1)
check(not len(gmsh.model.mesh.getElementTypes(3, 1)), "removeElements(3, 1)")
gmsh.model.mesh.clear()
check(not len(gmsh.model.mesh.getElementTypes(3)), "clear")
gmsh.model.add("remesh")
gmsh.model.occ.addBox(0, 0, 0, 1, 1, 1)
gmsh.model.occ.synchronize()
gmsh.model.mesh.generate(3)
nodes = gmsh.model.mesh.getNodes(3, 1, True)[0]
gmsh.model.mesh.addElements(3, 1, [F1_1], [[1000000]], [list(nodes[:8])])
check(F1_1 in gmsh.model.mesh.getElementTypes(3), "THex added")
gmsh.model.mesh.generate(3)
check(list(gmsh.model.mesh.getElementTypes(3)) == [4], "remeshing")

# (g) overlaps, on a grid of 4 x 4 x 4 hexahedra in 2 partitions, those of the
#     first partition replaced by THex
gmsh.model.add("overlaps")
n = 5
v = gmsh.model.addDiscreteEntity(3)
gmsh.model.mesh.addNodes(3, v, list(range(1, n**3 + 1)),
                         [x for k in range(n) for j in range(n)
                          for i in range(n) for x in (i, j, k)])
cells = []
for k in range(n - 1):
    for j in range(n - 1):
        for i in range(n - 1):
            cells += [1 + (i + a) + n * (j + b) + n * n * (k + d)
                      for a, b, d in [(0, 0, 0), (1, 0, 0), (1, 1, 0),
                                      (0, 1, 0), (0, 0, 1), (1, 0, 1),
                                      (1, 1, 1), (0, 1, 1)]]
gmsh.model.mesh.addElements(3, v, [5], [list(range(1, 65))], [cells])
gmsh.model.mesh.partition(2)
p = [w for _, w in gmsh.model.getEntities(3) if w != v][0]
_, tags, nodes = gmsh.model.mesh.getElements(3, p)
gmsh.model.mesh.removeElements(3, p, list(tags[0]))
gmsh.model.mesh.addElements(3, p, [F1_1], [list(tags[0])], [list(nodes[0])])
partitioned = gmsh.model.getEntities(3)
gmsh.model.mesh.createOverlaps(1)
overlaps = [w for _, w in gmsh.model.getEntities(3)
            if (3, w) not in partitioned]
check(any(F1_1 in gmsh.model.mesh.getElementTypes(3, w) for w in overlaps),
      "no THex in the overlaps")
with_overlaps = got_elements(3)
try:
    gmsh.model.mesh.createTHex()
    errors.append("createTHex with overlaps: no error")
except Exception as e:
    check("Making THex in a mesh with overlaps is not supported yet" in str(e),
          "createTHex with overlaps: %s" % e)
check(got_elements(3) == with_overlaps, "createTHex changed the mesh")
gmsh.clear()
gmsh.finalize()
tmp.cleanup()

if errors:
    for e in errors:
        print("FAIL:", e)
    sys.exit(1)
print("OK")
