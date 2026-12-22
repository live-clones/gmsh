"""Stop gmshMat after extension, while it writes the diagnostic model."""
import json
import os
from pathlib import Path
import select
import subprocess
import sys
import tempfile


def interrupted(binary, root):
    # A FIFO makes the test independent of the speed of the two meshers.
    fifo = root / "diagnostic.msh"
    os.mkfifo(fifo)
    model = os.open(fifo, os.O_RDONLY | os.O_NONBLOCK)
    out = root / "run"
    case = Path(__file__).resolve().parent / "corpus" / "plate_60x40" / "plate_60x40.stp"
    # Keep the full triangulation (over 1 MiB) so the writer cannot finish
    # in the pipe buffer while the process reading the first byte wakes up.
    cmd = [binary, case, "--threads", "1", "--thickness", "4", "--mesh-size", "0.5",
           "--owned-extension", "--construction", "mat", "--simplify-model", "0", "--mesh-midsurface", "auto",
           "--midsurface-triangulation", fifo, "--output", out]
    try:
        env = dict(os.environ, GMSH_HOME=str(root), OMP_NUM_THREADS="1")
        with subprocess.Popen(cmd, cwd=root, env=env, stdout=subprocess.DEVNULL) as process:
            try:
                if not select.select([model], [], [], 60)[0] or not os.read(model, 1):
                    raise AssertionError("Diagnostic model was not started")
            finally:
                if process.poll() is None:
                    process.kill()
                process.wait()
    finally:
        os.close(model)
    for name in ("report.json", "extended_all.json"):
        with (out / name).open() as stream:
            data = json.load(stream)
        if not data:
            raise AssertionError("Empty checkpoint " + name)
    if any(out.glob("*.json.tmp")):
        raise AssertionError("A completed stage left an unpublished report")
    if (out / "midsurface_mesh.json").exists():
        raise AssertionError("An interrupted stage published a report")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(prefix="mat-checkpoints-") as tmp:
        interrupted(Path(sys.argv[1]).resolve(), Path(tmp))
