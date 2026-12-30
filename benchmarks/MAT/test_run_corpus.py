"""Exercise the corpus CLI with temporary files and simulated subprocesses."""
import importlib.util
import io
import json
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

spec = importlib.util.spec_from_file_location("mat_runner", Path(__file__).with_name("run_corpus.py"))
runner = importlib.util.module_from_spec(spec)
spec.loader.exec_module(runner)


class CorpusTest(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.manifest = self.root / "manifest.json"
        cases = []
        for name, verdict in [("plate", "perfect"), ("rib", "review"), ("panel", "review")]:
            (self.root / name).mkdir()
            for suffix in (".stp", "_midsurface.brep", ".json"):
                (self.root / name / (name + suffix)).touch()
            cases.append(dict(name=name, native=dict(thickness=4, verdict=verdict)))
        self.manifest.write_text(json.dumps(dict(cases=cases[:2], not_included=cases[2:])))
        self.certified = True
        self.empty = 0
        self.mat_code = 0
        self.meshed = True
        self.links = dict(ok=True, split_links=0, faces=2)
        self.final = "good"
        self.plate = "perfect"
        self.fail = None

    def simulate(self, command, log, environment):
        work = log.parent
        if log.name == "mat.log":
            self.mat_command = command
            mat = work / "mat"
            mat.mkdir()
            (mat / "extended_all.msh").touch()
            if self.meshed:
                (mat / "midsurface_mesh.msh").touch()
            (mat / "report.json").write_text(json.dumps(dict(tet=dict(certified=self.certified))))
            model = dict(meshed=self.meshed, surfaces_without_triangles=self.empty, volumes=0, unused_nodes=0,
                         dat_without_thickness=0)
            if self.links is not None:
                model["model_links"] = dict(ok=False, split_links=1)
                model["links"] = self.links
            (mat / "midsurface_mesh.json").write_text(json.dumps(model))
            return self.mat_code
        else:
            if work.name == self.fail:
                return 1
            quality = dict(verdict=self.plate if work.name == "plate" else "review",
                           interior_coverage=1., missing_area=0., off_truth_area=0.)
            if runner.EVALUATE_TRIANGLES in command:
                quality.update(evaluator="triangles-v1", worst_distance=0.)
                if command[-1].endswith("midsurface_mesh.msh"):
                    quality["final_mesh"] = dict(verdict=self.final, interior_coverage=.995, degenerate_triangles=0)
                    if self.final == "failed":
                        quality["final_mesh"] = dict(verdict="failed", error="missing mesh")
            else:
                self.assertIn(runner.EVALUATE, command)
                quality.update(mat_to_truth=dict(max=.01), free_edge_gap=dict(max=.08))
            (work / "quality.json").write_text(json.dumps(quality))
        return 0

    def replay(self, *args, status=0):
        out = Path(tempfile.mkdtemp(dir=self.root)) / "run"
        argv = ["run_corpus", "--manifest", str(self.manifest), "--corpus", str(self.root),
                "--output", str(out), *args]
        with patch.object(runner, "make_stage"), patch.object(runner, "run", self.simulate), \
                patch.object(sys, "argv", argv), patch.object(sys, "stdout", io.StringIO()), \
                patch.object(sys, "stderr", io.StringIO()):
            self.assertEqual(runner.main(), status)
        self.summary = json.loads((out / "results.json").read_text())
        return self.summary["results"]

    def test_strict_refinement(self):
        self.replay()
        self.assertNotIn("--strict-refinement", self.mat_command)
        for flags in [(), ("--midsurface-quads",)]:
            self.replay(*flags, "--strict-refinement")
            self.assertTrue(self.summary["strict_refinement"])
            self.assertEqual(self.mat_command.count("--strict-refinement"), 1)
        for flags in [("--no-mesh",), ("--chain", "fusion")]:
            with self.assertRaises(SystemExit) as exc:
                self.replay(*flags, "--strict-refinement")
            self.assertEqual(exc.exception.code, 2)

    def test_selection(self):
        self.assertEqual([r["name"] for r in self.replay()], ["plate"])
        self.assertEqual([r["name"] for r in self.replay("--all")], ["plate", "rib", "panel"])
        (self.root / "panel/panel.stp").unlink()
        with self.assertRaisesRegex(SystemExit, "panel"):
            self.replay("--all")

    def test_continues_after_evaluation_failure(self):
        # (an evaluator that did not run scores nothing: the run is
        # incomplete, not a case below its verdict)
        self.fail = "rib"
        rows = self.replay("--all", status=2)
        self.assertEqual([r["verdict"] for r in rows], ["perfect", "failed", "review"])
        self.assertEqual(rows[1]["stage"], "evaluation")
        self.assertIn("evaluation_error", rows[1])
        rows = self.replay("--all", "--midsurface-quads", "--check-final", status=2)
        self.assertEqual(rows[1]["final_issues"], ["evaluation"])
        self.assertNotIn("degenerate_triangles", rows[1]["final_issues"])

    def test_primary_regression(self):
        self.plate = "good"
        self.replay()
        self.plate = "review"
        self.replay(status=1)

    def test_bad_mesh_preserves_completed_surface(self):
        self.final = "failed"
        row, = self.replay(status=1)
        self.assertEqual(row["verdict"], "perfect")
        self.assertEqual(row["final_mesh"]["error"], "missing mesh")
        self.assertEqual(row["final_issues"], ["final_mesh.error"])

    def test_check_final(self):
        row, = self.replay("--check-final")
        self.assertEqual((row["verdict"], row["final_mesh"]["verdict"]), ("perfect", "good"))
        self.assertEqual(row["final_mesh"]["interior_coverage"], .995)
        self.assertEqual(row["final_issues"], [])
        for field in ("volumes", "dat_without_thickness", "surfaces_without_triangles"):
            self.assertEqual(runner.final_issues(dict(row, **{field: 1})), [field])
            self.assertEqual(runner.final_issues(dict(row, **{field: None})), [field])
        row["final_mesh"]["degenerate_triangles"] = 1
        self.assertEqual(runner.final_issues(row), ["degenerate_triangles"])
        for field, value in [("certified", False), ("empty", 1), ("final", "review")]:
            with self.subTest(field=field), patch.object(self, field, value):
                self.replay()
                self.replay("--check-final", status=1)

    def test_require_perfect(self):
        opts = ("--require-perfect", "--case", "plate")
        row, = self.replay(*opts, status=1)
        self.assertEqual(row["final_issues"], ["final_mesh.verdict"])
        self.final = "perfect"
        row, = self.replay(*opts)
        self.assertEqual(row["final_issues"], [])
        rows = self.replay("--require-perfect", status=1)
        self.assertEqual([r["name"] for r in rows], ["plate", "rib"])
        self.plate = "good"
        row, = self.replay(*opts, status=1)
        self.assertEqual(row["final_issues"], ["verdict"])
        self.plate = "perfect"
        self.links = None
        row, = self.replay(*opts, status=1)
        self.assertIn("links", row["final_issues"])
        with self.assertRaises(SystemExit):
            self.replay(*opts, "--no-mesh")

    def test_compact(self):
        self.fail = "rib"
        self.replay("--compact", "--case", "plate", "--case", "rib", status=2)
        cases, = self.root.glob("*/run/cases")
        self.assertTrue((cases / "plate/mat/midsurface_mesh.msh").is_file())
        self.assertTrue((cases / "plate/quality.json").is_file())
        self.assertFalse((cases / "plate/mat/extended_all.msh").exists())
        self.assertTrue((cases / "rib/mat/extended_all.msh").is_file())
        with self.assertRaises(SystemExit):
            self.replay("--compact", "--no-mesh")

    def test_without_final_mesh(self):
        for flags in [("--no-mesh",), ("--evaluator", "legacy")]:
            self.assertNotIn("final_mesh", self.replay(*flags)[0])
            with self.assertRaises(SystemExit) as exc:
                self.replay(*flags, "--check-final")
            self.assertEqual(exc.exception.code, 2)
        self.assertEqual(self.replay("--evaluator", "legacy")[0]["worst_distance"], .08)

    def test_historical_reports(self):
        self.links = None
        row, = self.replay("--check-final")
        self.assertNotIn("links", row)
        self.assertEqual(row["final_issues"], [])
        self.empty = 1
        row, = self.replay("--check-final", status=1)
        self.assertEqual(row["final_issues"], ["surfaces_without_triangles"])

    def test_unused_shell_nodes(self):
        self.assertEqual(runner.link_issues(dict(unused_nodes=1, links=self.links)), ["unused_nodes"])
        self.assertEqual(runner.link_issues(dict(unused_nodes=0, links=self.links)), [])

    def test_shell_links_are_independent_of_geometry(self):
        for links, issues in [
                (dict(ok=False, split_links=0, duplicate_faces=1), ["links.ok"]),
                (dict(ok=True, split_links=1), ["links.split_links"]),
                (dict(ok=True), ["links.split_links"]),
                (dict(ok=True, split_links=False), ["links.split_links"]),
                (dict(ok=1, split_links=0), ["links.ok"]),
                ("malformed", ["links.ok", "links.split_links"]),
                ({}, ["links.ok", "links.split_links"])]:
            with self.subTest(links=links):
                self.links = links
                row, = self.replay("--check-final", status=1)
                self.assertEqual(row["final_issues"], issues)
                self.assertEqual(row["verdict"], "perfect")
                self.assertEqual(row["final_mesh"]["verdict"], "good")
        self.links = dict(ok=False, split_links=1)
        for flags in [(), ("--midsurface-quads",), ("--evaluator", "legacy")]:
            row, = self.replay(*flags, status=1)
            self.assertEqual(row["links"], self.links)
        self.assertNotIn("links", self.replay("--no-mesh")[0])

    def test_export_blocked_after_meshing(self):
        self.mat_code = 1
        self.meshed = False
        self.links = dict(ok=False, split_links=1, faces=2,
                          split_nodes=[dict(tag=4)], chains=[dict(incidence=3, nodes=[1, 2])])
        row, = self.replay("--midsurface-quads", status=1)
        self.assertEqual((row["mat_returncode"], row["stage"]), (1, "topology"))
        self.assertEqual(row["links"], dict(ok=False, split_links=1, faces=2))
        self.assertEqual(row["final_issues"], ["links.ok", "links.split_links"])
        self.assertNotIn("final_mesh", row)
        self.empty = 1
        row, = self.replay(status=1)
        self.assertEqual(row["stage"], "mesh")
        self.assertIn("meshed", row["final_issues"])
        self.assertIn("surfaces_without_triangles", row["final_issues"])
        self.empty = 0
        self.links = dict(ok=False, split_links=0, faces=0)
        self.assertEqual(self.replay(status=1)[0]["stage"], "mesh")
        self.links = dict(ok=True, split_links=0)
        self.meshed = True
        row, = self.replay(status=1)
        self.assertEqual(row["stage"], "export")
        self.assertEqual(row["final_issues"], ["export"])


if __name__ == "__main__":
    unittest.main()
