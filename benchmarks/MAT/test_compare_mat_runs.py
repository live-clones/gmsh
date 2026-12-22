"""Small, self-contained regression checks. No proprietary inputs or Gmsh build."""
import contextlib
import csv
import io
import json
from pathlib import Path
import tempfile
import unittest

import compare_mat_runs as compare


def write(path, data):
    path.write_text(json.dumps(data))


def patch(path, **updates):
    data = json.loads(path.read_text())
    data.update(updates)
    write(path, data)


def make_trial(root, variant="auto", part="part"):
    path = root / variant / part
    mesh = path / "mesh"
    mesh.mkdir(parents=True)
    write(path / "cmd.json", [str(root / "gmshMat"), part + ".stp", "--threads", "1",
                              "--midsurface-quads", "--output", str(mesh)])
    write(path / "done.json", dict(name=part, code=0, reason="", seconds=3, peak=100))
    (path / "gmsh.log").write_text("after the mid-surface model\n")
    skin = dict(closed_manifold=True, oriented=True, euler=2, bad_edges=0, bad_vertices=0,
                bad_orientations=0, missing_sites=0)
    tet = dict(skin=skin, boundary=skin, certified=True, zero_volume=0, unresolved=0,
               invalid_links=0, boundary_faces_over_valence_two=0)
    links = dict(ok=True, split_links=0, duplicate_faces=0, degenerate_faces=0, extra_fans=0,
                 invalid_faces=0, edge_components=1, boundary_components=1, junction_components=0,
                 junction_chains=0, closed_chains=0, euler=1)
    write(mesh / "report.json", dict(tet=tet, stages=dict(filtered=dict(links=links))))
    write(mesh / "extended_all.json", dict(links=links))
    criterion = dict(name="edge ratio", limit_99=5, limit_all=10, elements=1, met=True,
                     beyond_all=0, beyond_99=0, worst=1.)
    spec = dict(target=2, least_allowed=2, most_allowed=4, shortest_edge=2., longest_edge=2.,
                edges=4, edges_under=0, edges_over=0, criteria=[criterion], holes=[], met=4, requirements=4)
    write(mesh / "midsurface_mesh.json", dict(
        model_links=links, links=links, meshed=True, dat_step=.1, dat_without_thickness=0, unused_nodes=0,
        volumes=0, surfaces_without_triangles=0, size=2, triangles=0, quadrangles=1, nodes=4, specification=spec))
    distance = dict(p95_mm=.01, max_mm=.02, degenerate_triangles=0, pct_within_1mm=100, pct_within_2mm=100)
    write(path / "dist.json", dict(case=part, placement="fixed", off_to_mesh=distance, mesh_to_off=distance))
    (mesh / "midsurface_mesh.msh").write_text(
        '$MeshFormat\n4.1 0 8\n$EndMeshFormat\n$Nodes\n1 4 1 4\n2 1 0 4\n1\n2\n3\n4\n'
        '0 0 0\n2 0 0\n2 2 0\n0 2 0\n$EndNodes\n$Elements\n1 1 5 5\n2 1 3 1\n5 1 2 3 4\n'
        '$EndElements\n$ElementData\n1\n"MAT local thickness"\n1\n0\n3\n0\n1\n1\n5 1.26\n$EndElementData\n')
    (mesh / "midsurface_mesh.dat").write_text(
        '$COOR\n1 0 0 0\n2 2 0 0\n3 2 2 0\n4 0 2 0\n$ELEMENT TYPE = QUAD4 ESET = s\n5 1 2 3 4\n'
        '$GEODAT SHELL CONT = THICK NODES = ALL\ns 1.3\n$ELPROP\ns GEODAT = s MATERIAL = m\n$FIN\n')
    return path


class RunComparison(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.before, self.after = self.root / "before", self.root / "after"
        self.ref = make_trial(self.before)
        self.run = make_trial(self.after)
        self.report = self.run / "mesh/midsurface_mesh.json"

    def run_cli(self, *args, status=0):
        stream = io.StringIO()
        with contextlib.redirect_stdout(stream), contextlib.redirect_stderr(stream):
            try:
                code = compare.main(list(map(str, args)))
            except SystemExit as error:
                code = error.code
        self.assertEqual(code, status, stream.getvalue())
        return stream.getvalue()

    def compare(self, *args, status=0):
        return self.run_cli(self.before, self.after, *args, status=status)

    def test_select_and_require_all_trials(self):
        make_trial(self.before, "fine")
        (self.before / "etapes.csv").write_text("piece,variante,alias,principal\n"
                                                "part,auto,Piece 01,1\npart,fine,Piece 01,0\n")
        self.run_cli(self.before)
        report = self.root / "results.json"
        self.compare("--case", "01", "--principal", "--json", report)
        self.assertEqual(json.loads(report.read_text())["blocked"], 0)
        self.assertIn("part fine", self.compare(status=1))
        self.compare("--variant", "auto")
        self.compare("--case", "unknown", status=2)
        self.compare("--variant", "auto", "--json", report, status=2)

    def test_settings_and_certificates(self):
        path = self.run / "cmd.json"
        args = json.loads(path.read_text())
        write(path, args + ["--midsurface-triangulation", "tmp.msh"])
        self.compare()
        args[3] = "2"
        write(path, args)
        report = self.run / "mesh/report.json"
        data = json.loads(report.read_text())
        data["tet"]["certified"] = False
        data["tet"]["boundary"]["missing_sites"] = 1
        write(report, data)
        patch(self.report, model_links=dict(ok=False, split_links=1, duplicate_faces=1, extra_fans=1,
                                           invalid_faces=0, degenerate_faces=0))
        result = self.compare(status=1)
        for key in ("command", "tet.certified", "boundary.missing_sites", "model.split_links"):
            self.assertIn(key, result)

    def test_truncated_extension_only_allowed_in_interrupted_reference(self):
        ext = Path("mesh/extended_all.json")
        (self.run / ext).write_text('{"links":')
        self.assertIn("extended_all.json", self.compare(status=1))
        (self.run / ext).write_text((self.ref / ext).read_text())
        (self.ref / ext).write_text('{"links":')
        self.run_cli(self.before, status=1)
        patch(self.ref / "done.json", code=-15, reason="time")
        for ending in ("msh", "dat", "json"):
            (self.ref / "mesh" / ("midsurface_mesh." + ending)).unlink()
        self.assertIn("truncated historical", self.compare())
        (self.run / ext).unlink()
        self.assertIn("missing extension", self.compare(status=1))
        patch(self.run / "done.json", code=-15, reason="time")
        for ending in ("msh", "dat", "json"):
            (self.run / "mesh" / ("midsurface_mesh." + ending)).unlink()
        (self.run / ext).write_text('{"links":')
        self.assertIn("extended_all.json", self.compare(status=1))

    def test_loss_of_export_and_failed_publication(self):
        patch(self.run / "done.json", code=1)
        self.assertIn("published an export", self.compare(status=1))
        for ending in ("msh", "dat"):
            self.report.with_suffix("." + ending).unlink()
        patch(self.report, meshed=False)
        self.assertIn("published", self.compare(status=1))

    def test_damaged_exports(self):
        dat = self.report.with_suffix(".dat")
        source = dat.read_text()
        for token, replacement in (("s 1.3", "s 1.2"), ("5 1 2 3 4", "5 2 3 4 1"),
                                   ("4 0 2 0", "4 0 3 0"), ("$FIN", "")):
            with self.subTest(token=token):
                dat.write_text(source.replace(token, replacement))
                self.compare(status=1)
        dat.unlink()
        self.compare(status=1)

    def test_preserve_shell_across_runs(self):
        # An element tag can change on replay. A thickness change smaller
        # than the PERMAS rounding step must still be visible.
        msh = self.report.with_suffix(".msh")
        dat = self.report.with_suffix(".dat")
        msh.write_text(msh.read_text().replace("1 1 5 5", "1 1 6 6")
                       .replace("5 1 2 3 4", "6 1 2 3 4").replace("5 1.26", "6 1.26"))
        dat.write_text(dat.read_text().replace("5 1 2 3 4", "6 1 2 3 4"))
        self.compare("--preserve-shell")
        msh.write_text(msh.read_text().replace("6 1.26", "6 1.27"))
        self.assertIn("shell_thickness", self.compare("--preserve-shell", status=1))
        for path in (msh, dat):
            path.write_text(path.read_text().replace("6 1 2 3 4", "6 1 4 3 2"))
        self.assertIn("shell_geometry", self.compare("--preserve-shell", status=1))

    def test_preserve_groups(self):
        self.compare("--preserve-groups")  # Optional sections absent on both sides.
        original = self.ref / "mesh/midsurface_mesh.msh"
        replay = self.report.with_suffix(".msh")
        metadata = (
            '$PhysicalNames\n3\n1 3 "boundary line"\n1 5 "junction"\n2 3 "branch 2"\n$EndPhysicalNames\n'
            '$Entities\n0 2 1 0\n7 0 0 0 2 0 0 2 3 4 0\n8 0 0 0 0 2 0 1 5 0\n'
            '1 0 0 0 2 2 0 1 3 2 7 8\n$EndEntities\n')
        lines = '3 3 3 5\n1 7 1 1\n3 1 2\n1 8 1 1\n4 4 1'
        src = original.read_text().replace("$Nodes", metadata + "$Nodes").replace("1 1 5 5", lines)
        original.write_text(src)
        self.assertIn("physical_groups", self.compare("--preserve-groups", status=1))
        # Reordering names, group tags, blocks, and renumbering line elements is harmless.
        replay.write_text(src.replace('1 3 "boundary line"\n1 5 "junction"',
                                      '1 5 "junction"\n1 3 "boundary line"')
                          .replace("2 3 4 0", "2 4 3 0")
                          .replace(lines, '3 3 3 5\n1 8 1 1\n3 4 1\n1 7 1 1\n4 1 2'))
        self.compare("--preserve-shell", "--preserve-groups")
        for token, change, key in (
                ('"branch 2"', '"branch 3"', "physical_names"),
                ("1 3 2 7 8", "1 4 2 7 8", "physical_groups"),
                ("2 3 4 0", "2 3 6 0", "physical_groups"),
                ("3 1 2\n", "3 2 3\n", "physical_members")):
            with self.subTest(token=token):
                replay.write_text(src.replace(token, change))
                self.compare("--preserve-shell")
                self.assertIn(key, self.compare("--preserve-groups", status=1))
        replay.write_text(src.replace("$EndEntities", ""))
        self.assertIn("incomplete entities", self.compare("--preserve-groups", status=1))

    def test_improved_score_cannot_hide_short_edges(self):
        original = self.ref / "mesh/midsurface_mesh.json"
        spec = json.loads(original.read_text())["specification"]
        spec["criteria"][0].update(met=False, beyond_99=1, beyond_all=1, worst=15)
        spec.update(edges_over=1, longest_edge=6, met=2)
        patch(original, specification=spec)
        current = json.loads(self.report.read_text())["specification"]
        current.update(edges_under=4, shortest_edge=1, met=3)
        patch(self.report, specification=current)
        report = self.compare(status=1)
        self.assertIn("edges_under_fraction", report)
        self.assertIn("met.short_edges", report)

    def test_99_percent_on_changed_mesh_size(self):
        def result(n, beyond, absolute):
            m = json.loads(self.report.read_text())
            m["quadrangles"] = n
            met = beyond * 100 <= n and absolute == 0
            m["specification"]["met"] = 3 + int(met)
            m["specification"]["criteria"][0].update(
                elements=n, beyond_99=beyond, beyond_all=absolute, met=met, worst=12 if absolute else 6)
            out = compare.Measures()
            compare.specification(m, out)
            return out

        old = result(200, 1, 0)
        self.assertFalse(old.compare(result(100, 1, 0)))
        self.assertFalse(old.compare(result(300, 3, 0)))
        self.assertTrue(old.compare(result(99, 1, 0)))
        self.assertTrue(old.compare(result(100, 1, 1)))

    def test_lost_hole_and_changed_limits(self):
        spec = json.loads(self.report.read_text())["specification"]
        spec.update(holes=[dict(diameter=8., rosettes=2, centre_off=.001, elements=8)],
                    requirements=8, met=8)
        patch(self.ref / "mesh/midsurface_mesh.json", specification=spec)
        spec["criteria"][0]["limit_99"] = 6.
        spec["holes"][0]["rosettes"] = 1
        spec["met"] = 7
        patch(self.report, specification=spec)
        result = self.compare(status=1)
        self.assertIn("double_rows", result)
        self.assertIn("edge ratio.limits", result)
        spec.update(holes=[], requirements=4, met=4)
        patch(self.report, specification=spec)
        self.assertIn("holes", self.compare(status=1))

    def test_missing_or_changed_distances(self):
        p = self.run / "dist.json"
        patch(p, mesh_to_off=dict(p95_mm=1., max_mm=2., degenerate_triangles=0,
                                  pct_within_1mm=97, pct_within_2mm=100))
        self.assertIn("mesh_to_off.p95_mm", self.compare(status=1))
        p.unlink()
        self.compare(status=1)

    def test_reference_csv(self):
        row = dict(case="sample", mode="tri", valence_ref=2, gauges="4.0", surface="perfect",
                   shell="perfect", shell_match=1, requirements=10, criteria=10, reasons="",
                   unused=0, disconnected_links=0, duplicate_faces=0, above_10pct=0, elements=4,
                   mean_error=.01, p95_error=.02, max_error=.05, surface_both=.01, shell_both=.02,
                   volume_difference_pct=0, differences="", surface_issues="", line_issues="",
                   free_ref=.01, free_mesh=.01, triple_ref="", triple_mesh="", quadruple_ref="",
                   quadruple_mesh="", edges_2_above_10pct=0, edges_2_max=.01)
        a, b = self.root / "a.csv", self.root / "b.csv"

        def save(path, *rows):
            with path.open("w", newline="") as stream:
                writer = csv.DictWriter(stream, fieldnames=row)
                writer.writeheader()
                writer.writerows(rows)

        bad = dict(row, above_10pct=1, shell_match=0, reasons="curve_2", max_error=.15)
        save(a, row, dict(bad, mode="quad"))
        save(b, bad, dict(row, mode="quad"))
        self.run_cli(a, b, "--preserve-groups", status=2)
        result = self.run_cli(a, b, status=1)
        self.assertIn("tri above_10pct", result)
        self.assertIn("reasons.curve_2", result)
        self.run_cli(a, b, "--variant", "quad")
        save(b, row)
        self.assertIn("missing CSV row", self.run_cli(a, b, status=1))
        save(b, row, row)
        self.run_cli(a, b, status=2)
        save(b, dict(row, p95_error="nan"))
        self.assertIn("nonfinite", self.run_cli(a, b, "--variant", "tri", status=1))


if __name__ == "__main__":
    unittest.main()
