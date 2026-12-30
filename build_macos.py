"""Build and test Mac wheels from a committed revision on Apple Silicon."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import platform
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parent
UV = ("uvx", "uv@0.14.0")
# Match the CPython and PyPy builds selected by cibuildwheel 4.4.0.
RUNTIMES = (
    "cpython-3.10", "cpython-3.11", "cpython-3.12", "cpython-3.13",
    "cpython-3.14", "cpython-3.14+freethreaded",
    "cpython-3.15", "cpython-3.15+freethreaded",
    "pypy-3.11", "pypy-3.12",
)


def build_wheel(work, sdist, target):
    runtime, arch = target
    request = f"{runtime}-macos-{'aarch64' if arch == 'arm64' else arch}-none"
    folder = work / request
    folder.mkdir()
    python = folder / "venv/bin/python"

    def run(*args):
        subprocess.run(args, cwd=folder, check=True, env=dict(os.environ, ARCHFLAGS=f"-arch {arch}"))

    print(f"Building {request}", flush=True)
    run(*UV, "venv", "--managed-python", "--python", request, "venv")
    run(*UV, "build", "--no-build-logs", "--wheel", "--python", python, "--out-dir", "raw", sdist)
    raw, = (folder / "raw").glob("*.whl")
    run("uvx", "--from", "delocate", "delocate-wheel", "--require-archs", arch, "-w", "checked", raw)
    wheel, = (folder / "checked").glob(f"*-macosx_*_{arch}.whl")
    run(*UV, "pip", "install", "--python", python, wheel, "pytest")
    run(python, "-I", "-m", "pytest", "-q", "-p", "no:cacheprovider", work / "source/tests")
    print(f"Passed {wheel.name}", flush=True)
    return wheel


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("revision", nargs="?", default="HEAD", help="Git commit or tag (default HEAD)")
    parser.add_argument("--quick", action="store_true", help="Only test CPython 3.14 on both architectures")
    args = parser.parse_args()
    if platform.system() != "Darwin" or platform.machine() != "arm64":
        parser.error("Run with native Python on an Apple Silicon Mac")
    subprocess.run(["arch", "-x86_64", "/usr/bin/true"], check=True)
    commit = subprocess.check_output(
        ["git", "rev-parse", "--verify", "--end-of-options", args.revision + "^{commit}"],
        cwd=ROOT, text=True,
    ).strip()
    print(f"Testing {commit} from a clean archive", flush=True)
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        source = work / "source"
        source.mkdir()
        subprocess.run(["git", "archive", "-o", work / "source.tar", commit], cwd=ROOT, check=True)
        subprocess.run(["tar", "-xf", work / "source.tar"], cwd=source, check=True)
        subprocess.run([*UV, "build", "--sdist", "--no-build-logs"], cwd=source, check=True)
        sdist, = (source / "dist").glob("*.tar.gz")
        runtimes = ("cpython-3.14",) if args.quick else RUNTIMES
        targets = [(runtime, arch) for runtime in runtimes for arch in ("arm64", "x86_64")]
        with ThreadPoolExecutor(max_workers=2) as pool:
            wheels = list(pool.map(lambda target: build_wheel(work, sdist, target), targets))
        subprocess.run(["uvx", "twine", "check", "--strict", *wheels], check=True)
        if not args.quick:
            output = ROOT / "wheelhouse"
            output.mkdir(exist_ok=True)
            dest = Path(tempfile.mkdtemp(prefix=f"macos-{commit[:12]}-", dir=output))
            for wheel in wheels:
                shutil.copy2(wheel, dest)
            print(f"{len(wheels)} tested wheels in {dest}")


if __name__ == "__main__":
    main()
