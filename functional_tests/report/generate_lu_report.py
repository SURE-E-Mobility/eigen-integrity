"""Test-only reporting tool adapted to the customer Google Test workbook."""
import argparse
import csv
import json
import subprocess
import shutil
from pathlib import Path
import sys
import tempfile


METRICS = ("tests", "failures", "disabled", "errors")
TEMPLATE = Path(__file__).resolve().with_name("SoftwareUnitTestReport_template.xlsx")


def unit_log(root, exit_code, timestamp):
    matrices = ("float_1x1", "double_2x2")
    checks = {"26": "identity_determinant", "27": "product_determinant"}
    expected = {(m, line, str(i)) for m in matrices for line in checks for i in range(1, 11)}
    observed = {}
    with (root / "observations.csv").open(newline="", encoding="utf-8") as stream:
        for row in csv.DictReader(stream):
            key = row["matrix"], row["upstream_line"], row["repeat"]
            if key not in expected or key in observed or row["result"] not in ("PASS", "FAIL"):
                raise ValueError(f"Invalid or duplicate observation: {key}")
            observed[key] = row
    if observed.keys() != expected:
        raise ValueError("Incomplete observations; see observations.csv and run.log")
    suites = []
    for matrix in matrices:
        cases = []
        for line, name in checks.items():
            case = {"name": name, "status": "RUN", "result": "COMPLETED", "classname": matrix}
            failures = []
            for i in range(1, 11):
                row = observed[matrix, line, str(i)]
                if row["result"] == "FAIL":
                    failures.append({"failure": f"test/determinant.cpp:{line}, repeat {i}, "
                                     f"actual={row['actual']}, expected={row['expected']}"})
            if failures:
                case["failures"] = failures
            cases.append(case)
        suites.append({"name": matrix, "tests": len(cases), "disabled": 0, "errors": 0,
                       "failures": sum("failures" in c for c in cases), "testsuite": cases})
    data = {k: sum(s[k] for s in suites) for k in METRICS}
    if exit_code != int(data["failures"] > 0):
        raise ValueError(f"Process exit {exit_code} conflicts with observations or indicates a crash")
    data.update(name="AllTests", timestamp=timestamp, testsuites=suites)
    path = root / "lu_test_determinant_unit_test.json"
    with path.open("x", encoding="utf-8") as stream:
        json.dump(data, stream, indent=2, ensure_ascii=False)
    return path


def write_customer_report(json_path, destination):
    # The provided script expects a test_logs folder and an externally defined target path.
    with tempfile.TemporaryDirectory() as temp:
        work = Path(temp).resolve()
        logs = work / "test_logs"
        logs.mkdir()
        target = work / "target_logs"
        target.mkdir()
        shutil.copyfile(json_path, logs / json_path.name)
        shutil.copyfile(TEMPLATE, logs / TEMPLATE.name)
        subprocess.run([sys.executable, "-c",
                        "import runpy, sys; runpy.run_path(sys.argv[1], "
                        "init_globals={'json_directory_path_target': sys.argv[2]})",
                        str(TEMPLATE.with_name("make_test_report.py")), str(target)],
                       cwd=work, check=True)
        with (logs / "SWUnitTestReport.xlsx").open("rb") as source, destination.open("xb") as output:
            try:
                shutil.copyfileobj(source, output)
            except OSError:
                output.close()
                destination.unlink()
                raise


def generate(root, exit_code, timestamp):
    destination = root / "SWUnitTestReport.xlsx"
    if destination.exists():
        raise ValueError(f"Report already exists: {destination}")
    write_customer_report(unit_log(root, exit_code, timestamp), destination)
    print(destination)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Create the Eigen LU JSON and customer workbook.")
    parser.add_argument("results", type=Path, help="Directory containing the selected module results")
    parser.add_argument("exit_code", type=int)
    parser.add_argument("timestamp")
    args = parser.parse_args()
    try:
        generate(args.results.resolve(), args.exit_code, args.timestamp)
    except (OSError, ValueError, KeyError, TypeError) as exc:
        sys.exit(f"Report generation failed: {exc}")
