import sys, math, gmsh
gmsh.initialize([], readConfigFiles=False)
S = gmsh.option.setNumber
S("General.Terminal", 1); S("General.NumThreads", 8)
gmsh.merge("/Users/geuzaine/src/gmsh/benchmarks/step/SampleCrankshaft4A.stp")
xmin, ymin, zmin, xmax, ymax, zmax = gmsh.model.getBoundingBox(-1, -1)
L = max(xmax - xmin, ymax - ymin, zmax - zmin)
print("bbox", xmin, ymin, zmin, xmax, ymax, zmax, flush=True)
S("Mesh.MeshSizeMax", L / 60); S("Mesh.MeshSizeFromCurvature", 16)
gmsh.model.mesh.generate(3)
tags, xyz, _ = gmsh.model.mesh.getNodes()
c = [xmax, (ymin + ymax) / 2, zmin + 0.3 * (zmax - zmin)]
vals = []
for i in range(len(tags)):
    x, y, z = xyz[3 * i] - c[0], xyz[3 * i + 1] - c[1], xyz[3 * i + 2] - c[2]
    vals.append([math.sqrt(x * x + y * y + z * z) / L])
v = gmsh.view.add("distance")
gmsh.view.addModelData(v, 0, gmsh.model.getCurrent(), "NodeData", tags, vals)
for k, val in {"View[0].IntervalsType": 1, "View[0].NbIso": 10, "View[0].ShowScale": 0,
               "View[0].ColormapNumber": 2, "View[0].DrawSkinOnly": 0,
               "Geometry.Points": 0, "Geometry.Curves": 0, "Geometry.Surfaces": 0,
               "Mesh.SurfaceFaces": 1, "Mesh.SurfaceEdges": 1, "Mesh.VolumeEdges": 0, "Mesh.VolumeFaces": 0,
               "Mesh.Lines": 0, "Mesh.Nodes": 0, "Mesh.Opacity": 0.22, "Mesh.ColorCarousel": 0,
               "General.Shading": 2, "View[0].DrawPoints": 0, "View[0].DrawLines": 0, "General.DisplayBorderFactor": 0.1, "General.BackgroundGradient": 0, "General.SmallAxes": 0,
               "General.ColorScheme": 0, "Print.Width": 1800, "Print.Height": 1200, "Print.Supersampling": 2,
               "General.StudioSamples": 256}.items():
    S(k, val)
gmsh.option.setColor("General.Background", 255, 255, 255)
gmsh.option.setColor("Mesh.Triangles", 120, 160, 210)
gmsh.option.setColor("Mesh.Lines", 40, 60, 90)
gmsh.write("crank.msh")
for a in sys.argv[1:]:
    rx, ry = a.split(",")
    S("General.Trackball", 0); S("General.RotationX", float(rx)); S("General.RotationY", float(ry)); S("General.RotationZ", 0)
    for ax in "XYZ": S("General.Scale" + ax, 0.72)
    gmsh.write("crank_%s_%s.png" % (rx, ry))
    print("wrote", a, flush=True)
gmsh.finalize()
