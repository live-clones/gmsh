import os
import sys
import tempfile
import gmsh

# gmsh.model.mesh.createTHex() on a hex-dominant mesh of a ball split into 2
# partitions:
#
# (a) each hexahedron with a split face becomes a THex with the same tag, in
#     the same entity and partition, on the same 8 nodes renumbered by a
#     rotation of the hexahedron (same edges, same orientation); the other
#     elements are kept as they are;
# (b) the trihedra absorbed are one per split face, and none of those kept
#     has a hexahedron or a THex behind it;
# (c) the mesh stays conforming: each split face is a pair of triangles of
#     the elements on the other side;
# (d) a second call changes nothing;
# (e) high order, refinement and partitioning are refused, and leave the mesh
#     as it is;
# (f) unpartitioning moves the THex back to the volume;
# (g) the MSH 2.2 file of the partitioned mesh reads back with its THex (the
#     old partitioning is then not converted);
# (h) the same mesh made with Mesh.Recombine3DTHex has the THex of createTHex,
#     and createTHex refuses a mesh of order 2.

HEXAHEDRON, TRIHEDRON = 5, 140  # MSH_HEX_8, MSH_TRIH_4
F1_1, F6_8 = 2000, 2049  # MSH_THEX_F1_1, MSH_THEX_F6_8
# corners and edges of the reference hexahedron (MHexahedron)
CORNERS = [(-1, -1, -1), (1, -1, -1), (1, 1, -1), (-1, 1, -1),
           (-1, -1, 1), (1, -1, 1), (1, 1, 1), (-1, 1, 1)]
EDGES = [(0, 1), (0, 3), (0, 4), (1, 2), (1, 5), (2, 3),
         (2, 6), (3, 7), (4, 5), (4, 7), (5, 6), (6, 7)]
errors = []


def check(ok, what):
    if not ok:
        errors.append(what)


def is_thex(t):
    return F1_1 <= t <= F6_8


def make_mesh(partition=True):
    gmsh.model.occ.addSphere(0, 0, 0, 1)
    gmsh.model.occ.synchronize()
    for k, v in [("Mesh.Algorithm", 9), ("Mesh.Algorithm3D", 9),
                 ("Mesh.RecombineAll", 1), ("Mesh.Recombine3DAll", 1),
                 ("Mesh.Recombine3DPrisms", 1),
                 ("Mesh.Recombine3DPyramids", 1),
                 ("Mesh.Recombine3DLevel", 1),
                 ("Mesh.Recombine3DConformity", 2), ("Mesh.Smoothing", 3),
                 ("Mesh.MeshSizeExtendFromBoundary", 0),
                 ("Mesh.MeshSizeMin", 0.25), ("Mesh.MeshSizeMax", 0.25),
                 ("General.NumThreads", 1)]:
        gmsh.option.setNumber(k, v)
    gmsh.model.mesh.generate(3)
    if partition:
        gmsh.model.mesh.partition(2)


def counts():
    return {t: len(e) for t, e in volume_elements().items()}


def volume_elements():
    # {type: {tag: (entity, nodes)}}
    out = {}
    for _, v in gmsh.model.getEntities(3):
        types, tags, nodes = gmsh.model.mesh.getElements(3, v)
        for t, tt, nn in zip(types, tags, nodes):
            n = len(nn) // len(tt)
            for i, tag in enumerate(tt):
                out.setdefault(t, {})[tag] = (v, list(nn[n * i:n * (i + 1)]))
    return out


def partitions(path):
    # {(dimension, sorted nodes): (type, partition)} of the surface and volume
    # elements of a MSH 2.2 file (its nodes are numbered anew)
    gmsh.option.setNumber("Mesh.MshFileVersion", 2.2)
    gmsh.write(path)
    dims = {2: 2, 3: 2, 4: 3, 5: 3, 6: 3, 7: 3, TRIHEDRON: 3}
    dims.update({t: 3 for t in range(F1_1, F6_8 + 1)})
    out = {}
    with open(path) as f:
        lines = f.read().split("$Elements\n")[1].split("\n")
    for line in lines[1:int(lines[0]) + 1]:
        w = [int(x) for x in line.split()]
        if w[1] not in dims:
            continue
        tags, nodes = w[3:3 + w[2]], w[3 + w[2]:]
        out[(dims[w[1]], tuple(sorted(nodes)))] = (w[1], tags[3])
    return out


def faces(types, n):
    # the faces with n nodes of all the elements of the given types, as sets
    out = []
    for t in types:
        f = gmsh.model.mesh.getElementFaceNodesByType(t, n, -1, True)
        out += [frozenset(f[i:i + n]) for i in range(0, len(f), n)]
    return out


def check_conforming(when):
    # each face of a volume element is a face of another one, or of a surface
    # element of the boundary
    types = gmsh.model.mesh.getElementTypes(3)
    count = {}
    for f in faces(types, 3) + faces(types, 4):
        count[f] = count.get(f, 0) + 1
    boundary = set()
    for t in gmsh.model.mesh.getElementTypes(2):
        n = gmsh.model.mesh.getElementProperties(t)[3]
        _, nodes = gmsh.model.mesh.getElementsByType(t)
        boundary |= {frozenset(nodes[i:i + n])
                     for i in range(0, len(nodes), n)}
    bad = [f for f, c in count.items()
           if c > 2 or (c == 1 and f not in boundary)]
    check(not bad, "%d faces not conforming %s" % (len(bad), when))


def orientation(nodes, xyz):
    # sign of the Jacobian at the center of the trilinear hexahedron
    J = [[sum(c[a] * xyz[n][b] for c, n in zip(CORNERS, nodes))
          for b in range(3)] for a in range(3)]
    d = (J[0][0] * (J[1][1] * J[2][2] - J[1][2] * J[2][1]) -
         J[0][1] * (J[1][0] * J[2][2] - J[1][2] * J[2][0]) +
         J[0][2] * (J[1][0] * J[2][1] - J[1][1] * J[2][0]))
    return d > 0


def edges(nodes):
    return {frozenset((nodes[a], nodes[b])) for a, b in EDGES}


gmsh.initialize(["-noenv"])
gmsh.option.setNumber("General.Terminal", 0)
make_mesh()
tmp = tempfile.TemporaryDirectory()
check_conforming("before createTHex")
before = volume_elements()
part_before = partitions(os.path.join(tmp.name, "before.msh"))
gmsh.model.mesh.createTHex()
after = volume_elements()
part_after = partitions(os.path.join(tmp.name, "after.msh"))
tags, nodes, _ = gmsh.model.mesh.getNodes()
xyz = {t: nodes[3 * i:3 * i + 3] for i, t in enumerate(tags)}

# (a) THex: types, names, tags, entities, nodes, orientation
thex = {t: e for t, e in after.items() if is_thex(t)}
check(len(thex) >= 5, "only %d THex types" % len(thex))
check(not [t for t in after if t not in before and not is_thex(t)],
      "new element types")
for t in thex:
    name = gmsh.model.mesh.getElementProperties(t)[0]
    check(name.startswith("THex F"), "name of type %d: %s" % (t, name))
hexa = before[HEXAHEDRON]
thex_tags = [tag for e in thex.values() for tag in e]
check(len(thex_tags) == len(set(thex_tags)), "THex tags not unique")
check(sorted(thex_tags + list(after.get(HEXAHEDRON, {}))) == sorted(hexa),
      "THex and hexahedra are not the hexahedra of before")
for t, e in thex.items():
    for tag, (v, n) in e.items():
        if tag not in hexa:
            continue
        v0, n0 = hexa[tag]
        check(v == v0, "THex %d moved to entity %d" % (tag, v))
        check(edges(n) == edges(n0), "THex %d: not a rotation" % tag)
        check(orientation(n, xyz) == orientation(n0, xyz),
              "THex %d: orientation changed" % tag)
for t, e in after.items():
    if is_thex(t) or t == TRIHEDRON:
        continue
    check(all(before[t].get(tag) == x for tag, x in e.items()),
          "elements of type %d changed" % t)
    check(len(e) == len(before[t]) or t == HEXAHEDRON,
          "elements of type %d removed" % t)
# the THex in the partitions of the hexahedra, in the files
for k, (t, p) in part_after.items():
    t0, p0 = part_before.get(k, (None, None))
    check(p == p0 and (t == t0 or (is_thex(t) and t0 == HEXAHEDRON)),
          "element of type %d on nodes %s changed in the file" % (t, k[1]))
check(sum(is_thex(t) for t, p in part_after.values()) == len(thex_tags),
      "THex missing in the file")
check(len({p for t, p in part_after.values()}) == 2, "not 2 partitions")

# (b) trihedra
trih = after.get(TRIHEDRON, {})
check(all(before[TRIHEDRON].get(tag) == x for tag, x in trih.items()),
      "trihedra changed")
split = len(faces(thex, 3)) // 2
check(len(before[TRIHEDRON]) - len(trih) == split,
      "%d trihedra absorbed, %d split faces" %
      (len(before[TRIHEDRON]) - len(trih), split))
quads = set(faces([HEXAHEDRON] + list(thex), 4))
kept = faces([TRIHEDRON], 4) if trih else []
check(not [f for f in kept if f in quads],
      "a trihedron kept has a hexahedron behind it")

# (c) conformity
check_conforming("after createTHex")

# (d) a second call
gmsh.model.mesh.createTHex()
check(volume_elements() == after, "second createTHex changed the mesh")

# (e) refusals
for what, call, message in [
        ("setOrder(2)", lambda: gmsh.model.mesh.setOrder(2),
         "Elements of order 2 not available with THex"),
        ("refine()", gmsh.model.mesh.refine,
         "Refining a mesh with THex is not supported yet"),
        ("partition(3)", lambda: gmsh.model.mesh.partition(3),
         "Partitioning a mesh with THex is not supported yet")]:
    try:
        call()
        errors.append("%s: no error" % what)
    except Exception as e:
        check(message in str(e), "%s: %s" % (what, e))
    check(volume_elements() == after, "%s changed the mesh" % what)
check(gmsh.model.getNumberOfPartitions() == 2, "the partitions changed")

# (f) unpartitioning
gmsh.model.mesh.unpartition()
whole = volume_elements()
check(gmsh.model.getEntities(3) == [(3, 1)], "unpartitioned volumes")
check({t: {tag: x[1] for tag, x in e.items()} for t, e in whole.items()} ==
      {t: {tag: x[1] for tag, x in e.items()} for t, e in after.items()},
      "unpartitioning changed the elements")

# (g) the MSH 2.2 file read back (it has no trihedra, and new tags)
gmsh.open(os.path.join(tmp.name, "after.msh"))
check(counts() == {t: len(e) for t, e in after.items() if t != TRIHEDRON},
      "MSH 2.2 file read back")

# (h) Mesh.Recombine3DTHex, and order 2
gmsh.model.add("recombine")
gmsh.option.setNumber("Mesh.Recombine3DTHex", 1)
make_mesh(False)
check(counts() == {t: len(e) for t, e in after.items()},
      "Mesh.Recombine3DTHex: not the THex of createTHex")
check_conforming("with Mesh.Recombine3DTHex")
gmsh.option.setNumber("Mesh.Recombine3DTHex", 0)
gmsh.model.add("order2")
make_mesh(False)
gmsh.model.mesh.setOrder(2)
try:
    gmsh.model.mesh.createTHex()
    errors.append("createTHex of order 2: no error")
except Exception as e:
    check("the mesh must be of order 1" in str(e),
          "createTHex of order 2: %s" % e)
check(not [t for t in counts() if is_thex(t)], "THex of order 2")

gmsh.finalize()
tmp.cleanup()

if errors:
    for e in errors:
        print("FAIL:", e)
    sys.exit(1)
print("OK")
