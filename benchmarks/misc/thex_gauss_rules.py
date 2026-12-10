import itertools
import sys
import numpy as np
import gmsh

# The Gauss rules of the THex (src/numeric/GaussQuadratureTHex.cpp): for the 50
# THex types (cut classes P1 to P10, see src/numeric/THex.h) and the plain
# hexahedron (P0), the orders 0 to 20 of "Gauss" and "CompositeGauss":
#
# (a) every point is strictly inside its piece, i.e. never on a kink plane of
#     the basis nor beyond it: inside one of the pieces, and the points of
#     each piece in one run (the rule lists its points piece by piece);
# (b) the weights sum to 8, the volume of [-1, 1]^3;
# (c) the rule of order n integrates exactly every monomial u^a v^b w^c,
#     a + b + c <= n, on one piece (and 0 on the others): on the first type of
#     each cut class (the others have the same pieces up to a rotation).
#
# The kink planes are found from the basis functions of the element (jumps of
# their gradients), the pieces and the exact integrals are computed here,
# independently of THex.cpp: the cells between the kink planes, those that are
# not affine images of a tetrahedron, of a pyramid with a parallelogram base or
# of a prism split into the cones from the center over their faces on the
# boundary of the cube (as THex.h describes them).

MAX_ORDER = 20
TOL_INSIDE = 1e-12  # smallest distance of a point to the boundary of its piece
TOL_EXACT = 1e-10  # error on the integral of a monomial (relative, see (c))

# the THex types MSH_THEX_F1_1 ... MSH_THEX_F6_8 (src/common/GmshDefines.h)
THEX_TYPES = range(2000, 2050)
# the cut class of each THex type THEX_TYPES[k] (see THex.h)
CUT_CLASS = [1, 1, 2, 3, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 6, 6, 3, 4, 4, 5, 5, 5,
             6, 6, 6, 7, 7, 7, 8, 8, 8, 8, 5, 6, 8, 8, 8, 8, 9, 9, 9, 9, 5, 6,
             8, 9, 9, 9, 10, 10]
# the cut classes by the number of kink planes and the numbers of pieces
# (tetrahedra, pyramids, prisms, hexahedra)
CUT_CLASS_OF_PIECES = {
    (0, 0, 0, 0, 1): 0, (1, 0, 0, 2, 0): 1, (2, 0, 0, 4, 0): 2,
    (2, 2, 2, 0, 0): 3, (3, 12, 2, 0, 0): 4, (3, 6, 0, 0, 0): 5,
    (3, 12, 0, 0, 0): 6, (4, 16, 2, 0, 0): 7, (4, 16, 0, 0, 0): 8,
    (5, 20, 0, 0, 0): 9, (6, 24, 0, 0, 0): 10}
TYPES = ["tet", "pyr", "pri", "hex"]

gmsh.initialize(sys.argv)
gmsh.option.setNumber("General.Verbosity", 1)
errors = []
tested = set()

# the 24 elementary tetrahedra (O, center of a face, 2 nodes of an edge of the
# face): every kink plane u_a = +-u_b is a union of their faces, every piece a
# union of them
O = np.zeros(3)
elementary = []  # (face, vertices)
for axis in range(3):
    for side in (-1, 1):
        c = np.zeros(3)
        c[axis] = side
        b, t = [x for x in range(3) if x != axis]
        nodes = []
        for s0, s1 in ((-1, -1), (1, -1), (1, 1), (-1, 1)):
            p = c.copy()
            p[b], p[t] = s0, s1
            nodes.append(p)
        for e in range(4):
            elementary.append((2 * axis + (side > 0),
                               np.array([O, c, nodes[e], nodes[(e + 1) % 4]])))


# the monomials u^a v^b w^c by degree: those of degree <= n are the first
# NUM[n]; each one (of degree d > 0) is PARENT (of degree d - 1) times VAR
EXPONENTS = [(a, b, d - a - b) for d in range(MAX_ORDER + 1)
             for a in range(d, -1, -1) for b in range(d - a, -1, -1)]
NUM = [(n + 1) * (n + 2) * (n + 3) // 6 for n in range(MAX_ORDER + 1)]
PARENT, VAR = [0], [0]
for a, b, c in EXPONENTS[1:]:
    i = 0 if a else 1 if b else 2
    e = [a, b, c]
    e[i] -= 1
    PARENT.append(EXPONENTS.index(tuple(e)))
    VAR.append(i)
PARENT, VAR = np.array(PARENT), np.array(VAR)


def monomials(X, n):
    # the values of the monomials of degree <= n (rows) at the points X
    V = np.empty((NUM[n], len(X)))
    V[0] = 1
    for d in range(1, n + 1):
        j = slice(NUM[d - 1], NUM[d])
        V[j] = V[PARENT[j]] * X.T[VAR[j]]
    return V


# the exact integrals of the monomials on the elementary tetrahedra (collapsed
# Gauss-Legendre rule with 13^3 points, exact up to degree 23)
g, gw = np.polynomial.legendre.leggauss(13)
g, gw = (g + 1) / 2, gw / 2
X1, X2, X3 = [a.ravel() for a in np.meshgrid(g, g, g, indexing="ij")]
W123 = np.einsum("i,j,k->ijk", gw, gw, gw).ravel() * (1 - X1)**2 * (1 - X2)
L = np.stack([X1, X2 * (1 - X1), X3 * (1 - X1) * (1 - X2)], axis=1)
exact = []
for f, V in elementary:
    J = (V[1:] - V[0]).T
    exact.append(monomials(V[0] + L @ J.T, MAX_ORDER) @
                 (W123 * abs(np.linalg.det(J))))


def facets(P):
    # the facets of the convex hull of the points P: (n, d), n.x <= d inside
    F = []
    for i, j, k in itertools.combinations(range(len(P)), 3):
        n = np.cross(P[j] - P[i], P[k] - P[i])
        if np.linalg.norm(n) < 1e-9:
            continue
        n /= np.linalg.norm(n)
        s = (P - P[i]) @ n
        if (s >= -1e-9).all():
            n = -n
        elif not (s <= 1e-9).all():
            continue
        d = n @ P[i]
        if not any(np.allclose(n, m) and abs(d - e) < 1e-9 for m, e in F):
            F.append((n, d))
    return F


def hull(P):
    # the vertices and the facets of the convex hull of the points P
    P = np.unique(np.round(np.array(P), 12), axis=0)
    F = facets(P)
    V = [p for p in P
         if np.linalg.matrix_rank(np.array(
             [n for n, d in F if abs(n @ p - d) < 1e-9])) == 3]
    return np.array(V), F


def hullVolume(V, F):
    vol, c = 0., V.mean(axis=0)
    for n, d in F:
        Q = np.array([p for p in V if abs(n @ p - d) < 1e-9])
        q0 = Q.mean(axis=0)
        e1 = Q[0] - q0
        e1 /= np.linalg.norm(e1)
        e2 = np.cross(n, e1)
        Q = Q[np.argsort(np.arctan2((Q - q0) @ e2, (Q - q0) @ e1))]
        area = sum(np.cross(Q[i] - q0, Q[(i + 1) % len(Q)] - q0) @ n
                   for i in range(len(Q))) / 2
        vol += area * (d - n @ c) / 3
    return vol


def affineType(V):
    # the type of a convex cell of vertices V if it is an affine image of a
    # reference element (pyramid: with a parallelogram base), else None
    if len(V) == 4:
        return "tet"
    if len(V) == 5:
        for apex in range(5):
            B = [V[i] for i in range(5) if i != apex]
            for p, q, r, s in ((0, 1, 2, 3), (0, 2, 1, 3), (0, 3, 1, 2)):
                if np.allclose(B[p] + B[q], B[r] + B[s]):
                    return "pyr"
    if len(V) == 6:
        for i, j in itertools.permutations(range(6), 2):
            T = [a for a in V
                 if any(np.allclose(a + V[j] - V[i], b) for b in V)]
            if len(T) == 3:
                return "pri"
    if len(V) == 8:
        return "hex"
    return None


def kinkPlanes(etype):
    # the planes u_a = s u_b across which the gradients of the basis jump
    planes = []
    for a, b in ((0, 1), (0, 2), (1, 2)):
        for s in (1, -1):
            n = np.zeros(3)
            n[a], n[b] = 1, -s
            n /= np.linalg.norm(n)
            p = np.zeros(3)
            p[a], p[b], p[3 - a - b] = 0.37, s * 0.37, -0.61
            pts = np.concatenate([p + 1e-5 * n, p - 1e-5 * n])
            _, G, _ = gmsh.model.mesh.getBasisFunctions(etype, pts.tolist(),
                                                        "GradLagrange")
            G = np.array(G).reshape(2, -1)
            if abs(G[0] - G[1]).max() > 1e-3:
                planes.append(n)
    return planes


def piecesOf(planes):
    # the pieces: (type, elementary tetrahedra, vertices, facets)
    cells = {}
    for i, (f, V) in enumerate(elementary):
        key = tuple(np.sign([n @ V.mean(axis=0) for n in planes]))
        cells.setdefault(key, []).append(i)
    pieces = []
    for cell in cells.values():
        V, F = hull([p for i in cell for p in elementary[i][1]])
        t = affineType(V)
        if t:
            parts = [(t, cell, V, F)]
        else:  # the cones from O over the faces on the boundary of the cube
            parts = []
            for f in range(6):
                tets = [i for i in cell if elementary[i][0] == f]
                if tets:
                    V, F = hull([p for i in tets for p in elementary[i][1]])
                    parts.append((affineType(V), tets, V, F))
        for t, tets, V, F in parts:
            if t is None or abs(hullVolume(V, F) - len(tets) / 3) > 1e-12:
                raise RuntimeError("wrong piece %s" % V.tolist())
            pieces.append((t, tets, V, F))
    return pieces


for etype in [gmsh.model.mesh.getElementType("Hexahedron", 1)] + \
        list(THEX_TYPES):
    name = gmsh.model.mesh.getElementProperties(etype)[0]
    planes = kinkPlanes(etype)
    pieces = piecesOf(planes)
    cut = CUT_CLASS_OF_PIECES.get(
        (len(planes),) + tuple(sum(p[0] == t for p in pieces) for t in TYPES))
    if etype != 5 and cut != CUT_CLASS[etype - THEX_TYPES[0]]:
        errors.append("%s: cut class P%s instead of P%d (THex.h)" %
                      (name, cut, CUT_CLASS[etype - THEX_TYPES[0]]))
        continue
    # the exact integrals of the monomials on the pieces, and the maxima of
    # their absolute values (bounds)
    E = [sum(exact[i] for i in tets) for t, tets, V, F in pieces]
    B = [monomials(abs(V).max(axis=0)[None], MAX_ORDER)[:, 0]
         for t, tets, V, F in pieces]
    for family in ("Gauss", "CompositeGauss"):
        for n in range(MAX_ORDER + 1):
            what = "P%d %s %s%d" % (cut, name, family, n)
            x, w = gmsh.model.mesh.getIntegrationPoints(etype, family + str(n))
            X, W = np.array(x).reshape(-1, 3), np.array(w)
            if not len(W):
                errors.append("%s: no points" % what)
                continue
            # (a) the margin of each point in each piece, its piece
            margin = np.array([np.min([d - X @ m for m, d in F], axis=0)
                               for t, tets, V, F in pieces]).T
            piece = margin.argmax(axis=1)
            out = margin.max(axis=1) <= TOL_INSIDE
            if out.any():
                errors.append("%s: %d of %d points not strictly inside a piece "
                              "(distance to its boundary %.3g)" %
                              (what, out.sum(), len(W),
                               margin.max(axis=1).min()))
            runs = 1 + np.count_nonzero(piece[1:] != piece[:-1])
            if runs != len(pieces) or len(set(piece)) != len(pieces):
                errors.append("%s: the points of the %d pieces in %d runs" %
                              (what, len(pieces), runs))
            # (b)
            if abs(W.sum() - 8) > 1e-12 * max(8, abs(W).sum()):
                errors.append("%s: sum of the weights %.17g" % (what, W.sum()))
            # (c), on the first type of each cut class; the error relative to
            # sum |w| max |m| + |integral of m| on the piece
            if (cut, family, n) in tested:
                continue
            tested.add((cut, family, n))
            worst = 0
            for k in range(len(pieces)):
                Vk = monomials(X[piece == k], n)
                Wk, Ek = W[piece == k], E[k][:NUM[n]]
                err = abs(np.einsum("ij,j", Vk, Wk) - Ek) / \
                    (abs(Wk).sum() * B[k][:NUM[n]] + abs(Ek))
                worst = max(worst, err.max())
            if worst > TOL_EXACT:
                errors.append("%s: not exact on the pieces up to degree %d "
                              "(relative error %.3g)" % (what, n, worst))

gmsh.finalize()

if errors:
    print("\n".join(errors))
    sys.exit(1)
print("OK")
