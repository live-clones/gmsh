MAT benchmark CAD inputs
========================

Doghouse.stp, Sample2.stp, Sample3.stp and Sample4.stp are unchanged copies
of the original MatGmsh tests/<case>/<case>.stp inputs used in the
19 November 2026 filtered-MAT and free-boundary extension experiments.

Four manufactured inputs from the 20 November 2026 complex-case audit
are also included, unchanged from the audited STEP files:

  SteppedFilletedBracket.step - thickness changes, fillets and pierced ribs
  FlangedPipeT.step           - a hollow pipe T with three flanges
  DoubleShellCage.step        - two shells with radial webs and an annulus
  TwistedDuct.step            - a twisted elliptical duct with two windows

Their source generator is MatGmsh/tests/complex_manufactured_mat_cases.py.

Open the STEP directly, or use its companion GEO file, for example:

  gmsh benchmarks/MAT/Doghouse.geo

The GEO files import the original solid using OpenCASCADE and set first-order
surface mesh sizes: 0.3 for Doghouse and Sample2/3/4, and 0.175 for the four
manufactured cases. These sizes halve the edge-size settings used by the
23 November 2026 native performance audit (0.6 and 0.35 respectively).
They do not run the MAT pipeline. An OpenCASCADE-enabled Gmsh build is required.

Doghouse_mat.geo does run it: it includes Doghouse.geo, meshes the skin and
runs Plugin(MatGmsh) with thickness 4, which computes the mid-surface with the
recipe of gmshMat and shows its mesh (Gmsh built with ENABLE_MATGMSH; about
20 s):

  gmsh benchmarks/MAT/Doghouse_mat.geo

gmshMat preserves these GEO sizing bounds unless a positive --mesh-size is
supplied. When the input does not change Mesh.MeshSizeMin/Max, newly generated
skins default to h/10. Existing surface meshes are reused without remeshing.

cases.json records source paths, SHA-256 hashes and the historical MAT
parameters. current_surface_mesh_size records the current recommended size
in CAD units separately from the historical parameters. The thickness
parameters are 4 mm for Doghouse, Sample3 and
Sample4, and 4.5 mm for Sample2; these are calculation settings, not
independent measurements of maximum wall thickness.

For the manufactured cases the historical thickness parameter is 1.6 mm
for SteppedFilletedBracket and 1.2 mm for the other three. The manifest
also records the original CAD entity counts for import checks.

These files are source geometries, not validated reference midsurfaces.

Corpus of scored mid-surfaces
=============================

corpus/ holds 152 synthetic thin-walled parts whose exact mid-surface is
known, one directory per case:

  <case>.stp              the solid
  <case>_midsurface.brep  its exact mid-surface (the truth)
  <case>.json             metadata of the generator: thicknesses, role of
                          each CAD face, junction and free-edge fillets
  <case>_mid_ext.brep     face-pairing walls computed on 9 October 2026
                          (only for the cases scored with the fusion chain)

They are unchanged copies from the MatGmsh corpus of 220 cases (generator:
contrib/MatGmsh/tools/evaluation/generate_corpus.py), checked against the
SHA-256 of the campaigns. The 152 are the cases whose mid-surface is
graded "perfect" or "good" by at least one of the two chains of this tree:

  native, the benchmark recipe of 29 November 2026, 118 perfect and 32 good:
    1. gmshMat <case>.stp --thickness T --collapse-threshold 0
               --mesh-midsurface 0 --flatten-cusps
       The benchmark flattens the cusps, which gmshMat and the Midsurfacer
       window have always done since 22 December 2026 (--flatten-cusps is
       no longer an option). The same run today (run_corpus.py):
         gmshMat <case>.stp --thickness T --mesh-midsurface auto --checkpoints
       (the automatic size is asked for, 0 is no size; extended_all.msh is
       written with --checkpoints).
       T the largest thickness of the part. The MAT of contrib/MatGmsh,
       filtered (its wings removed whole, no collapse by thickness), then
       every branch extended to the skin and the extensions cut together
       (extended_all.msh); the result is also put in a discrete model and
       meshed (midsurface_mesh.msh, what is exported to PERMAS).
    2. projected_quality.measure(case, run, 4000, "surface", True) on
       extended_all.msh

  fusion, the chain of 25 November 2026, 59 perfect and 12 good:
    1. gmshMat <case>.stp --thickness t --stage filtered --collapse-threshold 0.21
       --no-wing-branches --checkpoints
       (filtered.msh is written with --checkpoints since 22 December 2026)
    2. fuse.py filtered.msh <case>_mid_ext.brep t fusion.msh --gentle --part <case>.stp
    3. projected_quality.measure(case, run, 4000, "surface", True) on fusion.msh
    The chain reuses the walls computed in October.

The evaluator gives the missing area and the area off the truth in units of
t^2, the interior coverage, the largest distance in units of t, and the
verdict

  perfect  coverage >= 0.999, off truth <= 0.1, largest distance <= 0.1 t
  good     coverage >= 0.99,  off truth <= 1,   largest distance <= 0.25 t
  review   otherwise

See contrib/MatGmsh/tools/README.txt for the origin of the scripts.

corpus.json records, for each case, the level, the family and the
thicknesses, and for each chain the thickness given, the scores and the
verdict (native: also the certificate of the MAT, the time on the machine of
the measures, and the mesh of the mid-surface: surfaces, triangles, worst
triangle (gamma), triangles under 0.3; fusion: the thickness of the fusion
and a summary of the MAT), and the SHA-256 of the files. Its list
"not_included" gives the scores of the 68 other cases.

Replaying the corpus
--------------------

  python3 benchmarks/MAT/run_corpus.py --output <new directory>
          [--chain native|fusion] [--evaluator triangles|legacy]
          [--case <name> ... | --all] [--corpus <directory>]
          [--midsurface-quads] [--strict-refinement]
          [--no-mesh] [--check-final] [--require-perfect]
          [--compact] [--facepair <directory>]
          [--threads n] [--build <build directory>]

By default the runner selects the recorded successes of the chosen chain
(150 native or 71 fusion). Repeat --case to select individual parts. To
measure the full corpus use --all --corpus <directory> with all 220 inputs
including the 68 under "not_included". The runner lists missing cases before
starting. Fusion also requires the wall files and the two thickness settings
in the manifest, supplied here only for the 71 recorded successes, and
--facepair, the directory of fuse.py and hybrid.py. They are not
distributed: they are in tools/facepair of the repository the evaluator was
copied from on 25 November 2026 (contrib/MatGmsh/tools/README.txt), not in
the repository of the module; without them the fusion chain cannot run.

The default evaluator (triangles-v1) measures point-to-triangle distances in
both directions. It meshes the reference at one sixth of its smallest local
thickness, represents each QUAD4 by four triangles around its centre and
checks all surface nodes and triangle centroids of the result. The verdict
uses the thresholds above. Its maximum includes both nodes and centroids
against the reference, as well as sampled free-edge and junction gaps.

For the native chain it scores extended_all.msh and midsurface_mesh.msh
separately. The runner prints both verdicts and coverages. In results.json
each case has verdict and interior_coverage for the extended MAT or fusion,
and final_mesh.verdict and final_mesh.interior_coverage for the final native
mesh when available. See cases/<name>/quality.json for detailed scores.
Use --evaluator legacy to reproduce the scoring method of corpus.json.
The recorded verdicts always come from that method. Changing the evaluator
can change a verdict even on identical geometry.

The native chain asks for the checkpoints (--checkpoints: extended_all.msh is
scored) and the automatic size of the mesh (--mesh-midsurface auto). The
planes are kept within their walls (the owned extension, no longer an option
since 22 December 2026). Use --midsurface-quads for a quad-dominant mesh.
Use --strict-refinement not to take an automatic refinement that improves
chord error at the expense of another mesh requirement or a row around
a hole. The original size can still fail a requirement. Compare both runs
and their exported meshes as described in COMPARE.md.
Use --no-mesh to stop after the extension. For example, to check a final mesh
with both options enabled, run

  python3 benchmarks/MAT/run_corpus.py --output /tmp/mat-plate \
      --case plate_60x40 --midsurface-quads --check-final

The exit code is nonzero on a failed case or if a previously good or perfect
surface falls to review. A recorded review may stay review. --check-final
also requires a valid MAT certificate, completed meshing and a good or
perfect final geometry. The reports must show zero empty surfaces, volumes,
missing export thicknesses and degenerate final triangles. See final_issues
in results.json for failed or missing checks. This option requires the native
chain, the triangles evaluator and meshing. Element quality and the separate
mesh specification are reported in cases/<name>/mat/midsurface_mesh.json.
The check does not assess mechanical accuracy or enforce that specification.

Use --require-perfect for parts with a known reference mid-surface.
It enables --check-final, requires a valid final link certificate, zero
unused nodes and a perfect geometric verdict on BOTH the extended surface
and the final mesh. By default this tests every distributed case, including
historical review cases. Use --case to restrict the selection, or --all
with --corpus to include the external cases.
For long native runs, --compact removes the intermediate MSH files of
each evaluated case, including extended_all.msh, even for a low score.
It preserves the final MSH and PERMAS export, scores, JSON and logs.
Omit it to inspect the intermediate geometry or replay from source.msh.

The native runner also records construction (mat, paired_profile or
wall_section or wall_section_offset), the final link certificate, unused nodes, ligament repair
counts and volume balance if available. A shell with errors (disconnected
links, duplicate faces, a folded quadrangle left...) is written, MSH and DAT,
and gmshMat ends on code 7: the run is classified stage=topology (an error of
the links) or stage=mesh, with the issue errors, and is not scored, even for
the legacy geometry evaluator. Older reports without a link certificate
remain readable. Check both file formats and the step in wall thickness with

  python3 -B benchmarks/MAT/test_shell_exports.py build/gmshMat --check-final

The runner needs gmshMat and the shared Gmsh library in the build directory,
Python with NumPy, and a C++17 compiler (CXX). Fusion and the legacy evaluator
require SciPy. The legacy tessellator needs OpenCASCADE and nlohmann/json (environment
variables MATGMSH_OCC_ROOT and MATGMSH_JSON_INCLUDE_DIR).

Historical timings with the legacy evaluator
--------------------------------------------

The native chain takes about five hours on one core for the 150 cases it
grades good or perfect (gmshMat on the machine of the measures: 4.8 hours,
of which 2.9 for the 46 assemblies and 1.6 for the four panels, the
largest panel_012, 31 minutes); the evaluation of a panel needs more
than 32 GB of memory. The fusion chain takes about one hour for its 71
cases (57 minutes on the machine of the measures), of which 34 minutes
for its five assemblies; the largest, assembly_036, needs 13 GB.

Included cases by level (* = good with the native chain, + = good or perfect
with the fusion chain only, otherwise perfect with the native chain):

  Level 1, single sheet (40 of 40):
    bend_135deg_r10, bend_135deg_r4, bend_45deg_r10, bend_45deg_r4,
    bend_90deg_r10, bend_90deg_r4, cone_panel, corrugated,
    cylinder_panel_R100_60deg, cylinder_panel_R30_90deg,
    cylinder_panel_R60_120deg, elbow_R40_r12, hat_r6, hem_gap0.4,
    hem_gap1.0, hem_gap2.0, joggle_h4, joggle_h8, omega_r6, pipe_R20,
    plate_120x30, plate_200x200, plate_60x40, plate_hole_r10, plate_hole_r4,
    plate_holes_3, saddle_k0.005, saddle_k0.01, sphere_cap_R50_40deg,
    sphere_cap_R80_25deg, strip_w12, strip_w20, strip_w8, tray_rb10_rc20,
    tray_rb6_rc10, tube_40x30_r6, tube_60x20_r8, u_channel_narrow,
    u_channel_r6, z_section_r6
  Level 2, junctions (28 of 28):
    bend_gusset_r2, channel_gusset_r0, channel_gusset_r2, corner_joint_r0*,
    corner_joint_r3*, inclined_rib_45deg_r2, inclined_rib_60deg_r2,
    pan_flange_r0, pan_flange_r3, partial_rib_r2, pipe_flange_r0,
    pipe_flange_r3, post_r0, post_r2*, ribbed_plate_2_r2, ribbed_plate_3_r2,
    t_junction_h20_r0, t_junction_h20_r2, t_junction_h20_r5,
    t_junction_h40_r0, t_junction_h40_r2, t_junction_h40_r5, tapered_rib_r2,
    tray_rib_r0, tray_rib_r2, waffle_3_r2, x_junction_r0, x_junction_r3
  Level 3, combinations and quirks (26 of 26):
    acute_corner_20deg, acute_corner_40deg, bead, bend_round_edges_r1.0,
    bend_round_edges_r1.5, bracket, bracket_round_edges,
    channel_holes_gussets, collar, cylinder_panel_ring_rib, dimple,
    hat_holes+, ligament_edge_gap2, ligament_edge_gap4, ligament_edge_gap8,
    ligament_holes_gap2, ligament_holes_gap4, ligament_holes_gap8,
    plate_round_edges_r1.0, plate_round_edges_r1.5, plate_tab_w8,
    ribbed_plate_holes, sliver_face, slotted_plate, split_faces,
    tray_two_ribs_hole
  Level 4, thickness varying from 2 to 6 (6 of 9):
    channel_t3_gusset_t6*, t_junction_t4_2*, t_junction_t6_3,
    thickness_step_4_2*, thickness_step_6_2+, thickness_step_6_4
  Level 5, small parts mixing many features (2 of 4):
    bracket_t3_hem, pan_ribs_flange_holes
  Level 6, objects on a large base plate (46 of 100):
    assembly_006, assembly_007, assembly_010, assembly_013*, assembly_016*,
    assembly_017, assembly_018, assembly_023*, assembly_028, assembly_030,
    assembly_032, assembly_033, assembly_034, assembly_036, assembly_039*,
    assembly_042*, assembly_043*, assembly_045*, assembly_046,
    assembly_047*, assembly_048*, assembly_052*, assembly_053,
    assembly_056*, assembly_059*, assembly_060, assembly_063*,
    assembly_065*, assembly_066*, assembly_068, assembly_070*, assembly_071,
    assembly_072, assembly_074, assembly_075*, assembly_077*, assembly_078*,
    assembly_080, assembly_082*, assembly_084*, assembly_087, assembly_090*,
    assembly_091, assembly_094, assembly_095, assembly_098
  Level 7, large curved trim panels (4 of 9):
    panel_009*, panel_012*, panel_015*, panel_019*

Cases left out, graded "review" by both chains (no file here):

  Level 4 (3):
    flush_step_6_2, ribbed_plate_t2_to_6, t_junction_t2_6
  Level 5 (2):
    crossmember, pipe_flange_bolts_gussets
  Level 6 (54):
    assembly_000, assembly_001, assembly_002, assembly_003, assembly_004,
    assembly_005, assembly_008, assembly_009, assembly_011, assembly_012,
    assembly_014, assembly_015, assembly_019, assembly_020, assembly_021,
    assembly_022, assembly_024, assembly_025, assembly_026, assembly_027,
    assembly_029, assembly_031, assembly_035, assembly_037, assembly_038,
    assembly_040, assembly_041, assembly_044, assembly_049, assembly_050,
    assembly_051, assembly_054, assembly_055, assembly_057, assembly_058,
    assembly_061, assembly_062, assembly_064, assembly_067, assembly_069,
    assembly_073, assembly_076, assembly_079, assembly_081, assembly_083,
    assembly_085, assembly_086, assembly_088, assembly_089, assembly_092,
    assembly_093, assembly_096, assembly_097, assembly_099
  Level 7 (5):
    panel_001, panel_005, panel_011, panel_013, panel_014
  Level 8 (4):
    doghouse_r0, doghouse_r1, trim_strip_000, trim_strip_001

What these verdicts do and do not say:

- The native verdicts were measured on 29 November 2026 on Linux (GCC 14.3),
  on the skin of size t/10 cached by the campaign. Replayed the same evening
  on that machine with run_corpus.py --chain native, which meshes the skin
  from the STEP file, the 150 cases kept their verdict, 140 of them with
  the same scores to the last digit; the 10 others are the cases whose
  manifest lists several thicknesses (panel_009, panel_012, panel_015,
  panel_019, thickness_step_4_2, thickness_step_6_4, t_junction_t4_2,
  t_junction_t6_3, channel_t3_gusset_t6, bracket_t3_hem), where the skin
  meshed from the STEP file is not the one of the campaign. The fusion
  verdicts were measured on 25 November 2026 and replayed from the STEP files
  on 26 November with the same scores to the last digit.
- The largest distance of the MAT to the truth is measured on a sample of
  its nodes, one in len(nodes) // 4000 (projected_quality.py): one in about
  250 on an assembly. A verdict decided by that distance can change with any
  change of the mesh of the result (another platform, another skin), the
  geometry being the same where it is largest.
- The legacy evaluator scores extended_all.msh. For the mesh exported to
  PERMAS (midsurface_mesh.msh), corpus.json records the worst triangle
  (gamma) under native.mesh. Of the 150 cases graded
  good or perfect by the native chain, 138 have no triangle under 0.3 and 5
  have one under 0.1: assembly_056, assembly_084, panel_012, panel_015 and
  panel_019.
- Doghouse.stp and the other inputs of the first section have no truth and
  no verdict.
