# Pipes of points along curved wires: OpenCASCADE crashes when sweeping points
# along a curve, so each point is swept as the end of a short segment. The
# curve of each point must end on the end face of the pipe of a disk around
# them.

import gmsh
import math
import sys

gmsh.initialize(sys.argv)
gmsh.option.setNumber("General.Terminal", 1)

for case in ["arc", "line+arc"]:
    gmsh.model.add(case)
    occ = gmsh.model.occ
    p0 = occ.addPoint(0, 0, 0)
    p1 = occ.addPoint(0, 0, 2)
    p2 = occ.addPoint(3, 0, 5)
    c = occ.addPoint(3, 0, 2)
    if case == "arc":
        w = occ.addWire([occ.addCircleArc(p1, c, p2)])
        z0 = 2
    else:
        w = occ.addWire([occ.addLine(p0, p1), occ.addCircleArc(p1, c, p2)])
        z0 = 0
    xyz = [(0.5, 0, z0), (0, 0.3, z0), (0, 0, z0)]
    points = [occ.addPoint(*p) for p in xyz]
    out = occ.addPipe([(0, p) for p in points], w)
    disk = occ.addDisk(0, 0, z0, 0.5, 0.5)
    end = [t for d, t in occ.addPipe([(2, disk)], w) if d == 2][0]
    occ.synchronize()

    curves = [t for d, t in out if d == 1]
    # one curve per point and per curve of the wire
    if len(curves) != len(points) * (1 if case == "arc" else 2):
        raise Exception("%s: %d curves" % (case, len(curves)))
    # the curves start at the points (not at copies of them)
    ends = set(v for t in curves for d, v in gmsh.model.getBoundary([(1, t)]))
    if not set(points) <= ends:
        raise Exception("%s: curves do not start at the points" % case)
    for t in curves:
        for d, v in gmsh.model.getBoundary([(1, t)]):
            q = gmsh.model.getValue(0, v, [])
            if q[2] > 4.9 or q[0] > 2.9:
                c = gmsh.model.getClosestPoint(2, end, q)[0]
                dist = math.sqrt(sum((a - b)**2 for a, b in zip(q, c)))
                if dist > 1e-6:
                    raise Exception("%s: end of curve %d off the end face (%g)"
                                    % (case, t, dist))
    gmsh.model.remove()

gmsh.finalize()
