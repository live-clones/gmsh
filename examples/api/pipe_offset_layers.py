import gmsh
import math
import sys

# Extruded (layered) meshes of OpenCASCADE pipes, along a wire, and offsets,
# along the normal of surfaces: each element of the source gives one element
# per layer (with 'recombine', prisms or hexahedra; without, tetrahedra)

gmsh.initialize(sys.argv)
gmsh.model.add("Pipes and offsets with layers")
occ = gmsh.model.occ

# the volumes, with their source surface, number of layers and (for the
# offsets) exact volume
volumes = []

# a disk along a straight curve and an arc, in 10 layers, with prisms
a, b = occ.addPoint(0, 0, 0), occ.addPoint(0, 0, 2)
w = occ.addWire([occ.addLine(a, b),
                 occ.addCircleArc(b, occ.addPoint(3, 0, 2), occ.addPoint(3, 0, 5))])
d = occ.addDisk(0, 0, 0, 0.3, 0.3)
out = occ.addPipe([(2, d)], w, "", [10], [], True)
volumes.append((out[1][1], d, 10, None))

# two rectangles sharing a curve, along a polyline, in two layers of 3 and 5
# elements (the first one ending at 30% of the length of the wire), with
# tetrahedra
p = [occ.addPoint(*x) for x in [(5, 0, 0), (5, 0, 2), (6, 0, 3), (6, 1, 4)]]
w = occ.addWire([occ.addLine(p[i], p[i + 1]) for i in range(3)])
r1 = occ.addRectangle(4.75, -0.2, 0, 0.3, 0.4)
r2 = occ.addRectangle(5.05, -0.2, 0, 0.3, 0.4)
_, m = occ.fragment([(2, r1)], [(2, r2)])
s = [m[0][0], m[1][0]]
out = occ.addPipe(s, w, "", [3, 5], [0.3, 1], False)
volumes += [(t, f[1], 8, None) for (dim, t), f in zip(
    [x for x in out if x[0] == 3], s)]

# points along an arc: curves with 10 elements
w = occ.addWire([occ.addCircleArc(occ.addPoint(-5, 0, 0), occ.addPoint(-2, 0, 0),
                                  occ.addPoint(-2, 0, 3))])
pts = [(0, occ.addPoint(-4.7, 0, 0)), (0, occ.addPoint(-5, 0.2, 0))]
curves = [t for dim, t in occ.addPipe(pts, w, "", [10]) if dim == 1]

# two rectangles sharing a curve, offset by 0.1 in two layers, with prisms:
# they give two volumes sharing the surface of their common curve
r1 = occ.addRectangle(0, -3, 0, 0.5, 0.6)
r2 = occ.addRectangle(0.5, -3, 0, 0.5, 0.6)
_, m = occ.fragment([(2, r1)], [(2, r2)])
s = [m[0][0], m[1][0]]
out = occ.offset(s, 0.1, [2, 4], [0.2, 1], True)
volumes += [(t, f[1], 6, 0.03) for (dim, t), f in zip(
    [x for x in out if x[0] == 3], s)]

# the side of a cylinder, offset inwards
c = occ.addCylinder(10, 0, 0, 0, 0, 1, 0.5)
occ.synchronize()
faces = [t for dim, t in gmsh.model.getBoundary([(3, c)], oriented=False)]
side = [t for t in faces if gmsh.model.getType(2, t) == "Cylinder"][0]
occ.remove([(3, c)] + [(2, t) for t in faces if t != side])
out = occ.offset([(2, side)], -0.1, [5], [], True)
volumes.append((out[1][1], side, 5, math.pi * (0.5**2 - 0.4**2)))

# a sphere, offset outwards
sp = occ.addSphere(13, 0, 0, 0.5)
occ.synchronize()
sphere = gmsh.model.getBoundary([(3, sp)], oriented=False)[0][1]
occ.remove([(3, sp)])
out = occ.offset([(2, sphere)], 0.1, [4], [], True)
volumes.append((out[1][1], sphere, 4, 4 / 3 * math.pi * (0.6**3 - 0.5**3)))

# the side of a cylinder with a patch imprinted across its seam (the patch
# comes in two pieces, oriented the other way): all the pieces are offset on
# the same side, along the normal of the first one
c = occ.addCylinder(16, 0, 0, 0, 0, 1, 0.5)
occ.synchronize()
faces = [t for dim, t in gmsh.model.getBoundary([(3, c)], oriented=False)]
side = [t for t in faces if gmsh.model.getType(2, t) == "Cylinder"][0]
occ.remove([(3, c)] + [(2, t) for t in faces if t != side])
tool = occ.addCylinder(16, 0, 0.5, 1, 0, 0, 0.2)
_, m = occ.fragment([(2, side)], [(3, tool)])
occ.synchronize()
pieces = m[0]
other = [x for x in gmsh.model.getBoundary(m[1], combined=False, oriented=False)
         if x not in pieces]
occ.remove(m[1])
occ.remove(other, recursive=True)
out = occ.offset(pieces, 0.1, [3], [], True)
vols = [t for dim, t in out if dim == 3]
occ.synchronize()

gmsh.option.setNumber("Mesh.MeshSizeMax", 0.1)
gmsh.model.mesh.generate(3)

# check the meshes: one element per layer and per source element (three
# tetrahedra for each prism), and the exact volumes of the offsets
for v, src, layers, volume in volumes:
    types, elements, _ = gmsh.model.mesh.getElements(3, v)
    n = sum(len(e) for e in elements) // (3 if 4 in types else 1)
    nsrc = sum(len(e) for e in gmsh.model.mesh.getElements(2, src)[1])
    if n != nsrc * layers:
        raise Exception("Volume %d: %d elements instead of %d" %
                        (v, n, nsrc * layers))
    if volume and abs(occ.getMass(3, v) - volume) > 1e-6 * volume:
        raise Exception("Volume %d: volume %g instead of %g" %
                        (v, occ.getMass(3, v), volume))
volume = sum(occ.getMass(3, v) for v in vols)
if min(abs(volume - math.pi * abs(r**2 - 0.5**2)) for r in (0.4, 0.6)) > 1e-5:
    raise Exception("Patched cylinder: volume %g, not all on one side" % volume)
for c in curves:
    if len(gmsh.model.mesh.getElements(1, c)[1][0]) != 10:
        raise Exception("Curve %d: not extruded" % c)
# (and the meshes of the entities meet without duplicating nodes)
n = len(gmsh.model.mesh.getNodes()[0])
gmsh.model.mesh.removeDuplicateNodes()
if len(gmsh.model.mesh.getNodes()[0]) != n:
    raise Exception("Duplicate nodes")

if '-nopopup' not in sys.argv:
    gmsh.fltk.run()

gmsh.finalize()
