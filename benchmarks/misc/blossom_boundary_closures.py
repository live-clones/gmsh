import gmsh
import signal
import sys

# Blossom recombination of a surface with a node of its boundary at one free
# edge only (here the other edge of the boundary at that node is on an
# embedded curve): the graph given to Blossom closed the boundary at that node
# with an edge from its triangle to no triangle, that is to the triangle 0,
# and with a loop if its triangle is the triangle 0; Blossom never ended

# a recombination that does not end stops the test, which then fails
if hasattr(signal, "alarm"):
    signal.alarm(60)

gmsh.initialize(sys.argv)
gmsh.option.setNumber("Mesh.RecombinationAlgorithm", 1)
errors = []


def recombine(what, nodes, triangles, embedded, expected):
    gmsh.clear()
    gmsh.model.add(what)
    s = gmsh.model.addDiscreteEntity(2)
    gmsh.model.mesh.addNodes(2, s, list(nodes),
                             [x for p in nodes.values() for x in p])
    gmsh.model.mesh.addElementsByType(s, 2, [],
                                      [n for t in triangles for n in t])
    c = gmsh.model.addDiscreteEntity(1)
    gmsh.model.mesh.addElementsByType(c, 1, [],
                                      [n for e in embedded for n in e])
    gmsh.model.mesh.embed(1, [c], 2, s)
    gmsh.model.mesh.recombine()
    got = tuple(len(gmsh.model.mesh.getElementsByType(t, s)[0])
                for t in (2, 3))
    if got != expected:
        errors.append("%s: %d triangles and %d quadrangles, not %d and %d" %
                      ((what, ) + got + expected))


# a square of two triangles, its diagonal and one of its sides on the curve:
# the triangle 0 and the other one each have a node of the boundary at one
# free edge; the two triangles stay triangles
recombine("square", {
    1: (0, 0, 0),
    2: (0, 1, 0),
    3: (1, 0, 0),
    4: (1, 1, 0)
}, [(1, 3, 4), (1, 4, 2)], [(2, 4), (4, 1)], (2, 0))

# two squares, the diagonal of the first and one of its sides on the curve:
# the second square becomes a quadrangle
recombine("two squares", {
    1: (0, 0, 0),
    2: (0, 1, 0),
    3: (0, 2, 0),
    4: (1, 0, 0),
    5: (1, 1, 0),
    6: (1, 2, 0)
}, [(1, 4, 2), (4, 5, 2), (2, 5, 6), (2, 6, 3)], [(1, 2), (2, 4)], (2, 1))

gmsh.finalize()

if errors:
    print("\n".join(errors))
    sys.exit(1)
print("OK")
