import sys
import numpy as np
import gmsh

# TEMPORARY-THEX: the 4 rules of the study of the THex quadrature, under their
# temporary names (src/numeric/THexTemporaryRules.h), on the 50 THex types:
#
# (a) every rule exists, its points are strictly inside [-1, 1]^3 and its
#     weights sum to 8;
# (b) the points and weights are those of the generated data
#     (THexTemporaryRules.cpp): the number of points of each level over the 50
#     types and two fingerprints, recorded from the build of the study;
# (c) on a type that is not a THex the names give an error.

# the THex types MSH_THEX_F1_1 ... MSH_THEX_F6_8 (src/common/GmshDefines.h)
THEX_TYPES = range(2000, 2050)
LEVELS = {
    # name: (points, sum of (u + 2 v + 3 w + k / 10)^2, sum of (k + 1) w^2)
    "TemporaryTHexA": (590, 8541.200197050428, 7557.740427509035),
    "TemporaryTHexB": (2860, 40535.32278997167, 1783.270198319958),
    "TemporaryTHexLA": (7316, 112032.98883870874, 810.2958487990545),
    "TemporaryTHexLB": (17881, 290276.6627656489, 422.90719948543057),
}
TOL = 1e-12

gmsh.initialize(sys.argv)
gmsh.option.setNumber("General.Terminal", 0)
errors = []

for name, (num, fa, fb) in LEVELS.items():
    n, a, b = 0, 0., 0.
    for k, etype in enumerate(THEX_TYPES):
        x, w = gmsh.model.mesh.getIntegrationPoints(etype, name)
        x = np.array(x).reshape(-1, 3)
        w = np.array(w)
        if not len(w):
            errors.append("%s: no rule on type %d" % (name, etype))
            continue
        if np.max(np.abs(x)) >= 1:
            errors.append("%s: a point outside on type %d" % (name, etype))
        if abs(np.sum(w) - 8) > TOL:
            errors.append("%s: weights summing to %.15g on type %d" %
                          (name, np.sum(w), etype))
        n += len(w)
        a += np.sum((x[:, 0] + 2 * x[:, 1] + 3 * x[:, 2] + 0.1 * k)**2)
        b += np.sum((k + 1) * w**2)
    if n != num or abs(a - fa) > TOL * fa or abs(b - fb) > TOL * fb:
        errors.append("%s: %d points, fingerprints %r %r instead of %d %r %r" %
                      (name, n, a, b, num, fa, fb))
    try:
        gmsh.model.mesh.getIntegrationPoints(5, name)
        errors.append("%s: no error on a hexahedron" % name)
    except Exception:
        pass

gmsh.finalize()
if errors:
    print("\n".join(errors))
    sys.exit(1)
print("OK")
