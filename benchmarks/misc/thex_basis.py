import sys
import numpy as np
import gmsh

# The basis of the THex (src/numeric/THexBasis.cpp, see src/numeric/THex.h) on
# the 50 THex types, against the states of their representatives (hard-coded
# below, the table of THex.cpp):
#
# (a) N_i(node j) = delta_ij, and the partition of unity;
# (b) affine fields are reproduced, values and gradients;
# (c) the trace on a whole face is the bilinear one (Q1), the trace on a split
#     face is linear on each of its two triangles;
# (d) the functions are trilinear between the kink planes of the class (second
#     differences along the axes vanish on segments that cross none of them),
#     and every kink plane of the class is a kink.

# the THex types MSH_THEX_F1_1 ... MSH_THEX_F6_8 (src/common/GmshDefines.h)
THEX_TYPES = range(2000, 2050)
# the states of the faces u = -1, u = +1, v = -1, v = +1, w = -1, w = +1 of the
# representative of each class (0 whole, 1 or 2 split, see THex.h)
STATES = [
    [0, 0, 0, 0, 0, 1], [0, 0, 0, 0, 1, 1], [0, 0, 0, 0, 1, 2],
    [0, 0, 0, 1, 0, 1], [0, 0, 0, 1, 0, 2], [0, 0, 0, 2, 0, 1],
    [0, 0, 0, 1, 1, 1], [0, 0, 0, 2, 1, 1], [0, 0, 0, 1, 1, 2],
    [0, 0, 0, 1, 2, 1], [0, 0, 0, 2, 1, 2], [0, 0, 0, 2, 2, 1],
    [0, 1, 0, 1, 0, 1], [0, 1, 0, 1, 1, 0], [0, 1, 0, 1, 0, 2],
    [0, 1, 0, 1, 2, 0], [0, 0, 1, 1, 1, 1], [0, 0, 1, 1, 1, 2],
    [0, 0, 1, 1, 2, 1], [0, 1, 0, 1, 1, 1], [0, 1, 0, 2, 2, 2],
    [0, 1, 1, 1, 1, 0], [0, 1, 0, 1, 2, 2], [0, 1, 0, 2, 1, 1],
    [0, 1, 1, 1, 0, 2], [0, 0, 1, 2, 1, 2], [0, 0, 1, 2, 2, 1],
    [0, 0, 2, 1, 1, 2], [0, 1, 0, 1, 1, 2], [0, 1, 0, 1, 2, 1],
    [0, 1, 0, 2, 1, 2], [0, 1, 1, 2, 0, 2], [0, 1, 1, 1, 1, 1],
    [0, 1, 1, 1, 2, 2], [0, 1, 1, 1, 1, 2], [0, 1, 1, 1, 2, 1],
    [0, 1, 1, 2, 1, 1], [0, 1, 2, 1, 1, 1], [0, 1, 1, 2, 1, 2],
    [0, 1, 1, 2, 2, 1], [0, 1, 2, 1, 1, 2], [0, 1, 2, 1, 2, 1],
    [1, 1, 1, 1, 1, 1], [1, 1, 1, 1, 2, 2], [1, 1, 1, 1, 1, 2],
    [1, 1, 1, 2, 1, 2], [1, 1, 1, 2, 2, 1], [1, 1, 2, 1, 1, 2],
    [1, 2, 1, 2, 1, 2], [1, 2, 1, 2, 2, 1]]
NODES = np.array([[-1, -1, -1], [1, -1, -1], [1, 1, -1], [-1, 1, -1],
                  [-1, -1, 1], [1, -1, 1], [1, 1, 1], [-1, 1, 1]], float)
# the nodes of each face at (s, t) = (0, 0), (1, 0), (0, 1), (1, 1), the axis
# normal to the face and the axes of s and t
FACE_NODES = [[0, 3, 4, 7], [1, 2, 5, 6], [0, 1, 4, 5], [3, 2, 7, 6],
              [0, 1, 3, 2], [4, 5, 7, 6]]
FACE_AXES = [[0, 1, 2], [0, 1, 2], [1, 0, 2], [1, 0, 2], [2, 0, 1], [2, 0, 1]]
TOL = 1e-12

rng = np.random.default_rng(0)
gmsh.initialize(sys.argv)
gmsh.option.setNumber("General.Terminal", 0)
errors = []


def basis(etype, P):
    P = np.asarray(P, float).reshape(-1, 3)
    _, f, _ = gmsh.model.mesh.getBasisFunctions(etype, P.ravel(), "Lagrange")
    _, g, _ = gmsh.model.mesh.getBasisFunctions(etype, P.ravel(),
                                                "GradLagrange")
    return np.array(f).reshape(-1, 8), np.array(g).reshape(-1, 8, 3)


def q1(P):
    return np.prod((1 + P[:, None, :] * NODES[None, :, :]) / 2, axis=2)


def facePoints(f, n):
    P = rng.uniform(-1, 1, (n, 3))
    P[:, FACE_AXES[f][0]] = NODES[FACE_NODES[f][0]][FACE_AXES[f][0]]
    return P


def splitTrace(f, state, P):
    # the piecewise linear interpolation of the nodal values on the two
    # triangles of face f split as `state'
    s = (1 + P[:, FACE_AXES[f][1]]) / 2
    t = (1 + P[:, FACE_AXES[f][2]]) / 2
    fn = FACE_NODES[f]
    N = np.zeros((len(P), 8))
    for k in range(len(P)):
        if state == 1:  # diagonal (0, 0)-(1, 1)
            if s[k] > t[k]:
                lam = {fn[0]: 1 - s[k], fn[1]: s[k] - t[k], fn[3]: t[k]}
            else:
                lam = {fn[0]: 1 - t[k], fn[2]: t[k] - s[k], fn[3]: s[k]}
        else:  # diagonal (1, 0)-(0, 1)
            if s[k] + t[k] < 1:
                lam = {fn[0]: 1 - s[k] - t[k], fn[1]: s[k], fn[2]: t[k]}
            else:
                lam = {fn[3]: s[k] + t[k] - 1, fn[1]: 1 - t[k],
                       fn[2]: 1 - s[k]}
        for i, l in lam.items():
            N[k, i] = l
    return N


for k, etype in enumerate(THEX_TYPES):
    name = gmsh.model.mesh.getElementProperties(etype)[0]
    states = STATES[k]
    # (a)
    N, G = basis(etype, NODES)
    if np.max(np.abs(N - np.eye(8))) > TOL:
        errors.append("%s: N_i(node j) != delta_ij" % name)
    P = rng.uniform(-1, 1, (200, 3))
    N, G = basis(etype, P)
    if np.max(np.abs(N.sum(axis=1) - 1)) > TOL or \
       np.max(np.abs(G.sum(axis=1))) > TOL:
        errors.append("%s: no partition of unity" % name)
    # (b)
    for _ in range(3):
        c0, c = rng.normal(), rng.normal(size=3)
        fi = c0 + NODES @ c
        if np.max(np.abs(N @ fi - (c0 + P @ c))) > TOL or \
           np.max(np.abs(np.einsum("pid,i->pd", G, fi) - c)) > TOL:
            errors.append("%s: affine field not reproduced" % name)
    # (c)
    for f in range(6):
        P = facePoints(f, 50)
        N, _ = basis(etype, P)
        ref = q1(P) if not states[f] else splitTrace(f, states[f], P)
        if np.max(np.abs(N - ref)) > TOL:
            errors.append("%s: wrong trace on face %d (state %d)" %
                          (name, f, states[f]))
    # (d) the kink planes u_b = u_c (state 1) or u_b = -u_c (state 2)
    planes = set()
    for f in range(6):
        if states[f]:
            planes.add((FACE_AXES[f][1], FACE_AXES[f][2],
                        1 if states[f] == 1 else -1))
    h = 0.05
    X = rng.uniform(-1 + h, 1 - h, (300, 3))
    seen = set()
    for a in range(3):
        e = np.zeros(3)
        e[a] = h
        N0, _ = basis(etype, X)
        Np, _ = basis(etype, X + e)
        Nm, _ = basis(etype, X - e)
        d2 = np.max(np.abs(Np - 2 * N0 + Nm), axis=1)
        for i in range(len(X)):
            crossed = [p for p in planes if a in p[:2] and
                       ((X[i] - e)[p[0]] - p[2] * (X[i] - e)[p[1]]) *
                       ((X[i] + e)[p[0]] - p[2] * (X[i] + e)[p[1]]) < 0]
            if not crossed and d2[i] > TOL:
                errors.append("%s: kink off the kink planes at %s (axis %d)"
                              % (name, X[i], a))
                break
            if len(crossed) == 1 and d2[i] > 1e-6:
                seen.add(crossed[0])
    if seen != planes:
        errors.append("%s: kink planes %s not seen" %
                      (name, sorted(planes - seen)))

gmsh.finalize()
if errors:
    print("\n".join(errors[:50]))
    sys.exit(1)
print("OK")
