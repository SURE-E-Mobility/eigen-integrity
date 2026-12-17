"""Test-only reporting tool for module observations and the customer workbook."""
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


def unit_log(root, exit_code, timestamp, config):
    # A regression outside the upstream repeat loop is recorded once, at iteration 1.
    repeats = {suite["name"]: range(1, 2 if suite.get("once") else config["repeats"] + 1)
               for suite in config["suites"]}
    checks = {
        (suite["name"], line): {"name": spec} if isinstance(spec, str) else spec
        for suite in config["suites"] for line, spec in suite["checks"].items()
    }
    expected = {(name, line, str(i)): spec.get("occurrences", 1)
                for (name, line), spec in checks.items() for i in repeats[name]}
    variants = {variant: (suite["name"], set(lines))
                for suite in config["suites"] for variant, lines in suite.get("variants", {}).items()}
    selected = {}
    observed = {}
    with (root / "observations.csv").open(newline="", encoding="utf-8") as stream:
        for row in csv.DictReader(stream):
            name, line, iteration = row["matrix"], row["upstream_line"], row["repeat"]
            suite, valid_lines = variants.get(name, (name, None))
            if selected.setdefault((suite, iteration), name) != name:
                raise ValueError(f"Conflicting input variants: {suite}, repeat {iteration}")
            if valid_lines is not None and line not in valid_lines:
                raise ValueError(f"Unexpected check for input variant: {name}:{line}")
            key = suite, line, iteration
            rows = observed.setdefault(key, [])
            if len(rows) >= expected.get(key, 0) or row["result"] not in ("PASS", "FAIL"):
                raise ValueError(f"Invalid or excess observation: {key}")
            rows.append(row)
    expected = {
        (suite, line, iteration): count for (suite, line, iteration), count in expected.items()
        if selected.get((suite, iteration)) not in variants
        or line in variants[selected[suite, iteration]][1]
    }
    if {key: len(rows) for key, rows in observed.items()} != expected:
        raise ValueError("Incomplete observations; see observations.csv and run.log")
    suites = []
    for suite in config["suites"]:
        matrix = suite["name"]
        cases = []
        for line in suite["checks"]:
            spec = checks[matrix, line]
            upstream = spec.get("upstream", suite["upstream"])
            case = {"name": spec["name"], "status": "RUN", "result": "COMPLETED", "classname": matrix}
            failures = []
            recorded = False
            for i in repeats[matrix]:
                for index, row in enumerate(observed.get((matrix, line, str(i)), []), 1):
                    recorded = True
                    if row["result"] == "FAIL":
                        failures.append({"failure": f"test/{upstream}:{line}, repeat {i}, "
                                         f"check {index}, actual={row['actual']}, expected={row['expected']}"})
            if failures:
                case["failures"] = failures
            if not recorded:
                case.update(status="NOTRUN", result="SUPPRESSED")
            cases.append(case)
        suites.append({"name": matrix, "tests": len(cases), "errors": 0,
                       "disabled": sum(c["status"] == "NOTRUN" for c in cases),
                       "failures": sum("failures" in c for c in cases), "testsuite": cases})
    data = {k: sum(s[k] for s in suites) for k in METRICS}
    if exit_code != int(data["failures"] > 0):
        raise ValueError(f"Process exit {exit_code} conflicts with observations or indicates a crash")
    data.update(name="AllTests", timestamp=timestamp, testsuites=suites)
    path = root / config["log"]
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


def generate(root, exit_code, timestamp, config):
    destination = root / "SWUnitTestReport.xlsx"
    if destination.exists():
        raise ValueError(f"Report already exists: {destination}")
    write_customer_report(unit_log(root, exit_code, timestamp, config), destination)
    print(destination)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Create a module JSON log and the customer workbook.")
    parser.add_argument("results", type=Path, help="Directory containing the selected module results")
    parser.add_argument("exit_code", type=int)
    parser.add_argument("timestamp")
    parser.add_argument("config", type=Path)
    args = parser.parse_args()
    try:
        generate(args.results.resolve(), args.exit_code, args.timestamp,
                 json.loads(args.config.read_text(encoding="utf-8")))
    except (OSError, ValueError, KeyError, TypeError, subprocess.CalledProcessError) as exc:
        sys.exit(f"Report generation failed: {exc}")
