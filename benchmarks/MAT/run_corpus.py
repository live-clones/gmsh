#!/usr/bin/env python3
"""Replay the MAT corpus: mid-surface of each case, scored against its truth.

Two chains, chosen with --chain:

  native (default), the benchmark recipe:
    1. gmshMat <case>.stp --thickness T --mesh-midsurface auto --checkpoints
       T is the largest thickness of the part. Gmsh extends each branch
       of the filtered MAT to the skin and cuts all the extensions together
       (extended_all.msh). Unless --no-mesh is set, Gmsh then meshes the
       resulting discrete model (midsurface_mesh.msh).
    2. Score extended_all.msh and, with triangles, the final mesh if requested.

  fusion, the chain of 25 November 2026:
    1. gmshMat --stage filtered --collapse-threshold 0.21 --no-wing-branches
       filtered MAT of the solid (the filter of 25 November)
    2. fuse.py --gentle --part                 fusion with the face-pairing walls
    3. Score the fusion.
    fuse.py and hybrid.py are taken from the directory given with --facepair.
    They are not distributed: they are in tools/facepair of the repository
    the evaluator was copied from on 25 November 2026 (contrib/MatGmsh/tools/
    README.txt), not in the repository of the module. Without them the
    fusion chain cannot run; the native chain, the default, needs neither.

Each case of corpus.json whose verdict recorded for the chain is good or
perfect is run by default. Use --all for the full manifest or repeat --case.
With --require-perfect the default selection includes every distributed
case. The surface and the exported shell must both be perfect.
A failed case or a drop below good on a previously good or perfect case
returns 1. A case the evaluator could not score (it did not run to its end:
NumPy or the C++ compiler missing, a crash; evaluation_error in results.json
gives the end of its log) is no verdict: the run returns 2, incomplete.
Recorded verdicts used the legacy evaluator.
When gmshMat reports shell links, a failed certificate or disconnected
vertex link also fails the run, independently of the geometry score.

Needs gmshMat and the shared Gmsh library in the build directory, Python with
NumPy, and a C++17 compiler (CXX, default c++). Fusion and legacy scoring
require SciPy. The legacy tessellator also needs OpenCASCADE (prefix
MATGMSH_OCC_ROOT, default
/opt/homebrew/opt/opencascade) and nlohmann/json.hpp (directory
MATGMSH_JSON_INCLUDE_DIR, default /opt/homebrew/include).

The directory layout the fusion and evaluation scripts expect is recreated under
<output>/stage (see contrib/MatGmsh/tools/README.txt).
"""
import argparse
import json
import os
import platform
import shutil
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ORDER = {"review": 0, "good": 1, "perfect": 2}

EVALUATE = r"""
import json, sys
from pathlib import Path
stage, case_dir, run_dir, out = (Path(p) for p in sys.argv[1:5])
sys.path.insert(0, str(stage / "MatGmsh-cleanup/tests/corpus"))
import projected_quality
quality = projected_quality.measure(case_dir, run_dir, 4000, "surface", True)
out.write_text(json.dumps(quality, indent=1, default=float) + "\n")
"""

EVALUATE_TRIANGLES = r"""
import json, sys
from pathlib import Path
stage, case_dir, surface, out = (Path(p) for p in sys.argv[1:5])
sys.path.insert(0, str(stage / "MatGmsh-cleanup/tests"))
sys.path.insert(0, str(stage / "MatGmsh-cleanup/tests/corpus"))
import surface_quality
final_mesh = Path(sys.argv[5]) if len(sys.argv) > 5 else None
quality = surface_quality.measure(case_dir, surface, final_mesh=final_mesh)
out.write_text(json.dumps(quality, indent=1, default=float, allow_nan=False) + "\n")
"""


def make_stage(stage, root, build, facepair=None):
    """The layout fuse.py and projected_quality.py were written for (fuse.py and
    hybrid.py from the directory facepair, if given)."""
    library = "libgmsh.dylib" if platform.system() == "Darwin" else "libgmsh.so"
    if not (build / library).is_file() or not (build / "gmshMat").is_file():
        raise SystemExit(f"{build} must hold gmshMat and {library}: build the targets shared and gmshMat")
    module = root / "contrib/MatGmsh"
    copies = [(module / "tools/evaluation/direct_midsurface_cases.py", "MatGmsh-cleanup/tests"),
              (root / "api/gmsh.py", "gmsh/api")]
    if facepair:
        copies += [(facepair / name, "MatGmsh-cleanup/tools/facepair") for name in ("fuse.py", "hybrid.py")]
    copies += [(module / "tools/evaluation" / name, "MatGmsh-cleanup/tests/corpus")
               for name in ("projected_quality.py", "label_branches.py", "run_corpus.py",
                            "generate_corpus.py", "tessellate.cpp", "surface_quality.py",
                            "triangle_distance.py", "triangle_distance.cpp")]
    for source, target in copies:
        (stage / target).mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, stage / target / source.name)
    (stage / "gmsh/build").mkdir(parents=True)
    (stage / "gmsh/build" / library).symlink_to(build / library)


def run(command, log, environment):
    with log.open("w") as stream:
        return subprocess.run(command, stdout=stream, stderr=subprocess.STDOUT, env=environment).returncode


def log_tail(log, lines=5):
    """The last lines of a log, in one line (what a failed program said)."""
    try:
        text = log.read_text(errors="replace").strip().splitlines()
    except OSError:
        return "no log"
    return " | ".join(line.strip() for line in text[-lines:]) or "no output"


def evaluate(name, source, surface, output, stage, work, environment, result,
             evaluator="legacy", final_mesh=None):
    """Keep the original evaluator for callers that do not select one."""
    started = time.monotonic()
    path = work / "quality.json"
    if evaluator == "legacy":
        # Names and places the frozen evaluator expects. The tessellator is shared.
        case_dir = output / "evaluation/corpus" / name
        run_dir = output / "evaluation/run" / name
        case_dir.mkdir(parents=True)
        run_dir.mkdir(parents=True)
        for suffix in (".stp", "_midsurface.brep", ".json"):
            (case_dir / (name + suffix)).symlink_to(source / (name + suffix))
        (run_dir / f"{name}_surface.msh").symlink_to(surface)
        command = [sys.executable, "-c", EVALUATE, str(stage), str(case_dir), str(run_dir), str(path)]
    elif evaluator == "triangles":
        command = [sys.executable, "-c", EVALUATE_TRIANGLES, str(stage), str(source), str(surface), str(path)]
        if final_mesh is not None:
            command.append(str(final_mesh))
    else:
        raise ValueError(f"Unknown evaluator: {evaluator}")
    if run(command, work / "evaluation.log", environment):
        # The evaluator did not run to its end (NumPy or the C++ compiler
        # missing, a crash): no score, not a verdict on the case.
        result["evaluation_error"] = log_tail(work / "evaluation.log")
        return result
    quality = json.loads(path.read_text())
    if evaluator == "triangles":
        result["evaluator"] = quality["evaluator"]
        if final_mesh is not None:
            final = quality["final_mesh"]
            if final["verdict"] == "failed":
                print(f"{name}: final mesh evaluation failed: {final['error']}", file=sys.stderr)
            elif final["verdict"] not in ORDER or not 0 <= final["interior_coverage"] <= 1:
                raise ValueError("Invalid final mesh score")
            result["final_mesh"] = final
        worst = quality["worst_distance"]
    else:
        worst = max(quality["mat_to_truth"]["max"],
                    quality["junction_gap"]["max"] if quality.get("junction_gap") else 0.,
                    quality["free_edge_gap"]["max"] if quality.get("free_edge_gap") else 0.)
    result.update(stage="done", verdict=quality["verdict"], missing_area=quality["missing_area"],
                  off_truth_area=quality["off_truth_area"], interior_coverage=quality["interior_coverage"],
                  worst_distance=worst, evaluation_seconds=time.monotonic() - started)
    return result


def fusion_case(case, source, work, output, stage, build, threads, environment, evaluator="legacy"):
    name, chain = case["name"], case["fusion"]
    result = dict(name=name, expected=chain["verdict"], verdict="failed", stage="mat")
    started = time.monotonic()
    command = [str(build / "gmshMat"), str(source / f"{name}.stp"), "--thickness", repr(chain["thickness"]),
               "--threads", str(threads), "--stage", "filtered", "--collapse-threshold", "0.21",
               "--no-wing-branches", "--checkpoints", "--output", str(work / "mat")]
    if run(command, work / "mat.log", environment):
        return result
    report = json.loads((work / "mat/report.json").read_text())
    result.update(certified=report["tet"]["certified"], stage="fusion", mat_seconds=time.monotonic() - started)
    started = time.monotonic()
    command = [sys.executable, str(stage / "MatGmsh-cleanup/tools/facepair/fuse.py"),
               str(work / "mat/filtered.msh"), str(source / f"{name}_mid_ext.brep"),
               repr(chain["fusion_thickness"]), str(work / "fusion.msh"), "--gentle", "--part",
               str(source / f"{name}.stp")]
    if run(command, work / "fusion.log", environment) or not (work / "fusion.msh").is_file():
        return result
    result.update(stage="evaluation", fusion_seconds=time.monotonic() - started)
    return evaluate(name, source, work / "fusion.msh", output, stage, work, environment, result, evaluator)


def native_case(case, source, work, output, stage, build, threads, environment, mesh,
                evaluator="legacy", midsurface_quads=False, strict_refinement=False):
    name, chain = case["name"], case["native"]
    result = dict(name=name, expected=chain["verdict"], verdict="failed", stage="mat")
    started = time.monotonic()
    command = [str(build / "gmshMat"), str(source / f"{name}.stp"), "--thickness", repr(chain["thickness"]),
               "--threads", str(threads)]
    if midsurface_quads:
        command.append("--midsurface-quads")
    if strict_refinement:
        command.append("--strict-refinement")
    command += ["--mesh-midsurface", "auto"] if mesh else ["--stage", "extended"]
    # (the extended MAT is scored from its file, a checkpoint)
    command += ["--checkpoints", "--output", str(work / "mat")]
    code = run(command, work / "mat.log", environment)
    surface = work / "mat/extended_all.msh"
    if (work / "mat/report.json").is_file():
        report = json.loads((work / "mat/report.json").read_text())
        result.update(certified=report.get("tet", {}).get("certified"))
    if mesh and (work / "mat/midsurface_mesh.json").is_file():
        model = json.loads((work / "mat/midsurface_mesh.json").read_text())
        result.update(meshed=model.get("meshed"), worst_triangle_gamma=model.get("worst_triangle_gamma"),
                      surfaces_without_triangles=model.get("surfaces_without_triangles"),
                      volumes=model.get("volumes"), dat_without_thickness=model.get("dat_without_thickness"),
                      triangles_under_0_3=model.get("triangles_under_0_3"))
        for key in ("construction", "unused_nodes", "ligaments_detected", "ligaments_repaired",
                    "volume_balance", "size", "mesh_passes", "sampled_chord_deviation", "offset_interface"):
            if key in model:
                result[key] = model[key]
        if "links" in model:
            # The certificate of the final shell (a shell with errors is
            # written with them). Keep the full chains and node coordinates
            # in midsurface_mesh.json.
            links = model["links"] if isinstance(model["links"], dict) else {}
            result["links"] = {k: links[k] for k in ("ok", "split_links", "faces", "invalid_faces",
                                                      "degenerate_faces", "duplicate_faces")
                               if k in links}
        if code:
            # meshed: the shell was written. A shell with errors is written,
            # then gmshMat ends on code 7 (the stage of the mesh): classified
            # as a shell that was not, topology or mesh, with the issue
            # errors (see final_issues); another code once meshed, export.
            if result["meshed"] is True and code != 7:
                result["stage"] = "export"
            elif (result["surfaces_without_triangles"] == 0 and link_issues(result)
                  and result.get("links", {}).get("faces") != 0):
                result["stage"] = "topology"
            else:
                result["stage"] = "mesh"
    if code or not surface.is_file():
        result["mat_returncode"] = code
        return result
    result.update(stage="evaluation", mat_seconds=time.monotonic() - started)
    final_mesh = work / "mat/midsurface_mesh.msh" if mesh and evaluator == "triangles" else None
    return evaluate(name, source, surface, output, stage, work, environment, result, evaluator, final_mesh)


def link_issues(result):
    """Historical gmshMat reports have no links field. Check both fields when present."""
    issues = []
    if result.get("unused_nodes", 0) != 0:
        issues.append("unused_nodes")
    if "links" not in result:
        return issues
    links = result["links"]
    if links.get("ok") is not True:
        issues.append("links.ok")
    count = links.get("split_links")
    if type(count) is not int or count != 0:
        issues.append("links.split_links")
    return issues


def final_issues(result, require_perfect=False):
    """Missing evidence also fails a strict check. Keep geometry and export checks separate."""
    stage = result.get("stage")
    # (the runner or the evaluator failed: the case has no score, and the
    # issues of a score would say what was not measured)
    if stage == "run":
        return ["run"]
    issues = [] if result.get("certified") is True else ["certified"]
    if require_perfect:
        if result.get("verdict") != "perfect":
            issues.append("verdict")
        if "links" not in result:
            issues.append("links")
        if "unused_nodes" not in result:
            issues.append("unused_nodes")
    if stage != "topology" and result.get("meshed") is not True:
        issues.append("meshed")
    # (a shell written with errors: gmshMat code 7, meshed)
    if stage in ("mesh", "topology") and result.get("meshed") is True:
        issues.append("errors")
    issues += link_issues(result)
    issues += [key for key in ("surfaces_without_triangles", "volumes") if result.get(key) != 0]
    # A blocked export has no thickness file or final geometry to score.
    if stage in ("mesh", "topology"):
        return issues
    if result.get("dat_without_thickness") != 0:
        issues.append("dat_without_thickness")
    if stage == "export":
        return issues + ["export"]
    if stage == "evaluation":
        return issues + ["evaluation"]
    mesh = result.get("final_mesh", {})
    if mesh.get("verdict") == "failed":
        return issues + ["final_mesh.error"]
    if mesh.get("degenerate_triangles") != 0:
        issues.append("degenerate_triangles")
    if ORDER.get(mesh.get("verdict"), -1) < ORDER["perfect" if require_perfect else "good"]:
        issues.append("final_mesh.verdict")
    return issues


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--output", type=Path, required=True, help="new working directory")
    parser.add_argument("--chain", choices=("native", "fusion"), default="native")
    parser.add_argument("--root", type=Path, default=HERE.parents[1], help="Gmsh source tree")
    parser.add_argument("--build", type=Path, help="Gmsh build directory (default <root>/build)")
    parser.add_argument("--corpus", type=Path, default=HERE / "corpus")
    parser.add_argument("--manifest", type=Path, default=HERE / "corpus.json")
    selection = parser.add_mutually_exclusive_group()
    selection.add_argument("--case", action="append", help="case name, may be repeated")
    selection.add_argument("--all", action="store_true", help="include review and not_included cases")
    parser.add_argument("--evaluator", choices=("triangles", "legacy"), default="triangles",
                        help="triangle distances (default), or the frozen evaluator of corpus.json")
    parser.add_argument("--no-mesh", action="store_true", help="native chain: do not mesh the mid-surface")
    parser.add_argument("--midsurface-quads", action="store_true", help="native: request a quad-dominant mesh")
    parser.add_argument("--strict-refinement", action="store_true",
                        help="native: do not take an automatic refinement that worsens other mesh requirements")
    parser.add_argument("--check-final", action="store_true",
                        help="require a certified MAT, complete shell export and at least good on the final mesh")
    parser.add_argument("--require-perfect", action="store_true",
                        help="include --check-final and require perfect on the surface and final mesh, "
                             "with a final shell link certificate and no unused nodes")
    parser.add_argument("--compact", action="store_true",
                        help="native: after successful evaluation remove intermediate MSH files, "
                             "keeping the final shell, scores, reports and logs")
    parser.add_argument("--threads", type=int, default=1)
    parser.add_argument("--facepair", type=Path,
                        help="fusion: directory of fuse.py and hybrid.py (not distributed: tools/facepair of the "
                             "repository of 25 November 2026)")
    args = parser.parse_args()
    if args.require_perfect:
        args.check_final = True
    if args.check_final and (args.chain != "native" or args.no_mesh or args.evaluator != "triangles"):
        parser.error("--check-final requires --chain native --evaluator triangles with meshing enabled")
    if args.chain != "native" and args.midsurface_quads:
        parser.error("--midsurface-quads requires --chain native")
    if args.no_mesh and args.midsurface_quads:
        parser.error("--midsurface-quads requires meshing")
    if args.strict_refinement and (args.chain != "native" or args.no_mesh):
        parser.error("--strict-refinement requires --chain native with meshing enabled")
    if args.compact and (args.no_mesh or args.chain != "native"):
        parser.error("--compact requires the native chain with meshing enabled")
    if args.chain == "fusion" and not (args.facepair and all((args.facepair / name).is_file()
                                                             for name in ("fuse.py", "hybrid.py"))):
        parser.error("--chain fusion requires --facepair, a directory holding fuse.py and hybrid.py: they are "
                     "not distributed (tools/facepair of the repository of 25 November 2026, see "
                     "contrib/MatGmsh/tools/README.txt); the native chain, the default, needs neither")
    root = args.root.resolve()
    build = (args.build or root / "build").resolve()
    output = args.output.resolve()
    manifest = json.loads(args.manifest.read_text())
    known = manifest["cases"] + manifest.get("not_included", [])
    if args.all:
        cases = known
    elif args.case:
        missing = sorted(set(args.case) - {case["name"] for case in known})
        if missing:
            raise SystemExit("Unknown cases in the manifest: " + ", ".join(missing))
        cases = [case for case in known if case["name"] in args.case]
    else:
        cases = [case for case in manifest["cases"]
                 if args.require_perfect or ORDER.get(case.get(args.chain, {}).get("verdict"), 0) >= ORDER["good"]]
    if args.require_perfect and not cases:
        raise SystemExit("No cases selected for --require-perfect")
    missing = [c["name"] for c in cases if c.get(args.chain, {}).get("verdict") not in ORDER]
    if missing:
        raise SystemExit(f"No {args.chain} verdict in the manifest for: " + ", ".join(missing))
    suffixes = [".stp", "_midsurface.brep", ".json"]
    if args.chain == "fusion":
        suffixes.append("_mid_ext.brep")
    absent = [case["name"] for case in cases
              if any(not (args.corpus / case["name"] / (case["name"] + suffix)).is_file() for suffix in suffixes)]
    if absent:
        raise SystemExit(f"Missing inputs in {args.corpus} ({', '.join(suffixes)}): " + ", ".join(absent))
    if args.chain == "fusion":
        incomplete = [c["name"] for c in cases if not {"thickness", "fusion_thickness"} <= c["fusion"].keys()]
        if incomplete:
            raise SystemExit("Missing fusion thickness settings in the manifest: " + ", ".join(incomplete))
    output.mkdir(parents=True, exist_ok=False)
    make_stage(output / "stage", root, build, args.facepair.resolve() if args.facepair else None)
    environment = dict(os.environ, OMP_NUM_THREADS="1", OPENBLAS_NUM_THREADS="1", MKL_NUM_THREADS="1",
                       PYTHONDONTWRITEBYTECODE="1")
    results = []
    score_final = args.chain == "native" and not args.no_mesh and args.evaluator == "triangles"
    print(f"chain {args.chain}, evaluator {args.evaluator}, {len(cases)} cases")
    extra = f" {'final':9} {'coverage':>9}" if score_final else ""
    print(f"{'case':32} {'expected':9} {'surface':9} {'coverage':>9} {'missing':>9} "
          f"{'off truth':>9} {'worst':>7}{extra} {'seconds':>8}")
    for case in cases:
        started = time.monotonic()
        source = args.corpus.resolve() / case["name"]
        work = output / "cases" / case["name"]
        work.mkdir(parents=True)
        try:
            if args.chain == "native":
                result = native_case(case, source, work, output, output / "stage", build, args.threads, environment,
                                     not args.no_mesh, args.evaluator, args.midsurface_quads,
                                     args.strict_refinement)
            else:
                result = fusion_case(case, source, work, output, output / "stage", build, args.threads, environment,
                                     args.evaluator)
        except (OSError, ValueError, KeyError, TypeError) as error:
            result = dict(name=case["name"], expected=case[args.chain]["verdict"], verdict="failed",
                          stage="run", error=str(error))
            print(f"{case['name']}: {error}", file=sys.stderr)
        result["seconds"] = time.monotonic() - started
        if score_final:
            result["final_issues"] = final_issues(result, args.require_perfect)
        if (args.compact and result["stage"] == "done" and result.get("meshed") is True
                and result.get("final_mesh", {}).get("verdict") != "failed"):
            for name in ("source", "skin", "raw", "filtered", "flattened", "extended_all",
                         "extended_all_classified"):
                (work / "mat" / (name + ".msh")).unlink(missing_ok=True)
        results.append(result)
        obtained = result["verdict"] if result["stage"] == "done" else "failed:" + result["stage"]
        scores = (f"{result['interior_coverage']:9.5f} {result['missing_area']:9.3f} "
                  f"{result['off_truth_area']:9.3f} {result['worst_distance']:7.3f}"
                  if result["stage"] == "done" else f"{'':9} {'':9} {'':9} {'':7}")
        if score_final:
            final = result.get("final_mesh")
            if final and final["verdict"] in ORDER:
                scores += f" {final['verdict']:9} {final['interior_coverage']:9.5f}"
            else:
                scores += " failed            -" if final else " -                 -"
        print(f"{result['name']:32} {result['expected']:9} {obtained:9} {scores} {result['seconds']:8.1f}", flush=True)
    summary = dict(chain=args.chain, evaluator=args.evaluator, threads=args.threads, no_mesh=args.no_mesh,
                   strict_refinement=args.strict_refinement,
                   midsurface_quads=args.midsurface_quads, check_final=args.check_final,
                   require_perfect=args.require_perfect, compact=args.compact, results=results)
    (output / "results.json").write_text(json.dumps(summary, indent=1) + "\n")
    below = [r["name"] for r in results
             if ORDER.get(r["verdict"], -1) < min(ORDER["good"], ORDER[r["expected"]])]
    lower = [r["name"] for r in results if ORDER.get(r["verdict"], -1) < ORDER[r["expected"]]]
    higher = [r["name"] for r in results if ORDER.get(r["verdict"], -1) > ORDER[r["expected"]]]
    uncertified = [r["name"] for r in results if r.get("certified") is False]
    unmeshed = [r["name"] for r in results if r.get("meshed") is False and r["stage"] != "topology"]
    bad_links = [r["name"] for r in results if link_issues(r) and r["stage"] != "mesh"]
    good = sum(ORDER.get(r["verdict"], -1) >= ORDER["good"] for r in results)
    print(f"\n{good} of {len(results)} surfaces are good or perfect.")
    if score_final:
        final_good = sum(ORDER.get(r.get("final_mesh", {}).get("verdict"), -1) >= ORDER["good"] for r in results)
        print(f"{final_good} of {len(results)} final meshes are good or perfect.")
        both = sum(r["verdict"] == r.get("final_mesh", {}).get("verdict") == "perfect" for r in results)
        print(f"{both} of {len(results)} cases are perfect on both geometries.")
    if lower:
        print("Below the recorded verdict: " + ", ".join(lower))
    if higher:
        print("Above the recorded verdict: " + ", ".join(higher))
    if uncertified:
        print("MAT certificate failed: " + ", ".join(uncertified))
    if unmeshed:
        print("Mid-surface not meshed: " + ", ".join(unmeshed))
    if bad_links:
        print("Final shell topology failed: " + ", ".join(bad_links))
    if below:
        print("Failed or below good: " + ", ".join(below))
    # (the evaluator or the runner failed: these cases have no score, and the
    # run says nothing of them)
    unscored = [r for r in results if r["stage"] in ("evaluation", "run")]
    for r in unscored:
        print("Not scored, the %s failed: %s: %s" % ("evaluator" if r["stage"] == "evaluation" else "runner",
                                                    r["name"], r.get("evaluation_error") or r.get("error", "")))
    if unscored:
        return 2
    if args.check_final:
        failed = [r["name"] for r in results if r["final_issues"]]
        if failed:
            print("Failed final check: " + ", ".join(failed))
            return 1
    final_errors = any(r.get("final_mesh", {}).get("verdict") == "failed" for r in results)
    return 1 if below or final_errors or bad_links else 0


if __name__ == "__main__":
    sys.exit(main())
