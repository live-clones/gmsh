"""Draw the Gmsh 5 mesh of the part in 3D and in the parametric plane of its surface."""
import math, numpy as np, gmsh
gmsh.initialize([], readConfigFiles=False); gmsh.option.setNumber('General.Verbosity', 1)
gmsh.open('seam.brep')
gmsh.option.setNumber('Mesh.MeshSizeMax', 0.12)
gmsh.model.mesh.generate(2)
tags, xyz, _ = gmsh.model.mesh.getNodes()
xyz = xyz.reshape(-1, 3); idx = {t: i for i, t in enumerate(tags)}
tri = gmsh.model.mesh.getElementsByType(2)[1].reshape(-1, 3)
uv = np.array(gmsh.model.getParametrization(2, 1, xyz.ravel())).reshape(-1, 2)
umin, umax, vmin, vmax = *gmsh.model.getParametrizationBounds(2, 1)[0][:1], *gmsh.model.getParametrizationBounds(2, 1)[1][:1], gmsh.model.getParametrizationBounds(2, 1)[0][1], gmsh.model.getParametrizationBounds(2, 1)[1][1]
bmin, bmax = gmsh.model.getParametrizationBounds(2, 1)
P = umax - umin
apex = np.argmax(xyz[:, 2])
print('bounds', bmin, bmax, 'apex', xyz[apex], uv[apex])
vpole = uv[apex, 1]
# parametric triangles: the seam unwrapped, the pole copied above its neighbours
ptri = []
for t in tri:
    ids = [idx[n] for n in t]
    q = [list(uv[i]) for i in ids]
    others = [k for k in range(3) if ids[k] != apex]
    us = [q[k][0] for k in others]
    if max(us) - min(us) > P / 2:
        for k in others:
            if q[k][0] < umin + P / 2: q[k][0] += P
    if len(others) == 3:
        ptri.append(q); continue
    k0 = [k for k in range(3) if ids[k] == apex][0]
    a, b = others
    pa = [q[a][0], vpole]; pb = [q[b][0], vpole]
    # the triangle (a, b, pole) drawn as the two triangles of the quadrilateral a b pb pa
    ptri.append([q[a], q[b], pb]); ptri.append([q[a], pb, pa])
ptri = np.array(ptri)
gmsh.model.add('param')
s = gmsh.model.addDiscreteEntity(2)
nodes = ptri.reshape(-1, 2).copy(); nodes[:, 1] *= P / (bmax[1] - bmin[1]); n = len(nodes)
gmsh.model.mesh.addNodes(2, s, np.arange(1, n + 1), np.column_stack((nodes, np.zeros(n))).ravel())
gmsh.model.mesh.addElementsByType(s, 2, [], np.arange(1, n + 1))
gmsh.model.setColor([(2, s)], 177, 207, 215)
for k, v in {'Print.Width': 1500, 'Print.Height': 1100, 'General.SmallAxes': 0, 'General.BackgroundGradient': 0,
             'General.Trackball': 0, 'General.RotationX': 0, 'General.RotationY': 0, 'General.RotationZ': 0,
             'Mesh.SurfaceFaces': 1, 'Mesh.SurfaceEdges': 1, 'Mesh.Light': 0, 'Mesh.ColorCarousel': 2,
             'Mesh.LineWidth': 1, 'Geometry.Points': 0, 'Geometry.Curves': 0, 'Print.Supersampling': 2,
             'General.DisplayBorderFactor': 0.04}.items():
    gmsh.option.setNumber(k, v)
gmsh.option.setColor('General.Background', 255, 255, 255); gmsh.option.setColor('Mesh.Lines', 0, 0, 0)
import tempfile, os
def bbox(b):
    f = tempfile.NamedTemporaryFile('w', suffix='.geo', delete=False); f.write('BoundingBox{%g,%g,%g,%g,%g,%g};\n' % b); f.close()
    gmsh.parser.parse(f.name); os.unlink(f.name)
bbox((nodes[:, 0].min(), nodes[:, 0].max(), nodes[:, 1].min(), nodes[:, 1].max(), 0, 0))
gmsh.write('param.png')
gmsh.model.setCurrent(gmsh.model.list()[0])
for k, v in {'General.RotationX': -65, 'General.RotationY': 0, 'General.RotationZ': -35, 'Mesh.Light': 1,
             'Mesh.ColorCarousel': 0, 'Mesh.LightTwoSide': 1, 'General.Shading': 2, 'General.StudioFloorOffset': -10,
             'General.Brightness': 1.6, 'General.DisplayBorderFactor': 0.35}.items():
    gmsh.option.setNumber(k, v)
gmsh.option.setColor('Mesh.Triangles', 177, 207, 215)
bbox((xyz[:,0].min(), xyz[:,0].max(), xyz[:,1].min(), xyz[:,1].max(), xyz[:,2].min(), xyz[:,2].max()))
gmsh.graphics.draw()
for a in 'XYZ': gmsh.option.setNumber('General.Scale' + a, 0.62)
gmsh.write('real.png')
for a in 'XYZ': gmsh.option.setNumber('General.Scale' + a, 0.62)
gmsh.write('real.png')
gmsh.finalize()
