"""Run the selected upstream cases with GCC/gcov on Linux or the Yocto SDK."""
import csv
import gzip
import json
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import sys
import tempfile


MODULE = Path(__file__).resolve().parent
ROOT = MODULE.parent.parent
HEADER = ROOT / "Eigen/src/LU/Determinant.h"
# Anchor each target to an executable statement in the frozen product revision.
TARGETS = {
    "MatrixBase::determinant": (112, "return internal::determinant_impl"),
    "determinant_impl<1>::run": (43, "return m.coeff(0,0)"),
    "determinant_impl<2>::run": (52, "return (m.coeff(0,0)"),
}


def call(args, out, log, stdout=None, check=True):
    with log.open("a", encoding="utf-8") as stream:
        print("$ " + " ".join(map(shlex.quote, map(str, args))), file=stream, flush=True)
        return subprocess.run(args, cwd=out, stdout=stdout or stream, stderr=stream,
                              check=check).returncode


def coverage(out):
    archive, = out.glob("*.gcov.json.gz")
    with gzip.open(archive, "rt", encoding="utf-8") as stream:
        report = json.load(stream)
    entries = [f for f in report["files"] if Path(f["file"]).resolve() == HEADER]
    if len(entries) != 1:
        raise ValueError("gcov did not identify the pinned product header")
    lines = HEADER.read_text(encoding="utf-8").splitlines()
    evidence = {}
    for name, (number, anchor) in TARGETS.items():
        if anchor not in lines[number - 1]:
            raise ValueError("Product source differs at line %d" % number)
        records = [r for r in entries[0]["lines"] if r["line_number"] == number]
        calls = sum(r["count"] for r in records)
        evidence[name] = {"line": number, "line_hits": calls,
                          "status": ("EXECUTED" if calls else "NO_HIT") if records else "NO_DATA"}
    return evidence


def run(out, result):
    cxx = shlex.split(os.environ.get("CXX") or "g++")
    sdk = os.environ.get("SDKTARGETSYSROOT")
    result["build"] = "ERROR"
    flags = ["-std=c++17", "-O0", "-g", "-UNDEBUG", "--coverage", "-fprofile-abs-path",
             "-fno-inline", "-I", str(ROOT)]
    log = out / "build.log"
    call(cxx + ["--version"], out, log)
    call(cxx + flags + ["-c", str(MODULE / "test_determinant_modi.cpp"),
                        "-o", "lu.o"], out, log)
    call(cxx + ["--coverage", "lu.o", "-o", "test_lu"], out, log)
    result["build"] = "PASS"
    result["functional"] = "ERROR"
    emulator = ["qemu-aarch64", "-L", sdk] if sdk else []
    observations = out / "observations.csv"
    with observations.open("w", encoding="utf-8", newline="") as stream:
        code = call(emulator + ["./test_lu"], out, out / "run.log", stream, check=False)
    with observations.open(encoding="utf-8", newline="") as stream:
        rows = list(csv.DictReader(stream))
    expected = {(m, str(i), str(n)) for m in ("float_1x1", "double_2x2")
                for i in range(1, 11) for n in (26, 27)}
    observed = {(r["matrix"], r["repeat"], r["upstream_line"]) for r in rows}
    passed = sum(r["result"] == "PASS" for r in rows)
    result.update(exit_code=code, observations=len(rows), passed=passed)
    result["functional"] = "PASS" if code == 0 and observed == expected and passed == len(rows) == 40 else "FAIL"

    result["coverage"] = "NO_DATA"
    if not (out / "lu.gcda").is_file():
        raise ValueError("No runtime profile (lu.gcda)")
    if os.environ.get("GCOV"):
        gcov = shlex.split(os.environ["GCOV"])
    elif sdk and os.environ.get("TARGET_PREFIX") and shutil.which(os.environ["TARGET_PREFIX"] + "gcov"):
        gcov = [os.environ["TARGET_PREFIX"] + "gcov"]
    else:
        gcov = [subprocess.check_output(cxx + ["-print-prog-name=gcov"], text=True).strip()]
    call(gcov + ["--version"], out, out / "coverage.log")
    call(gcov + ["--json-format", "lu.gcda"], out, out / "coverage.log")
    result["targets"] = coverage(out)
    result["coverage"] = ("CONFIRMED" if all(t["status"] == "EXECUTED"
                           for t in result["targets"].values()) else "INCOMPLETE")


if __name__ == "__main__":
    parent = ROOT / "report" / "lu"
    parent.mkdir(parents=True, exist_ok=True)
    out = Path(tempfile.mkdtemp(prefix="run_", dir=parent))
    result = {"product": "d0af77d2dde283811ff7f89fcfbd7587db61cc92", "seed": 12345,
              "environment": "Yocto ARM64/QEMU" if os.environ.get("SDKTARGETSYSROOT") else "native GCC",
              "build": "PENDING", "functional": "NOT_RUN", "coverage": "NOT_MEASURED"}
    print("Result directory:", out, flush=True)
    try:
        run(out, result)
    except (OSError, subprocess.SubprocessError, ValueError, KeyError) as error:
        result["error"] = str(error)
    message = json.dumps(result, indent=2, ensure_ascii=False)
    (out / "summary.json").write_text(message + "\n", encoding="utf-8")
    print(message)
    sys.exit(0 if result["functional"] == "PASS" and result["coverage"] == "CONFIRMED" else 1)
