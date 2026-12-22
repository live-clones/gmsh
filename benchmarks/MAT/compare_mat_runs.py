#!/usr/bin/env python3
"""Gate a replay of archived gmshMat trials or check_reference.py CSV reports.

No meshing, reference updates or best-variant selection. Every selected key in
the reference is required, including previously failed trials. See COMPARE.md.
"""
import argparse
import csv
import hashlib
import json
import math
from pathlib import Path
import re
import struct
import sys

from test_shell_exports import read_dat, read_msh


def require(condition, message):
    if not condition:
        raise ValueError(message)


def load(path):
    try:
        return json.loads(path.read_bytes())
    except json.JSONDecodeError as exc:
        raise ValueError(f"{path.name}: {exc}") from exc


class Measures:
    """Compare by key and direction. 'info' metrics never decide acceptance."""

    def __init__(self):
        self.low, self.high, self.fixed, self.info = {}, {}, {}, {}
        self.failures = []
        self.notes = []

    def counts(self, prefix, data, fields):
        for key in fields.split():
            require(type(data[key]) is int and data[key] >= 0, f"invalid {prefix}.{key}")
            self.low[prefix + "." + key] = data[key]

    def links(self, prefix, links):
        self.counts(prefix, links, "split_links duplicate_faces degenerate_faces invalid_faces extra_fans")
        require(type(links["ok"]) is bool, f"invalid {prefix} certificate")
        self.high[prefix + ".ok"] = links["ok"]
        if links["ok"]:
            require(not any(links[k] for k in ("split_links", "duplicate_faces", "invalid_faces",
                                               "degenerate_faces")), f"inconsistent {prefix} certificate")
            # Changed topology merits inspection even for a still valid shell.
            for k in ("edge_components", "euler", "boundary_components", "junction_components",
                      "junction_chains", "closed_chains"):
                self.fixed[prefix + "." + k] = links[k]

    def compare(self, candidate):
        issues = sorted(set(candidate.failures) - set(self.failures))
        for field in ("fixed", "low", "high"):
            values = getattr(candidate, field)
            for key, old in getattr(self, field).items():
                if key not in values:
                    issues.append(f"{key}: missing")
                    continue
                new = values[key]
                if field == "fixed":
                    bad = new != old
                elif math.isclose(new, old, rel_tol=1e-12, abs_tol=1e-12):
                    continue
                else:
                    bad = new > old if field == "low" else new < old
                if bad:
                    issues.append(f"{key}: {old} -> {new}")
        return issues


def specification(m, out):
    """Retain the individual checks, including those absent from 'criteria'."""
    spec = m["specification"]
    holes = spec["holes"]
    total = m["triangles"] + m["quadrangles"]
    require(total > 0 and spec["edges"] > 0, "empty mesh specification")
    require(spec["target"] == m["size"] and spec["most_allowed"] == 2 * spec["target"],
            "changed upper edge rule")
    least = 1.5 if any(h["diameter"] <= 5 for h in holes) else 2
    require(spec["least_allowed"] == least, "changed lower edge rule")
    out.fixed["spec.least_allowed"] = least
    out.counts("spec", spec, "edges_under edges_over")
    checks = {"triangle_share": 10 * m["triangles"] <= total,
              "short_edges": spec["edges_under"] == 0,
              "long_edges": spec["edges_over"] == 0}
    out.info["target"] = spec["target"]
    for k in ("edges_under", "edges_over"):
        out.low["spec." + k + "_fraction"] = spec[k] / spec["edges"]
    out.low["spec.shortfall"] = max(0, least - spec["shortest_edge"])
    out.low["spec.excess"] = max(0, spec["longest_edge"] - spec["most_allowed"])
    for c in spec["criteria"]:
        name = c["name"]
        if not c["elements"]:
            continue
        require(name not in checks, f"duplicate criterion {name}")
        out.fixed[name + ".limits"] = (c["limit_99"], c["limit_all"])
        checks[name] = c["beyond_all"] == 0 and 100 * c["beyond_99"] <= c["elements"]
        require(checks[name] == c["met"], f"inconsistent verdict for {name}")
        require(0 <= c["beyond_all"] <= c["beyond_99"] <= c["elements"],
                f"invalid counts for {name}")
        out.counts(name, c, "beyond_all")
        out.low[name + ".beyond_all_fraction"] = c["beyond_all"] / c["elements"]
        # A remesh can change the denominator. Preserve the 99% rule without
        # turning it into a requirement that every element pass this limit.
        fraction = c["beyond_99"] / c["elements"]
        out.info[name + ".beyond_99"] = c["beyond_99"]
        out.info[name + ".beyond_99_fraction"] = fraction
        out.low[name + ".above_1pct"] = max(0, fraction - .01)
        # Compare extremes against the absolute specification, not a weighted score.
        sign = -1 if c["limit_99"] > c["limit_all"] else 1
        out.low[name + ".violation"] = max(0, sign * (c["worst"] - c["limit_all"]))
        out.info[name + ".worst"] = c["worst"]
    out.high["holes"] = len(holes)
    if holes:
        large = [h for h in holes if h["diameter"] > 6]
        out.high["large_holes"] = len(large)
        out.high["rows"] = sum(h["rosettes"] >= 1 for h in holes)
        out.high["double_rows"] = sum(h["rosettes"] >= 2 for h in holes)
        checks["even_ring"] = all(h["elements"] > 0 and h["elements"] % 2 == 0 for h in holes)
        checks["centre"] = all(h["centre_off"] <= .05 for h in holes)
        checks["rosettes"] = out.high["rows"] == len(holes)
        if large:
            checks["double_rosettes"] = all(h["rosettes"] >= 2 for h in large)
    require(len(checks) == spec["requirements"] and sum(checks.values()) == spec["met"],
            "inconsistent specification totals")
    out.high.update({"met." + k: v for k, v in checks.items()})
    out.info["score"] = f"{spec['met']}/{spec['requirements']}"


def thicknesses(msh, dat, faces, step):
    """Reconcile the MAT ElementData and the rounded PERMAS property per face."""
    require(step > 0, "invalid PERMAS thickness step")
    gauges = {}
    with msh.open() as stream:
        for line in stream:
            if line.strip() != "$ElementData":
                continue
            tags = [next(stream).strip() for _ in range(int(next(stream)))]
            if tags[:1] != ['"MAT local thickness"']:
                continue
            for _ in range(int(next(stream))):
                next(stream)
            integers = [int(next(stream)) for _ in range(int(next(stream)))]
            require(integers[1] == 1, "thickness is not scalar")
            for _ in range(integers[2]):
                key, value = next(stream).split()
                tag, t = int(key), float(value)
                require(tag not in gauges and math.isfinite(t) and t > 0, "invalid MSH thickness")
                gauges[tag] = t
            require(next(stream).strip() == "$EndElementData", "incomplete thickness field")
    require(faces.keys() == gauges.keys(), "missing or extra MSH thicknesses")
    sets, geometry, props = {}, {}, {}
    section = ""
    with dat.open() as stream:
        for line in stream:
            fields = line.split()
            if not fields or fields[0].startswith("!"):
                continue
            if fields[0].startswith("$"):
                section = fields[0]
                if section == "$ELEMENT":
                    group = fields[fields.index("ESET") + 2]
            elif section == "$ELEMENT":
                tag = int(fields[0])
                sets[tag] = group
            elif section == "$GEODAT":
                geometry[fields[0]] = float(fields[1])
            elif section == "$ELPROP":
                props[fields[0]] = fields[fields.index("GEODAT") + 2]
    require(section == "$FIN", "incomplete PERMAS file")
    for tag, t in gauges.items():
        rounded = max(1, math.floor(t / step + .5)) * step
        require(math.isclose(geometry[props[sets[tag]]], rounded, rel_tol=1e-12),
                f"PERMAS thickness differs on element {tag}")
    return gauges


def signatures(xyz, faces, gauges):
    """Ignore element numbers and storage order, retaining the ordered corners."""
    geometry, thickness = hashlib.sha256(), hashlib.sha256()
    geometry.update(struct.pack(">QQ", len(xyz), len(faces)))
    for tag in sorted(xyz):
        geometry.update(struct.pack(">Qddd", tag, *xyz[tag]))
    for tag in sorted(faces, key=faces.get):
        face = faces[tag]
        geometry.update(struct.pack(">B" + "Q" * len(face), len(face), *face))
        thickness.update(struct.pack(">d", gauges[tag]))
    return dict(shell_geometry=geometry.hexdigest(), shell_thickness=thickness.hexdigest())


def group_signatures(msh):
    """MSH 4.1 associates each element block with an entity, then with groups."""
    names, entities, blocks = {}, {}, {}
    with msh.open() as stream:
        for line in stream:
            section = line.strip()
            if section == "$PhysicalNames":
                for _ in range(int(next(stream))):
                    dim, tag, name = next(stream).strip().split(maxsplit=2)
                    key = int(dim), int(tag)
                    require(key not in names and len(name) >= 2 and name[0] == name[-1] == '"',
                            "invalid physical name")
                    names[key] = name[1:-1]
                require(next(stream).strip() == "$EndPhysicalNames", "incomplete physical names")
            elif section == "$Entities":
                counts = list(map(int, next(stream).split()))
                require(len(counts) == 4 and min(counts) >= 0, "invalid entity counts")
                for dim, count in enumerate(counts):
                    offset = 4 if dim == 0 else 7  # tag + point coordinates or bounding box
                    for _ in range(count):
                        fields = next(stream).split()
                        key = dim, int(fields[0])
                        n = int(fields[offset])
                        require(key not in entities and 0 <= n < len(fields) - offset,
                                "invalid entity physical tags")
                        entities[key] = sorted(map(int, fields[offset + 1:offset + 1 + n]))
                require(next(stream).strip() == "$EndEntities", "incomplete entities")
            elif section == "$Elements":
                count, _, _, _ = map(int, next(stream).split())
                for _ in range(count):
                    dim, tag, kind, n = map(int, next(stream).split())
                    records = blocks.setdefault((dim, tag, kind), [])
                    for _ in range(n):
                        # The physical group covers the element regardless of
                        # its tag or orientation. --preserve-shell checks winding.
                        nodes = sorted(map(int, next(stream).split()[1:]))
                        records.append(struct.pack(">" + "Q" * len(nodes), *nodes))
                require(next(stream).strip() == "$EndElements", "incomplete elements")

    def digest(mapping):
        return hashlib.sha256(json.dumps(sorted(mapping.items())).encode()).hexdigest()

    grouped = {key: tags for key, tags in entities.items() if tags}
    members = hashlib.sha256()
    for (dim, tag, kind), records in sorted(blocks.items()):
        if (dim, tag) in grouped:
            members.update(struct.pack(">QQQQ", dim, tag, kind, len(records)))
            for record in sorted(records):
                members.update(record)
    return dict(physical_names=digest(names), physical_groups=digest(grouped),
                physical_members=members.hexdigest())


def exports(mesh, m):
    msh, dat = (mesh / ("midsurface_mesh." + ext) for ext in ("msh", "dat"))
    require(m["links"]["ok"] and not any(m[k] for k in (
        "surfaces_without_triangles", "unused_nodes", "volumes", "dat_without_thickness")),
        "invalid published mesh")
    xyz, faces = read_msh(msh)
    coords, elements = read_dat(dat)
    require(faces and faces == elements and xyz.keys() == coords.keys(),
            "MSH/PERMAS connectivity or node IDs differ")
    require(len(xyz) == m["nodes"] and len(faces) == m["triangles"] + m["quadrangles"]
            and sum(len(f) == 4 for f in faces.values()) == m["quadrangles"], "mesh counts differ")
    require(len({frozenset(f) for f in faces.values()}) == len(faces), "duplicate faces")
    require(xyz.keys() == {n for face in faces.values() for n in face}, "missing or unused nodes")
    for tag, p in xyz.items():
        require(len(p) == len(coords[tag]) == 3 and all(
            math.isfinite(x) and math.isclose(x, y, rel_tol=1e-12, abs_tol=1e-12)
            for x, y in zip(p, coords[tag])), f"coordinate mismatch at node {tag}")
    return signatures(xyz, faces, thicknesses(msh, dat, faces, m["dat_step"]))


def read_mesh(mesh, published, out):
    m = load(mesh / "midsurface_mesh.json")
    out.links("model", m["model_links"])
    out.links("shell", m["links"])
    out.high["meshed"] = m["meshed"]
    out.counts("shell", m, "unused_nodes surfaces_without_triangles volumes dat_without_thickness")
    out.fixed["dat_step"] = m["dat_step"]
    if m.get("sampled_chord_deviation") is not None:
        out.low["chord_deviation"] = m["sampled_chord_deviation"]
    if "volume_balance" in m:
        out.low["volume_difference"] = abs(m["volume_balance"]["relative_difference"])
    specification(m, out)
    if published:
        require(m["meshed"], "success without a shell")
        out.info.update(exports(mesh, m))


def command(path):
    args = load(path / "cmd.json")
    require(isinstance(args, list) and all(isinstance(s, str) for s in args)
            and Path(args[1]).stem == path.name and args.count("--output") == 1, "wrong command")
    for option in ("--output", "--midsurface-triangulation"):
        if option in args:
            i = args.index(option)
            require(i + 1 < len(args), "missing output path")
            del args[i:i+2]
    return args[1:]


def trial(path, historical):
    out = Measures()
    out.fixed["command"] = command(path)
    done = load(path / "done.json")
    require(done["name"] == path.name, "wrong trial name")
    code = done["code"]
    stopped = done["reason"] in ("time", "memory", "space")
    require(type(code) is int and ((code in (0, 1) and not done["reason"]) or (code < 0 and stopped)),
            f"unexpected return code {code}, reason {done['reason']}")
    out.info.update({k: done[k] for k in ("code", "reason", "seconds", "peak")})
    out.high.update(completed=not stopped, published=code == 0)
    mesh = path / "mesh"
    report = load(mesh / "report.json")
    tet = report["tet"]
    require(type(tet["certified"]) is bool, "invalid tet certificate")
    out.high["tet.certified"] = tet["certified"]
    out.counts("tet", tet, "zero_volume unresolved invalid_links boundary_faces_over_valence_two")
    for k in ("skin", "boundary"):
        out.counts(k, tet[k], "bad_edges bad_vertices bad_orientations missing_sites")
        for field in ("closed_manifold", "oriented"):
            out.high[k + "." + field] = tet[k][field]
    out.low["euler_gap"] = abs(tet["skin"]["euler"] - tet["boundary"]["euler"])
    out.links("filtered", report["stages"]["filtered"]["links"])

    log = (path / "gmsh.log").read_text(errors="replace")
    require(log.strip(), "empty log")
    out.high["extension"] = (mesh / "extended_all.json").is_file()
    if out.high["extension"]:
        try:
            ext = json.loads((mesh / "extended_all.json").read_bytes())
        except json.JSONDecodeError as exc:
            # Old interrupted jobs left an open stream while meshing. Do not
            # credit a partial certificate, or tolerate it on a new run.
            if not (historical and stopped and "after the mid-surface model" in log):
                raise ValueError(f"extended_all.json: {exc}") from exc
            out.notes.append("truncated historical extension report, links unavailable")
        else:
            out.links("extension", ext["links"])

    if (mesh / "midsurface_mesh.json").is_file():
        require(out.high["extension"], "missing extension report before meshing")
        read_mesh(mesh, code == 0, out)
    else:
        require(code != 0, "success without mesh report")
        matched = re.search(r"Mid-surface model: (\d+) disconnected vertex links, "
                            r"(\d+) duplicate faces", log)
        if matched:
            out.low["model.split_links"], out.low["model.duplicate_faces"] = map(int, matched.groups())
        elif "after the mid-surface model" in log:
            out.notes.append("no model counts in log")
    if code != 0:
        require(not any((mesh / ("midsurface_mesh." + ext)).exists() for ext in ("msh", "dat")),
                "failed trial published an export")
    else:
        distances = load(path / "dist.json")
        require(distances["case"] == path.name, "wrong distance report")
        out.fixed["placement"] = distances["placement"]
        for side in ("off_to_mesh", "mesh_to_off"):
            for key in ("p95_mm", "max_mm", "degenerate_triangles"):
                out.low[f"{side}.{key}"] = distances[side][key]
            for key in ("pct_within_1mm", "pct_within_2mm"):
                out.high[f"{side}.{key}"] = distances[side][key]
    return out


def table(row):
    """One record of the strengthened, reference-based TRI/QUAD audit."""
    out = Measures()
    require(not row.get("error"), row.get("error"))
    grades = {"review": 0, "good": 1, "perfect": 2}
    for key in ("surface", "shell"):
        out.high[key] = grades[row[key]]
    out.fixed.update(valence_ref=row["valence_ref"], gauges=row["gauges"])
    out.high["shell_match"] = int(row["shell_match"])
    for k in ("reasons", "differences", "line_issues", "surface_issues"):
        out.failures.extend(k + "." + problem for problem in row[k].split())
    out.high["requirements"] = int(row["requirements"])
    out.high["criteria"] = int(row["criteria"])
    out.low["unmet"] = out.high["requirements"] - out.high["criteria"]
    require(0 <= out.high["criteria"] <= out.high["requirements"] and
            out.high["shell_match"] in (0, 1) and int(row["elements"]) > 0,
            "invalid score or element count")
    for key in ("unused", "disconnected_links", "duplicate_faces", "above_10pct"):
        out.low[key] = int(row[key])
    out.low["fraction_above_10pct"] = out.low["above_10pct"] / int(row["elements"])
    for key in ("mean_error", "p95_error", "max_error", "surface_both", "shell_both"):
        out.low[key] = float(row[key])
    out.low["volume_difference_pct"] = abs(float(row["volume_difference_pct"]))
    for key in ("free_ref", "free_mesh", "triple_ref", "triple_mesh", "quadruple_ref",
                "quadruple_mesh", "edges_2_above_10pct", "edges_2_max"):
        if row[key]:
            out.low[key] = float(row[key])
    return out


def records(path):
    with path.open(newline="") as stream:
        for row in csv.DictReader(stream):
            require(None not in row and None not in row.values(), f"malformed row in {path}")
            yield row


def index(path):
    if path.is_file():
        return keyed(records(path), "case", "mode")
    if (path / "etapes.csv").is_file():
        return keyed(records(path / "etapes.csv"), "piece", "variante")
    return {(p.parent.name, p.parent.parent.name): {} for p in path.glob("*/*/cmd.json")}


def keyed(rows, name, variant):
    result = {}
    for row in rows:
        key = row[name], row[variant]
        require(all(part not in ("", ".", "..") and Path(part).name == part for part in key),
                f"invalid key {key}")
        require(key not in result, f"duplicate row {key}")
        result[key] = row
    return result


def selection(args, ref):
    chosen = set()
    for name in args.case or [None]:
        for variant in args.variant or [None]:
            hits = {key for key, row in ref.items()
                    if (name is None or name == key[0] or name == row.get("alias", "")[-2:])
                    and (variant is None or key[1] == variant)
                    and (not args.principal or row.get("principal") == "1")}
            require(hits, f"no matching reference for {name or '*'} / {variant or '*'}")
            chosen.update(hits)
    return sorted(chosen)


def evaluate(path, ref, key, historical, details, preserve_groups=False):
    name, variant = key
    if path.is_dir():
        folder = path / variant / name
        result = trial(folder, historical)
        mesh = folder / "mesh"
    else:
        require(key in ref, "missing CSV row")
        result = table(ref[key])
        if details:
            folder = details / variant
            if (folder / "cases").is_dir():
                folder /= "cases"
            mesh = folder / name / "mat"
            require(load(mesh / "report.json")["tet"]["certified"] is True, "uncertified tetrahedra")
            read_mesh(mesh, True, result)
            require(result.info["score"] == ref[key]["criteria"] + "/" + ref[key]["requirements"],
                    "CSV score disagrees with mesh report")
    if preserve_groups and "shell_geometry" in result.info:
        result.fixed.update(group_signatures(mesh / "midsurface_mesh.msh"))
    for k, value in {**result.low, **result.high}.items():
        require(math.isfinite(value), f"nonfinite {k}")
    json.dumps(vars(result), allow_nan=False)
    return result


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("baseline", type=Path)
    parser.add_argument("candidate", type=Path, nargs="?", help="omit to validate the baseline")
    parser.add_argument("--case", action="append", help="repeat for each case name or A96 alias number")
    parser.add_argument("--variant", action="append", help="variant or CSV mode, repeatable")
    parser.add_argument("--principal", action="store_true", help="use only primary trials in etapes.csv")
    parser.add_argument("--preserve-shell", action="store_true",
                        help="also require identical node tags, coordinates, ordered faces and MSH thicknesses")
    parser.add_argument("--preserve-groups", action="store_true",
                        help="also require identical MSH physical names, entity groups and group membership")
    parser.add_argument("--baseline-runs", type=Path, help="TRI/QUAD output root for the first CSV")
    parser.add_argument("--candidate-runs", type=Path, help="TRI/QUAD output root for the second CSV")
    parser.add_argument("--json", type=Path, help="write a new detailed JSON report")
    args = parser.parse_args(argv)
    if args.candidate and args.candidate.is_dir() != args.baseline.is_dir():
        parser.error("compare two trial directories or two CSV files")
    if args.baseline.is_dir() and (args.baseline_runs or args.candidate_runs):
        parser.error("the --*-runs options are only for CSV files")
    if args.candidate and bool(args.baseline_runs) != bool(args.candidate_runs):
        parser.error("supply both --*-runs paths for detailed comparison")
    if (args.preserve_shell or args.preserve_groups) and args.baseline.is_file() and not args.baseline_runs:
        parser.error("--preserve-shell and --preserve-groups require mesh outputs for CSV files")
    try:
        ref = index(args.baseline)
        candidate = index(args.candidate) if args.candidate and args.candidate.is_file() else {}
        keys = selection(args, ref)
    except (OSError, ValueError, KeyError, csv.Error) as exc:
        parser.error(str(exc))
    results = []
    for key in keys:
        item = dict(case=key[0], variant=key[1], issues=[])
        results.append(item)
        try:
            old = evaluate(args.baseline, ref, key, True, args.baseline_runs, args.preserve_groups)
            item["baseline"] = vars(old)
            if args.candidate:
                new = evaluate(args.candidate, candidate, key, False, args.candidate_runs, args.preserve_groups)
                item["candidate"] = vars(new)
                item["issues"] = old.compare(new)
                if args.preserve_shell:
                    for field in ("shell_geometry", "shell_thickness"):
                        if field in old.info and old.info[field] != new.info.get(field):
                            item["issues"].append(field + ": changed or missing")
        except (OSError, ValueError, KeyError, TypeError, IndexError, AssertionError, StopIteration,
                ZeroDivisionError, struct.error) as exc:
            item["issues"].append(f"{type(exc).__name__}: {exc}")
        for side in ("baseline", "candidate"):
            for note in item.get(side, {}).get("notes", []):
                print("NOTE", *key, side, note)
        for issue in item["issues"]:
            print("STOP", *key, issue)
    failures = sum(bool(x["issues"]) for x in results)
    print(f"{len(keys)} trials, {failures} blocked")
    if args.json:
        try:
            with args.json.open("x") as stream:
                json.dump(dict(trials=results, blocked=failures), stream, indent=2, allow_nan=False)
                stream.write("\n")
        except OSError as exc:
            parser.error(str(exc))
    return int(bool(failures))


if __name__ == "__main__":
    sys.exit(main())
