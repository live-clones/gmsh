import gmsh
import math
import sys

# Extruded (layered) meshes of the volumes of a model that are sweeps of one of
# their surfaces to another, whatever the motion between them: their other
# surfaces all have 4 sides, joining a curve of the first surface to a curve of
# the second. No extrusion is needed to build them: here they are made with
# revolutions, lofts and booleans.

gmsh.initialize(sys.argv)
gmsh.model.add("Automatic extrusion")
occ = gmsh.model.occ

# an L-shaped profile revolved by 120 degrees
p = [occ.addPoint(*x) for x in [(1, 0, 0), (2, 0, 0), (2, 0, 0.3),
                                (1.3, 0, 0.3), (1.3, 0, 1), (1, 0, 1)]]
l = [occ.addLine(p[i], p[(i + 1) % 6]) for i in range(6)]
s = occ.addPlaneSurface([occ.addCurveLoop(l)])
occ.revolve([(2, s)], 0, 0, 0, 0, 0, 1, 2 * math.pi / 3)

# a square lofted to a smaller one, turned by 45 degrees
s1 = occ.addRectangle(3, -1, 0, 2, 2)
s2 = occ.addRectangle(3.5, -0.5, 2, 1, 1)
occ.rotate([(2, s2)], 4, 0, 2, 0, 0, 1, math.pi / 4)
occ.addThruSections([occ.getCurveLoops(s1)[0][0], occ.getCurveLoops(s2)[0][0]])
occ.remove([(2, s1), (2, s2)], recursive=True)

# a pipe along a line and an arc: its side is cut where the arc starts (the
# section there is an intermediate station of the sweep)
a, b = occ.addPoint(-3, 0, 0), occ.addPoint(-3, 0, 1)
w = occ.addWire([occ.addLine(a, b),
                 occ.addCircleArc(b, occ.addPoint(-2, 0, 1),
                                  occ.addPoint(-2, 0, 2))])
occ.addPipe([(2, occ.addDisk(-3, 0, 0, 0.3, 0.2))], w)

# a cylinder, and a sphere, which is not a sweep
occ.addCylinder(7, 0, 0, 0, 0, 2, 0.5)
occ.addSphere(9, 0, 1, 0.5)

# a box cut in three by two wavy surfaces: three volumes stacked on top of each
# other, each one a sweep from its bottom to its top
box = occ.addBox(11, 0, 0, 1, 1, 3)
tools = []
for z0, amp in ((1, 0.15), (2, 0.1)):
    w = []
    for y in (-0.1, 1.1):
        q = [occ.addPoint(10.9 + 1.2 * i / 8, y,
                          z0 + amp * math.sin(2 * math.pi * i / 8 + 3 * y))
             for i in range(9)]
        w.append(occ.addWire([occ.addBSpline(q)]))
    tools += occ.addThruSections(w, makeSolid=False)
occ.fragment([(3, box)], tools)
eps = 1e-6
inside = occ.getEntitiesInBoundingBox(11 - eps, -eps, -eps, 12 + eps, 1 + eps,
                                      3 + eps, 2)
occ.remove([x for x in occ.getEntities(2) if x not in inside], recursive=True)
occ.synchronize()

# the stack is swept upwards from its bottom surface; the source of the other
# volumes is chosen automatically. The size of the elements along the sweeps is
# 0.25, coarser than in the sources (without it, the number of layers follows
# Mesh.MeshSizeMax). (The box around the stack is loose: the bounding boxes of
# volumes cut by B-spline surfaces are not tight.)
stack = gmsh.model.getEntitiesInBoundingBox(10.5, -0.5, -0.5, 12.5, 1.5, 3.5, 3)
bottom = gmsh.model.getEntitiesInBoundingBox(11 - eps, -eps, -eps, 12 + eps,
                                             1 + eps, eps, 2)
gmsh.option.setNumber("Mesh.MeshSizeMax", 0.1)
swept = gmsh.model.mesh.setExtrudedAutomatic(bottom, size=0.25)

gmsh.model.mesh.generate(3)

# check the meshes: prisms in the swept volumes (tetrahedra in the sphere), the
# stack swept upwards (its top a copy of its bottom) in 5 layers of about 0.25
# per volume, and no duplicated nodes
sphere = gmsh.model.getEntitiesInBoundingBox(8.5 - eps, -0.5 - eps, 0.5 - eps,
                                             9.5 + eps, 0.5 + eps, 1.5 + eps,
                                             3)
for dim, v in gmsh.model.getEntities(3):
    types = gmsh.model.mesh.getElementTypes(3, v)
    if (dim, v) in sphere:
        if v in swept or list(types) != [4]:
            raise Exception("Sphere %d: not meshed with tetrahedra" % v)
    elif v not in swept or list(types) != [6]:
        raise Exception("Volume %d: not meshed by extrusion" % v)
top = gmsh.model.getEntitiesInBoundingBox(11 - eps, -eps, 3 - eps, 12 + eps,
                                          1 + eps, 3 + eps, 2)
n = [len(gmsh.model.mesh.getNodes(2, t, includeBoundary=True)[0])
     for dim, t in bottom + top]
if len(n) != 2 or n[0] != n[1]:
    raise Exception("Stack: not swept upwards (%s nodes)" % n)
tri = len(gmsh.model.mesh.getElementsByType(2, bottom[0][1])[0])
for dim, v in stack:
    prisms = len(gmsh.model.mesh.getElementsByType(6, v)[0])
    if prisms != 5 * tri:
        raise Exception("Volume %d: %d prisms, not 5 layers" % (v, prisms))
nodes = len(gmsh.model.mesh.getNodes()[0])
gmsh.model.mesh.removeDuplicateNodes()
if len(gmsh.model.mesh.getNodes()[0]) != nodes:
    raise Exception("Duplicate nodes")

if '-nopopup' not in sys.argv:
    gmsh.fltk.run()

gmsh.finalize()
