"""Run Plugin(MatGmsh) on a solid, then remesh its open support in a fresh Gmsh."""
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile


def run(gmsh, root, name, commands):
    script = root / (name + ".geo")
    script.write_text("General.NumThreads = 1;\nGeneral.Terminal = 1;\n" + commands)
    env = dict(os.environ, GMSH_HOME=str(root), OMP_NUM_THREADS="1")
    proc = subprocess.run([gmsh, script, "-parse_and_exit", "-nopopup", "-v", "5"],
                          cwd=root, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                          text=True, errors="replace", timeout=120)
    # A GEO parser error need not set a nonzero process exit code.
    if proc.returncode or re.search(r"\bError\b", proc.stdout):
        raise AssertionError(proc.stdout)
    return proc.stdout


def shell(path, thickness):
    """Read the actual surface element blocks of the exported ASCII MSH 4.1."""
    data = path.read_text().splitlines()
    if data[1] != "4.1 0 8" or ('"MAT local thickness"' in data) != thickness:
        raise AssertionError(f"Unexpected shell format or thickness data in {path}")
    pos = data.index("$Elements") + 1
    faces = {}
    for _ in range(int(data[pos].split()[0])):
        dim, _, kind, count = map(int, data[pos + 1].split())
        if dim == 2:
            for line in data[pos + 2:pos + 2 + count]:
                tag, *nodes = map(int, line.split())
                if (tag in faces or kind not in (2, 3) or len(nodes) != kind + 1 or
                        len(set(nodes)) != len(nodes)):
                    raise AssertionError(f"Invalid surface element in {path}: {line}")
                faces[tag] = nodes
        pos += count + 1
    if not any(len(nodes) == 4 for nodes in faces.values()):
        raise AssertionError(f"No quadrangles in {path}")
    if thickness:
        start = data.index('"MAT local thickness"') + 7
        values = data[start:data.index("$EndElementData", start)]
        if {int(row.split()[0]) for row in values if float(row.split()[1]) > 0} != faces.keys():
            raise AssertionError(f"Missing positive element thicknesses in {path}")
    return faces


def exercise(gmsh, root):
    log = run(gmsh, root, "plate", """
SetFactory("OpenCASCADE");
Box(1) = {-6, -4, -.5, 12, 8, 1};
Mesh.MeshSizeMin = .2;
Mesh.MeshSizeMax = .2;
Mesh 2;
Mesh.MeshSizeMin = 0;
Mesh.MeshSizeMax = 1e22;
Plugin(MatGmsh).Thickness = 1;
Plugin(MatGmsh).Stage = 2;
Plugin(MatGmsh).Construction = 0;
Plugin(MatGmsh).SimplifyModel = 0;
Plugin(MatGmsh).MeshMidsurface = -1;
Plugin(MatGmsh).ExtensionLayers = 12;
Plugin(MatGmsh).MidsurfaceQuads = 1;
Plugin(MatGmsh).MidsurfaceTriangulation = "solid_midsurface_triangulation.msh";
Plugin(MatGmsh).Output = "solid";
Plugin(MatGmsh).Run;
""")
    if "construction: mat" not in log or "reconstructed from the CAD" in log:
        raise AssertionError("Construction 0 did not select the medial axis")
    shell(root / "solid" / "midsurface_mesh.msh", thickness=True)

    log = run(gmsh, root, "open", """
Merge "solid_midsurface_triangulation.msh";
Plugin(NewView).Run;
View[0].Visible = 1;
n = PostProcessing.NbViews;
Plugin(MatGmsh).TriangulatedInput = 1;
Plugin(MatGmsh).MeshMidsurface = .7;
Plugin(MatGmsh).MidsurfaceQuads = 1;
Plugin(MatGmsh).HoleRows = 0;
Plugin(MatGmsh).Output = "open";
Plugin(MatGmsh).Run;
Printf("New views %g, source visible %g", PostProcessing.NbViews - n, View[0].Visible);
Mesh.MshFileVersion = 4.1;
Mesh.Binary = 0;
Save "current.msh";
""")
    if "New views 1, source visible 0" not in log or (root / "open" / "report.json").exists():
        raise AssertionError("Expected one new view, a hidden source view and no MAT extraction")
    faces = shell(root / "open" / "midsurface_mesh.msh", thickness=False)
    if faces != shell(root / "current.msh", thickness=False):
        raise AssertionError("The remeshed shell is not the active model")

    # Two squares touch at the origin. Nodes 3 and 5 belong to independent
    # fans. Merging them by coordinate would make an invalid shell link.
    (root / "contact.msh").write_text("""$MeshFormat
2.2 0 8
$EndMeshFormat
$Nodes
8
1 -4 -4 0
2 0 -4 0
3 0 0 0
4 -4 0 0
5 0 0 0
6 4 0 0
7 4 4 0
8 0 4 0
$EndNodes
$Elements
4
1 2 2 1 1 1 2 3
2 2 2 1 1 1 3 4
3 2 2 2 2 5 6 7
4 2 2 2 2 5 7 8
$EndElements
""")
    run(gmsh, root, "touch", """
Merge "contact.msh";
Plugin(MatGmsh).TriangulatedInput = 1;
Plugin(MatGmsh).MeshMidsurface = 1;
Plugin(MatGmsh).MidsurfaceQuads = 1;
Plugin(MatGmsh).Output = "touch";
Plugin(MatGmsh).Run;
""")
    contact = root / "touch" / "midsurface_mesh.msh"
    shell(contact, thickness=False)
    if not all(f'"branch {n}"' in contact.read_text() for n in (0, 1)):
        raise AssertionError("A branch disappeared at the point of contact")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(prefix="mat-plugin-") as tmp:
        exercise(Path(sys.argv[1]).resolve(), Path(tmp))
