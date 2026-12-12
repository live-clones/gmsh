import gmsh, math, sys
gmsh.initialize([], readConfigFiles=False)
gmsh.option.setNumber('General.Verbosity', 2)
occ = gmsh.model.occ
# profile in the xz plane, from the open bottom (radius 0.25) to the apex on the axis
pts = [(0.25, 0, 0), (0.28, 0, 0.6), (0.75, 0, 1.6), (0.85, 0, 2.4), (0.6, 0, 3.2), (0.0, 0, 3.9)]
tags = [occ.addPoint(*p) for p in pts]
spl = occ.addBSpline(tags)
rev = occ.revolve([(1, spl)], 0, 0, 0, 0, 0, 1, 2 * math.pi)
surf = [e for e in rev if e[0] == 2]
holes = []
for k in range(4):
    a = math.pi / 2 * k + 0.0  # the first hole is centred on the seam
    holes.append((3, occ.addCylinder(0, 0, 2.55, 2 * math.cos(a), 2 * math.sin(a), 0, 0.42)))
out, _ = occ.cut(surf, holes)
occ.synchronize()
print(gmsh.model.getEntities(2))
gmsh.write(sys.argv[1])
gmsh.finalize()
