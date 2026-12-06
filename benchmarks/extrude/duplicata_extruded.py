import gmsh
import sys

# With Geometry.CopyMeshingMethod, copies of extruded volumes keep their layers
# (#1319), and the extrusion of a transformed volume follows it, also for
# extrusions by rotation

gmsh.initialize(sys.argv)
errors = []


def volume(copy, rotation):
    gmsh.clear()
    gmsh.option.setNumber("Geometry.CopyMeshingMethod", 1 if copy else 0)
    geo = gmsh.model.geo
    p = [geo.addPoint(x, y, 0) for x, y in [(0, 0), (1, 0), (1, 1), (0, 1)]]
    c = [geo.addLine(p[i], p[(i + 1) % 4]) for i in range(4)]
    s = geo.addPlaneSurface([geo.addCurveLoop(c)])
    for ci in c:
        geo.mesh.setTransfiniteCurve(ci, 5)
    geo.mesh.setTransfiniteSurface(s)
    geo.mesh.setRecombine(2, s)
    if rotation:
        out = geo.revolve([(2, s)], 2, 0, 0, 0, 1, 0, 3.14159 / 2, [4], [],
                          True)
    else:
        out = geo.extrude([(2, s)], 0, 0, 1, [4], [], True)
    return out[1]


def hexahedra():
    gmsh.model.geo.synchronize()
    gmsh.model.mesh.generate(3)
    xyz = [round(x, 9) for x in gmsh.model.mesh.getNodes()[1]]
    if len(xyz) // 3 != len(set(zip(xyz[0::3], xyz[1::3], xyz[2::3]))):
        errors.append("duplicate nodes")
    return [len(gmsh.model.mesh.getElementsByType(5, v[1])[0]) for v in
            gmsh.model.getEntities(3)]


for rotation in [False, True]:
    # copies: translated, rotated (sharing a face with the original), mirrored
    v = volume(True, rotation)
    geo = gmsh.model.geo
    geo.translate(geo.copy([v]), 5, 0, 0)
    geo.rotate(geo.copy([v]), 0, 0, 0, 0, 0, 1, 3.14159265358979 / 2)
    geo.symmetrize(geo.copy([v]), 1, 0, 0, 10)
    geo.dilate(geo.copy([v]), 0, 10, 0, 2, 2, 2)
    h = hexahedra()
    if h != [64] * 5:
        errors.append("copies (rotation %d): %s hexahedra" % (rotation, h))
    # in place
    v = volume(False, rotation)
    gmsh.model.geo.rotate([v], 5, 5, 0, 0, 0, 1, 1.)
    gmsh.model.geo.translate([v], 0, 0, 3)
    h = hexahedra()
    if h != [64]:
        errors.append("transformed (rotation %d): %s hexahedra" % (rotation, h))

gmsh.finalize()

if errors:
    print("\n".join(errors))
    sys.exit(1)
print("OK")
