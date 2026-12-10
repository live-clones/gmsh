import itertools
import sys
import gmsh

# The 50 classes of THex (types 2000 ... 2049) against an independent
# computation of the classes of the 728 configurations of split faces:
#
# (a) the classes are the orbits of the configurations under the 24 rotations
#     of the cube, their representatives (the smallest configurations, the
#     states (s_0, ..., s_5) compared in lexicographic order) and sizes are
#     those below, in the order of the types; getElementProperties gives their
#     names;
# (b) createTHex on one hexahedron per configuration (a trihedron on each
#     split face, and the two tetrahedra of the split behind it) makes the THex
#     of the class of the configuration, its nodes those of the hexahedron
#     renumbered by the first rotation (in the order below) onto the
#     representative;
# (c) the edges and faces of the THex of each type are those of the hexahedron
#     with the diagonals of the split faces of the representative and their
#     triangles.

F1_1 = 2000  # MSH_THEX_F1_1
TRIHEDRON, TETRAHEDRON = 140, 4  # MSH_TRIH_4, MSH_TET_4
# the representatives (s_0, ..., s_5) and sizes of the classes
CLASSES = [
    ("F1.1", "000001", 12), ("F2.1", "000011", 6), ("F2.2", "000012", 6),
    ("F2.3", "000101", 24), ("F2.4", "000102", 12), ("F2.5", "000201", 12),
    ("F3.1", "000111", 24), ("F3.2", "000211", 24), ("F3.3", "000112", 12),
    ("F3.4", "000121", 12), ("F3.5", "000212", 12), ("F3.6", "000221", 12),
    ("F3.7", "010101", 8), ("F3.8", "010110", 24), ("F3.9", "010102", 24),
    ("F3.10", "010120", 8), ("F4.1", "001111", 12), ("F4.2", "001112", 12),
    ("F4.3", "001121", 12), ("F4.4", "010111", 24), ("F4.5", "010222", 12),
    ("F4.6", "011110", 12), ("F4.7", "010122", 24), ("F4.8", "010211", 12),
    ("F4.9", "011102", 12), ("F4.10", "001212", 6), ("F4.11", "001221", 3),
    ("F4.12", "002112", 3), ("F4.13", "010112", 24), ("F4.14", "010121", 24),
    ("F4.15", "010212", 24), ("F4.16", "011202", 24), ("F5.1", "011111", 24),
    ("F5.2", "011122", 24), ("F5.3", "011112", 24), ("F5.4", "011121", 24),
    ("F5.5", "011211", 24), ("F5.6", "012111", 24), ("F5.7", "011212", 12),
    ("F5.8", "011221", 12), ("F5.9", "012112", 12), ("F5.10", "012121", 12),
    ("F6.1", "111111", 4), ("F6.2", "111122", 4), ("F6.3", "111112", 24),
    ("F6.4", "111212", 12), ("F6.5", "111221", 6), ("F6.6", "112112", 6),
    ("F6.7", "121212", 2), ("F6.8", "121221", 6)]
# the nodes of the reference hexahedron, and its faces u = -1, u = +1, v = -1,
# v = +1, w = -1, w = +1 with their nodes at (s, t) = (0, 0), (1, 0), (0, 1),
# (1, 1): state 1 = split along nodes 0-3 of the face, state 2 along 1-2
COORDS = [(-1, -1, -1), (1, -1, -1), (1, 1, -1), (-1, 1, -1),
          (-1, -1, 1), (1, -1, 1), (1, 1, 1), (-1, 1, 1)]
FACES = [(0, 3, 4, 7), (1, 2, 5, 6), (0, 1, 4, 5),
         (3, 2, 7, 6), (0, 1, 3, 2), (4, 5, 7, 6)]
EDGES = [(0, 1), (0, 3), (0, 4), (1, 2), (1, 5), (2, 3),
         (2, 6), (3, 7), (4, 5), (4, 7), (5, 6), (6, 7)]
errors = []


def check(ok, what):
    if not ok:
        errors.append(what)


def det(M):
    return (M[0][0] * (M[1][1] * M[2][2] - M[1][2] * M[2][1]) -
            M[0][1] * (M[1][0] * M[2][2] - M[1][2] * M[2][0]) +
            M[0][2] * (M[1][0] * M[2][1] - M[1][1] * M[2][0]))


def rotations():
    # node i moves to the place of node m[i]; in the order of the study: axis
    # k to axis p[k] (p in lexicographic order), flipped if bit 2 - k of
    # `flips' is set
    out = []
    for p in itertools.permutations(range(3)):
        for flips in range(8):
            M = [[0] * 3 for _ in range(3)]
            for k in range(3):
                M[p[k]][k] = -1 if flips & (4 >> k) else 1
            if det(M) != 1:
                continue
            out.append([COORDS.index(tuple(
                sum(M[x][y] * c[y] for y in range(3)) for x in range(3)))
                for c in COORDS])
    return out


def diagonal(f, s):
    n = FACES[f]
    return {n[0], n[3]} if s == 1 else {n[1], n[2]}


def moved(states, m):
    out = [0] * 6
    for f, s in enumerate(states):
        if s:
            g = [set(n) for n in FACES].index({m[v] for v in FACES[f]})
            d = {m[v] for v in diagonal(f, s)}
            out[g] = 1 if d == diagonal(g, 1) else 2
    return tuple(out)


ROTATIONS = rotations()
check(len(ROTATIONS) == 24, "%d rotations" % len(ROTATIONS))
REPS = [tuple(int(c) for c in s) for _, s, _ in CLASSES]

# (a) the orbits
canonical = {}  # code: (class index, renumbering)
sizes = [0] * len(CLASSES)
for code in range(1, 3**6):
    states = tuple(code // 3**f % 3 for f in range(6))
    g = min(range(24), key=lambda g: (moved(states, ROTATIONS[g]), g))
    rep = moved(states, ROTATIONS[g])
    if rep not in REPS:
        errors.append("configuration %s: no class" % (states, ))
        continue
    k = REPS.index(rep)
    sizes[k] += 1
    renumbering = [0] * 8
    for i in range(8):
        renumbering[ROTATIONS[g][i]] = i
    canonical[code] = (k, renumbering)
check(sizes == [n for _, _, n in CLASSES], "class sizes %s" % sizes)

gmsh.initialize(["-noenv"])
gmsh.option.setNumber("General.Terminal", 0)
for k, (name, _, _) in enumerate(CLASSES):
    p = gmsh.model.mesh.getElementProperties(F1_1 + k)
    check((p[0], p[1], p[2], p[3], p[5]) == ("THex " + name, 3, 1, 8, 8) and
          list(p[4]) == [x for c in COORDS for x in c],
          "properties of type %d: %s" % (F1_1 + k, p))

# (b) one hexahedron per configuration, with tag `code'
v = gmsh.model.addDiscreteEntity(3)
node_tags, xyz, hexa, trih, tets = [], [], {}, [], []


def node(x):
    node_tags.append(len(node_tags) + 1)
    xyz.extend(x)
    return node_tags[-1]


for code in canonical:
    states = [code // 3**f % 3 for f in range(6)]
    o = (4 * (code % 9), 4 * (code // 9 % 9), 4 * (code // 81))
    n = [node([o[a] + (c[a] + 1) / 2 for a in range(3)]) for c in COORDS]
    hexa[code] = n
    for f, s in enumerate(states):
        if not s:
            continue
        a, b, c, d = FACES[f]  # (a, b, d, c) is a cycle
        trih.append([n[a], n[b], n[d], n[c]])
        apex = node([o[x] + (sum(COORDS[i][x] for i in FACES[f]) * 0.75 + 1) /
                     2 for x in range(3)])
        for t in ([a, b, d], [a, d, c]) if s == 1 else ([a, b, c], [b, d, c]):
            tets.append([n[i] for i in t] + [apex])
gmsh.model.mesh.addNodes(3, v, node_tags, xyz)
gmsh.model.mesh.addElementsByType(v, 5, list(hexa),
                                  [x for n in hexa.values() for x in n])
gmsh.model.mesh.addElementsByType(v, TRIHEDRON, [],
                                  [x for t in trih for x in t])
gmsh.model.mesh.addElementsByType(v, TETRAHEDRON, [],
                                  [x for t in tets for x in t])
gmsh.model.mesh.createTHex()

types = gmsh.model.mesh.getElementTypes(3)
check(sorted(types) == [TETRAHEDRON] + list(range(F1_1, F1_1 + 50)),
      "types after createTHex: %s" % list(types))
found = {}
for t in types:
    tags, nodes = gmsh.model.mesh.getElementsByType(t)
    n = len(nodes) // len(tags)
    for i, tag in enumerate(tags):
        found[tag] = (t, [int(x) for x in nodes[n * i:n * (i + 1)]])
for code, (k, r) in canonical.items():
    t, n = found.get(code, (None, None))
    check(t == F1_1 + k, "configuration %d: type %s, not %d" %
          (code, t, F1_1 + k))
    check(n == [hexa[code][r[i]] for i in range(8)],
          "configuration %d: nodes %s" % (code, n))
check(len(gmsh.model.mesh.getElementsByType(TETRAHEDRON)[0]) == len(tets),
      "tetrahedra changed")

# (c) the edges and faces of each type, on its first element
for k, rep in enumerate(REPS):
    t = F1_1 + k
    tags, nodes = gmsh.model.mesh.getElementsByType(t)
    if not len(tags):
        errors.append("no element of type %d" % t)
        continue
    n = list(nodes[:8])
    split = [f for f in range(6) if rep[f]]
    edges = {frozenset((n[a], n[b])) for a, b in EDGES}
    edges |= {frozenset(n[i] for i in diagonal(f, rep[f])) for f in split}
    e = gmsh.model.mesh.getElementEdgeNodes(t, -1, True)
    got = [frozenset(e[i:i + 2]) for i in range(0, 2 * len(edges), 2)]
    check(len(e) == 2 * len(edges) * len(tags) and set(got) == edges,
          "edges of type %d" % t)
    triangles = {frozenset(n[i] for i in diagonal(f, rep[f]) | {c})
                 for f in split for c in set(FACES[f]) - diagonal(f, rep[f])}
    quads = {frozenset(n[i] for i in FACES[f]) for f in range(6) if not rep[f]}
    for size, faces in [(3, triangles), (4, quads)]:
        e = gmsh.model.mesh.getElementFaceNodesByType(t, size, -1, True)
        got = [frozenset(e[i:i + size])
               for i in range(0, size * len(faces), size)]
        check(len(e) == size * len(faces) * len(tags) and set(got) == faces,
              "faces with %d nodes of type %d" % (size, t))

gmsh.finalize()

if errors:
    for e in errors[:20]:
        print("FAIL:", e)
    sys.exit(1)
print("OK")
