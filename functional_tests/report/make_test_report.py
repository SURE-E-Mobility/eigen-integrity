"""Test-only reporting tool adapted to the customer Google Test workbook."""
import argparse
import csv
import json
import shutil
from pathlib import Path
import sys
import tempfile

from openpyxl import load_workbook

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
    with (root / "lu_test_determinant_unit_test.json").open("x", encoding="utf-8") as stream:
        json.dump(data, stream, indent=2, ensure_ascii=False)
    return data


def write_row(sheet, row, values):
    for col, value in enumerate(values, 1):
        cell = sheet.cell(row, col, value)
        if isinstance(value, str):
            cell.data_type = "s"  # Test names and failure messages are literal text.


def generate(root, exit_code, timestamp):
    if not root.is_dir():
        raise ValueError(f"Result directory not found: {root}")
    destination = root / "SWUnitTestReport.xlsx"
    if destination.exists():
        raise ValueError(f"Report already exists: {destination}. Select a fresh batch or archive the report first.")
    data = unit_log(root, exit_code, timestamp)
    modules = {"lu": data}
    wb = load_workbook(TEMPLATE)
    try:
        # Fill the customer's summary, suite results and failure history in template order.
        summary = wb["Test_summary"]
        summary["C3"] = "Eigen"
        summary["C4"] = "d0af77d"
        summary["C6"] = timestamp[:10]
        summary["G11"] = "skipped"
        for index, (module, data) in enumerate(modules.items(), 1):
            result = wb.copy_worksheet(wb["Test_result"])
            result.title = f"Test_result_{index}"
            result["C3"] = module
            result["C4"] = data.get("timestamp")
            result["C5"] = data["tests"]
            result["C6"] = data["failures"]
            result["G8"] = "skipped"
            skipped = 0
            failure = None
            row = 4
            for i, suite in enumerate(data["testsuites"], 1):
                cases = suite["testsuite"]
                skip = sum(c.get("result") == "SKIPPED" or bool(c.get("skipped")) for c in cases)
                skipped += skip
                write_row(result, 8+i, [i, suite["name"], *(suite[k] for k in METRICS), skip])
                for case in cases:
                    if not case.get("failures"):
                        continue
                    if failure is None:
                        failure = wb.copy_worksheet(wb["Test_failure"])
                        failure.title = f"Test_failure_{index}"
                        failure["B2"] = module
                    for item in case["failures"]:
                        write_row(failure, row, [suite["name"], case["name"], item["failure"]])
                        row += 1
            write_row(summary, 11+index, [index, module, *(data[k] for k in METRICS), skipped])
        del wb["Test_result"]
        del wb["Test_failure"]
        # Publish only a fully saved workbook. Exclusive creation preserves Fixed Status on reruns.
        with tempfile.TemporaryFile() as staged:
            wb.save(staged)
            staged.seek(0)
            with destination.open("xb") as stream:
                try:
                    shutil.copyfileobj(staged, stream)
                except OSError:
                    stream.close()
                    destination.unlink()
                    raise
    finally:
        wb.close()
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
