#!/usr/bin/env python3
"""Check gmshMat shell publication on hat_holes in fresh temporary directories.

The construction from the MAT pinches the shell at a node, which the last
resort of the mesh separates (a copy of the node at its place for each fan of
elements after the first): a shell without an error, written (code 0), the
repair said by a warning and listed under "repairs" in midsurface_mesh.json.
The construction from the CAD walls gives a shell without an error and
without a repair (code 0).

Run with the path to gmshMat. The direct CLI and file checks use the Python
standard library. --check-final also runs the corpus evaluator, which requires
NumPy, a C++17 compiler and the shared Gmsh library beside gmshMat.
"""
import argparse
from collections import Counter, defaultdict
import json
import math
import os
from pathlib import Path
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
CASE = "hat_holes"
sys.path.insert(0, str(HERE.parents[1] / "contrib/MatGmsh/tests"))
import msh2  # noqa: E402 (the checkpoints, binary MSH 2.2)


def check(ok, message):
    if not ok:
        raise AssertionError(message)


def execute(command, cwd, expected=0):
    env = dict(os.environ, OMP_NUM_THREADS="1", OPENBLAS_NUM_THREADS="1", MKL_NUM_THREADS="1")
    run = subprocess.run(command, cwd=cwd, env=env, stdout=subprocess.PIPE,
                         stderr=subprocess.STDOUT, text=True, errors="replace")
    check(run.returncode == expected,
          f"{command} returned {run.returncode}, expected {expected}\n{run.stdout[-3000:]}")
    return run.stdout


def add_face(faces, record, size):
    tag, *nodes = map(int, record)
    check(tag > 0 and tag not in faces and len(nodes) == len(set(nodes)) == size,
          f"Invalid or duplicate shell element {tag}")
    faces[tag] = tuple(nodes)


def read_msh(path):
    """Read the actual perimeter nodes of first-order MSH 4.1 elements."""
    nodes, faces = {}, {}
    with path.open() as stream:
        check(next(stream).strip() == "$MeshFormat" and next(stream).split()[:2] == ["4.1", "0"],
              "Expected an ASCII MSH 4.1 mesh")
        for line in stream:
            if line.strip() == "$Nodes":
                blocks, count, _, _ = map(int, next(stream).split())
                for _ in range(blocks):
                    _, _, _, n = map(int, next(stream).split())
                    tags = [int(next(stream)) for _ in range(n)]
                    for tag in tags:
                        check(tag > 0 and tag not in nodes, f"Invalid or duplicate MSH node {tag}")
                        nodes[tag] = tuple(map(float, next(stream).split()[:3]))
                check(len(nodes) == count and next(stream).strip() == "$EndNodes", "Incomplete MSH nodes")
            elif line.strip() == "$Elements":
                blocks, count, _, _ = map(int, next(stream).split())
                for _ in range(blocks):
                    dim, _, kind, n = map(int, next(stream).split())
                    check(dim < 2 or (dim == 2 and kind in (2, 3)), f"Unexpected element type {kind}")
                    for _ in range(n):
                        record = next(stream).split()
                        if dim == 2:
                            add_face(faces, record, kind + 1)
                    count -= n
                check(count == 0 and next(stream).strip() == "$EndElements", "Incomplete MSH elements")
    return nodes, faces


def read_dat(path):
    nodes, faces = {}, {}
    section = None
    with path.open() as stream:
        for line in stream:
            fields = line.split()
            if not fields or fields[0].startswith("!"):
                continue
            if fields[0].startswith("$"):
                section = fields[0]
                if section == "$ELEMENT":
                    size = {"TRIA3": 3, "QUAD4": 4}[fields[3]]
            elif section == "$COOR":
                tag = int(fields[0])
                check(tag > 0 and tag not in nodes, f"Invalid or duplicate DAT node {tag}")
                nodes[tag] = tuple(map(float, fields[1:]))
            elif section == "$ELEMENT":
                add_face(faces, fields, size)
    return nodes, faces


def components(graph):
    unseen = set(graph)
    count = 0
    while unseen:
        count += 1
        stack = [unseen.pop()]
        while stack:
            for v in graph[stack.pop()]:
                if v in unseen:
                    unseen.remove(v)
                    stack.append(v)
    return count


def check_exports(folder, report):
    nodes, faces = read_msh(folder / "midsurface_mesh.msh")
    coords, elements = read_dat(folder / "midsurface_mesh.dat")
    check(faces and faces == elements, "MSH and DAT disagree on shell tags or ordered corners")
    check(sum(len(f) == 4 for f in faces.values()) == report["quadrangles"] > 0,
          "The requested quad mesh was not exported")
    check(len(faces) == report["triangles"] + report["quadrangles"], "Missing shell faces")
    check(len({frozenset(f) for f in faces.values()}) == len(faces), "Duplicate shell faces")

    # Each polygon corner contributes one arc to the node's link.
    stars = defaultdict(lambda: defaultdict(set))
    uses = Counter()
    for face in faces.values():
        for i, v in enumerate(face):
            a, b = face[i - 1], face[(i + 1) % len(face)]
            stars[v][a].add(b)
            stars[v][b].add(a)
            uses[min(v, b), max(v, b)] += 1
    check(stars.keys() == nodes.keys() == coords.keys(), "Unused or missing exported shell nodes")
    for v, star in stars.items():
        check(components(star) == 1, f"Disconnected link at exported node {v}")
        check(len(nodes[v]) == len(coords[v]) == 3 and
              all(math.isclose(x, y, abs_tol=1e-12, rel_tol=1e-12) for x, y in zip(nodes[v], coords[v])),
              f"MSH and DAT disagree on coordinates of node {v}")

    # The hat section is one sheet with five holes and an outer contour.
    boundary = defaultdict(set)
    for (a, b), n in uses.items():
        check(n <= 2, f"Unexpected junction on edge {a}, {b}")
        if n == 1:
            boundary[a].add(b)
            boundary[b].add(a)
    check(components(stars) == 1 and all(len(row) == 2 for row in boundary.values()),
          "Disconnected sheet or irregular contour")
    check(components(boundary) == 6 and len(stars) - len(uses) + len(faces) == -4,
          "The five holes and outer contour were not preserved")
    links = report["links"]
    for key, value in dict(vertices=len(stars), edges=len(uses), faces=len(faces), free_edges=len(boundary),
                           euler=-4, boundary_components=6, junction_edges=0, split_links=0).items():
        check(links[key] == value, f"Shell certificate disagrees with exported {key}")


def exercise(binary, root, mat_only):
    folder = root / ("mat" if mat_only else "cad")
    command = [binary, HERE / "corpus" / CASE / f"{CASE}.stp", "--threads", "1", "--thickness", "4",
               "--midsurface-quads", "--mesh-midsurface", "auto",
               "--output", folder]
    if mat_only:
        command += ["--construction", "mat"]
    log = execute(command, root)
    report = json.loads((folder / "midsurface_mesh.json").read_text())
    links = report["links"]
    check(report["surfaces_without_triangles"] == 0 and links["faces"] > 0,
          "Meshing failed before the shell topology could be tested")
    check(report["errors"] == {} and not [l for l in log.splitlines() if l.startswith("Error")],
          "A shell without an error said an error")
    if mat_only:
        check(report["construction"] == "mat" and report["meshed"] is True and links["ok"] is True
              and report["status"] == "done", "Expected a certified shell from the MAT")
        run = json.loads((folder / "run.json").read_text())
        check(run["status"] == "done" and run["code"] == 0 and run["construction_asked"] == "mat",
              "run.json does not say that the MAT shell was made")
        check(links["split_links"] == 0 and not links["split_nodes"], "A pinched node in the MAT shell")
        repairs = report.get("repairs", {})
        separated = repairs.get("nodes", [])
        check(repairs.get("separated_nodes", 0) == len(separated) > 0 and
              all(entry["copies"] for entry in separated), "The pinched node of the MAT shell was not separated")
        said = [l for l in log.splitlines() if l.startswith("Warning : Mid-surface model: last resort: ")]
        check(said, "The last resort was not said")
        nodes, faces = read_msh(folder / "midsurface_mesh.msh")
        coords, elements = read_dat(folder / "midsurface_mesh.dat")
        check(faces and faces == elements and nodes.keys() == coords.keys() and
              len(faces) == report["triangles"] + report["quadrangles"],
              "MSH and DAT of the MAT shell disagree")
        for entry in separated:
            for copy in entry["copies"]:
                check(nodes[copy] == nodes[entry["node"]] and coords[copy] == coords[entry["node"]],
                      f"Copy {copy} of the separated node {entry['node']} is not at its place")
    else:
        check(report["construction"] in ("paired_profile", "wall_section") and report["meshed"] is True
              and links["ok"] is True and report["dat_without_thickness"] == 0,
              "Expected a certified shell reconstructed from the CAD walls")
        check("repairs" not in report, "A last resort on the shell from the CAD walls")
        check_exports(folder, report)


def check_gauge_step(binary, root):
    source = root / "step.geo"
    source.write_text('SetFactory("OpenCASCADE");\n'
                      'Box(1)={-24,-16,-1,48,32,2};\n'
                      'Box(2)={24,-16,-8,16,32,16};\n'
                      'BooleanUnion{Volume{1}; Delete;}{Volume{2}; Delete;}\n')
    folder = root / "step"
    execute([binary, source, "--threads", "1", "--thickness", "16", "--mesh-size", "0.5",
             "--mesh-midsurface", "2", "--checkpoints", "--output", folder], root)
    data = json.loads((folder / "midsurface_mesh.json").read_text())
    check(data["construction"] == "wall_section" and data["size"] == 2, "Wrong step or mesh size")
    for k in ("skin", "sum_area_thickness"):
        check(math.isclose(data["volume_balance"][k], 11264., rel_tol=1.e-10), "Wrong step volume")
    for name in ("extended_all", "extended_all_classified", "midsurface_mesh"):
        if name == "midsurface_mesh":
            lines = (folder / f"{name}.msh").read_text().splitlines()
            i = lines.index('"MAT local thickness"')
            check(lines[i - 2] == "$ElementData", "Smoothed a gauge step using nodal data")
            block = lines[i + 7:i + 7 + int(lines[i + 6])]
            gauges = {int(tag): float(t) for tag, t in (line.split() for line in block)}
        else:
            data = {(section, records["strings"][0]): records
                    for section, records in msh2.sections(folder / f"{name}.msh")
                    if section in ("ElementData", "NodeData")}
            check(("ElementData", "MAT local thickness") in data, "Smoothed a gauge step using nodal data")
            gauges = {tag: values[0] for tag, values in data["ElementData", "MAT local thickness"]["entries"]}
        check(set(gauges.values()) == {2., 16.}, "Incorrect wall separation")
        if name == "midsurface_mesh":
            xyz, elements = read_msh(folder / f"{name}.msh")
            check(elements.keys() == gauges.keys(), "Missing or extra thickness labels")
            for tag, face in elements.items():
                x = [xyz[v][0] for v in face]
                check(max(x) <= 24. + 1.e-9 if gauges[tag] == 2. else min(x) >= 24. - 1.e-9,
                      "Element crosses the step or carries the wrong gauge")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gmshMat", type=Path)
    parser.add_argument("--check-final", action="store_true", help="also score the final CAD triangle mesh")
    args = parser.parse_args()
    binary = args.gmshMat.resolve()
    with tempfile.TemporaryDirectory(prefix="mat-shell-") as tmp:
        root = Path(tmp)
        exercise(binary, root, True)
        exercise(binary, root, False)
        check_gauge_step(binary, root)
        if args.check_final:
            out = root / "scored"
            execute([sys.executable, "-B", HERE / "run_corpus.py", "--build", binary.parent,
                     "--case", CASE, "--check-final", "--output", out], root)
            row, = json.loads((out / "results.json").read_text())["results"]
            check(row["name"] == CASE and not row["final_issues"] and row["links"]["ok"] is True
                  and row["links"]["split_links"] == 0 and row["final_mesh"]["verdict"] in ("perfect", "good"),
                  "The final CAD triangle mesh failed the corpus check")


if __name__ == "__main__":
    main()
