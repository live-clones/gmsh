import gmsh
import re
import sys

# Homology and cohomology of domains glued by periodicity in one, two and three
# directions (Plugin(HomologyComputation) with PeriodicIdentification): the
# unit square and the unit cube glued to themselves by translations are a
# cylinder or a torus, and a circle, a torus or a 3-torus, whose Betti numbers
# are known

gmsh.initialize(sys.argv)
# (the ranks are read from the messages)
gmsh.option.setNumber("General.Verbosity", 5)


def translation(axis):
    t = [1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1]
    t[4 * axis + 3] = 1
    return t


# the entities of dimension dim on the planes at 1 and at 0 along an axis
def planes(dim, axis):
    slaves, masters = [], []
    for d, t in gmsh.model.getEntities(dim):
        b = gmsh.model.getBoundingBox(d, t)
        if abs(b[axis] - b[axis + 3]) < 1e-6:
            if abs(b[axis] - 1) < 1e-6: slaves.append(t)
            if abs(b[axis]) < 1e-6: masters.append(t)
    return slaves, masters


# a mesh of the unit square or cube with n elements per side, periodic along
# the given axes: structured quadrangles or hexahedra, or unstructured
# triangles or tetrahedra
def mesh(dim, n, axes, structured):
    gmsh.model.add("periodic")
    if dim == 2:
        gmsh.model.occ.addRectangle(0, 0, 0, 1, 1)
    else:
        gmsh.model.occ.addBox(0, 0, 0, 1, 1, 1)
    gmsh.model.occ.synchronize()
    if structured:
        for d, t in gmsh.model.getEntities(1):
            gmsh.model.mesh.setTransfiniteCurve(t, n + 1)
        gmsh.model.mesh.setTransfiniteAutomatic(recombine=True)
    else:
        gmsh.option.setNumber("Mesh.MeshSizeMin", 1. / n)
        gmsh.option.setNumber("Mesh.MeshSizeMax", 1. / n)
    for axis in axes:
        slaves, masters = planes(dim - 1, axis)
        gmsh.model.mesh.setPeriodic(dim - 1, slaves, masters,
                                    translation(axis))
    gmsh.model.mesh.generate(dim)


def ranks(cohomology, omit):
    name = "HomologyComputation"
    gmsh.plugin.setNumber(name, "ComputeHomology", not cohomology)
    gmsh.plugin.setNumber(name, "ComputeCohomology", cohomology)
    gmsh.plugin.setNumber(name, "PeriodicIdentification", 1)
    gmsh.plugin.setNumber(name, "ReductionOmit", omit)
    gmsh.logger.start()
    gmsh.plugin.run(name)
    log = "\n".join(gmsh.logger.get())
    gmsh.logger.stop()
    if "Warning" in log:
        raise Exception("Unexpected warning:\n" + log)
    return [int(r) for r in re.findall(r"H[_^]\d = (\d+)", log)]


cases = [
    (2, (1,), [1, 1, 0, 0]),  # cylinder
    (2, (1, 0), [1, 2, 1, 0]),  # torus
    (3, (2,), [1, 1, 0, 0]),  # circle
    (3, (2, 0), [1, 2, 1, 0]),  # torus
    (3, (2, 0, 1), [1, 3, 3, 1]),  # 3-torus
]
for dim, axes, expected in cases:
    for n in (1, 2, 3):
        for structured in (False, True):
            mesh(dim, n, axes, structured)
            for cohomology in (False, True):
                for omit in (0, 1):
                    r = ranks(cohomology, omit)
                    if r != expected:
                        raise Exception(
                            "Wrong ranks %s instead of %s (dimension %d, "
                            "periodic along %s, %d elements per side, "
                            "structured %d, cohomology %d, omit %d)" %
                            (r, expected, dim, axes, n, structured,
                             cohomology, omit))
            for v in gmsh.view.getTags():
                gmsh.view.remove(v)
            gmsh.model.remove()

gmsh.finalize()
