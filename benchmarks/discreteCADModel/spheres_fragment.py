# N spheres in the unit box (10 < N < 1000, 100 by default), fragmented with it
# by the discrete CAD modeler and by OpenCASCADE: the times of the two kernels
# and the pieces they give. The spheres have random centers in the box and
# the same radius, their volumes summing to 30% of the box: they overlap each
# other and cross the faces of the box. Both kernels must give the same number
# of volumes, and split each sphere and the box into the same number of pieces.
#
# python3 spheres_fragment.py [N] [-seed s] [-kernel discrete|occ|both]
#   [gmsh options, e.g. -nt 8]
import gmsh
import math
import random
import sys
import time

n, seed, kernels, args = 100, 1, ["discrete", "occ"], [sys.argv[0]]
argv = sys.argv[1:]
i = 0
while i < len(argv):
    if argv[i] == "-seed":
        seed = int(argv[i + 1])
        i += 2
    elif argv[i] == "-kernel":
        kernels = ["discrete", "occ"] if argv[i + 1] == "both" else [argv[i + 1]]
        i += 2
    elif argv[i].isdigit():
        n = int(argv[i])
        i += 1
    else:
        args.append(argv[i])
        i += 1

rng = random.Random(seed)
radius = (0.3 * 3 / (4 * math.pi * n))**(1 / 3)
centers = [(rng.random(), rng.random(), rng.random()) for k in range(n)]

gmsh.initialize(args)
results = {}
for kernel in kernels:
    gmsh.clear()
    factory = gmsh.model.discrete if kernel == "discrete" else gmsh.model.occ
    t0 = time.perf_counter()
    box = factory.addBox(0, 0, 0, 1, 1, 1)
    spheres = [factory.addSphere(x, y, z, radius) for x, y, z in centers]
    t1 = time.perf_counter()
    out, outMap = factory.fragment([(3, box)], [(3, s) for s in spheres])
    t2 = time.perf_counter()
    factory.synchronize()
    t3 = time.perf_counter()
    results[kernel] = dict(
        times=(t1 - t0, t2 - t1, t3 - t2),
        entities=[len(gmsh.model.getEntities(dim)) for dim in range(4)],
        volumes=len([e for e in out if e[0] == 3]),
        pieces=[len(m) for m in outMap])
gmsh.finalize()

print("%d spheres of radius %g in the unit box, seed %d" % (n, radius, seed))
print("%-9s %9s %9s %12s %8s %9s %7s %7s" %
      ("kernel", "build", "fragment", "synchronize", "volumes", "surfaces",
       "curves", "points"))
for kernel, r in results.items():
    print("%-9s %8.3fs %8.3fs %11.3fs %8d %9d %7d %7d" %
          ((kernel, ) + r["times"] + (r["volumes"], ) +
           tuple(r["entities"][2::-1])))

if len(results) < 2:
    sys.exit(0)
d, o = results["discrete"], results["occ"]
errors = []
if d["volumes"] != o["volumes"]:
    errors.append("%d volumes instead of %d (OpenCASCADE)" %
                  (d["volumes"], o["volumes"]))
names = ["the box"] + ["sphere %d" % (k + 1) for k in range(n)]
for name, pd, po in zip(names, d["pieces"], o["pieces"]):
    if pd != po:
        errors.append("%s in %d pieces instead of %d (OpenCASCADE)" %
                      (name, pd, po))
print("fragment %.1f times slower than OpenCASCADE" %
      (d["times"][1] / o["times"][1]) if d["times"][1] > o["times"][1] else
      "fragment %.1f times faster than OpenCASCADE" %
      (o["times"][1] / d["times"][1]))
if errors:
    print("\n".join(errors))
    sys.exit(1)
print("OK")
