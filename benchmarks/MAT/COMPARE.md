# Comparing MatGmsh runs

From the Gmsh root, use Python 3 and the standard library. The checker reads
existing outputs. Keep the reference unchanged and replay into fresh folders.

```sh
tool=benchmarks/MAT/compare_mat_runs.py
python3 -B "$tool" reference
python3 -B "$tool" reference replay --principal --case 09 --case 15 --case 21
python3 -B "$tool" reference replay --preserve-shell
python3 -B "$tool" reference replay --preserve-shell --preserve-groups
python3 -B "$tool" reference replay --json comparison.json
python3 -B "$tool" control.csv replay.csv --variant quad
python3 -B "$tool" control.csv replay.csv --baseline-runs old --candidate-runs new
python3 -B benchmarks/MAT/test_compare_mat_runs.py
```

With only the reference argument, the checker validates the available evidence.
With two arguments, it requires every selected reference record in the second
run. Additional cases cannot offset a lost result. Exit status 0 means no
detected regression, 1 means a record is blocked and 2 means invalid arguments
or an unreadable index. Known problems may persist with status 0. Review
`NOTE` lines and keep the optional JSON report, which must be a new file.
It contains local identifiers, paths and measures for each trial.

Use `--preserve-shell` for changes expected to leave the exported shell intact.
This additional check compares node tags and coordinates, ordered element
corners, and the unrounded MSH thickness on every cell. Element numbers and
the order of records may differ. It does not check physical group labels.
Both export signatures are saved in the JSON report even without the flag.
Use `--preserve-groups` independently or together with `--preserve-shell` to
protect MSH 4.1 physical labels. This option checks names by dimension and
group number, physical tags on each entity, and the elements of grouped
entities, including lines. It ignores element numbers, record order and
corner order within each element. It accepts meshes without physical groups
and flags the addition or removal of groups. The optional JSON report places
the three signatures in `fixed` as `physical_names`, `physical_groups` and
`physical_members`. With CSV inputs both options require mesh output directories
for the reference and replay.

## Recorded STEP trials

Each directory holds `<variant>/<case>/{cmd.json,done.json,gmsh.log,mesh/}`.
The reference index, when present, is `etapes.csv` with columns `piece`,
`variante`, `alias`, `principal`. Otherwise the checker enumerates reference
commands. Repeat `--case` for full names or two-digit alias numbers and
`--variant` for variants. Each requested combination must exist. Use
`--principal` to select the primary trials from the reference index only.

The recorded command must match apart from the executable, output directory
and optional diagnostic triangulation. Archive the STEP, build and library
hashes separately. The checker compares completion, tetrahedral and surface
certificates, defect counts and topology at the available stages. It flags
truncated reports. For historical interruptions with a model in the log it
can recover the model defect counts and explicitly marks unreadable extension
certificates. A truncated candidate is always blocked.

Each publication needs a `dist.json` next to `done.json` with the original
OFF placement and both distance directions. The checker reads MSH 4.1 ASCII
and PERMAS, checks coordinates and ordered corners, and compares each thickness
to its PERMAS property after rounding by the declared step. It tracks individual
criteria, out-of-bounds counts and fractions, absolute-limit violations, edge
lengths, hole counts and rows. A change to a previously valid topology needs
review. For a 99% requirement the checker records the count and fraction,
blocking increases in excess of the 1% allowance. Absolute limits remain
strict even if the denominator changes.
The JSON includes elapsed time, memory and criterion extremes for
inspection. These resource measures have no machine-independent threshold.

## Synthetic reference surfaces

Use two CSV files from `check_reference.py`, keyed by case and mode. The check
covers grades, topology and geometry issues, specification totals and thickness
errors. Supply both run roots for the individual criteria and export checks.
The checker looks in `tri/<case>/mat` and `quad/<case>/mat`, also accepting
an intervening `cases` directory. A CSV alone cannot distinguish which specific
requirements were met.

Comparisons use a relative and absolute tolerance of 1e-12 for numerical
roundoff. Thresholds for the specification remain fixed. A blocked change
requires investigation, including the spatial distribution of defects and
the local CAD intent. The OFF distances are indicative. The checker does
not certify physical accuracy, missing features or self-intersections.
