#!/usr/bin/env python3
"""Compare public or student input/output pairs after building src/subc."""
import argparse
import os
from pathlib import Path
import sys

project_scripts = Path(__file__).resolve().parents[1] / "scripts"
environment_scripts = Path(__file__).resolve().parents[3] / "scripts"
for scripts_dir in (project_scripts, environment_scripts):
    if (scripts_dir / "common.py").is_file():
        sys.path.insert(0, str(scripts_dir))
        break
from common import OUTPUT_LIMIT, run_case as _run_case, show_difference


RUN_TIMEOUT = 5
STUDENT_CASES = ("valid1", "valid2", "invalid1", "invalid2")
INPUT_LIMIT = 1024 * 1024


def student_layout(project):
    """Validate the four required pairs without running any submitted code."""
    directory = Path(project) / "student-tests"
    problems, seen = [], set()
    for name in STUDENT_CASES:
        paths = [directory / (name + suffix) for suffix in (".c", ".out")]
        if any(p.is_symlink() or not p.is_file() for p in paths):
            problems.append(f"{name}: provide regular .c and .out files in student-tests/")
            continue
        try:
            if paths[0].stat().st_size > INPUT_LIMIT or paths[1].stat().st_size > OUTPUT_LIMIT:
                problems.append(f"{name}: input/output exceeds the 1-MiB/16-MiB limit")
                continue
            source, expected = (p.read_bytes() for p in paths)
        except OSError as exc:
            problems.append(f"{name}: cannot read pair: {exc}")
            continue
        if not source.strip():
            problems.append(f"{name}: input must be nonempty")
        if source in seen:
            problems.append(f"{name}: required inputs must be distinct")
        seen.add(source)
        if name.startswith("valid") and expected:
            problems.append(f"{name}: a valid input must have an empty .out file")
        if name.startswith("invalid") and not expected:
            problems.append(f"{name}: an invalid input must have a nonempty .out file")
    return problems


def run_case(project, source, actual_path, stderr_path):
    return _run_case(project, source, actual_path, stderr_path, timeout=RUN_TIMEOUT, relative=True)


def check(project, case=None, suite="public"):
    project = Path(project).resolve()
    tests = project / ("tests" if suite == "public" else "student-tests")
    if suite == "student":
        problems = student_layout(project)
        if problems:
            for problem in problems:
                print("FAIL: " + problem)
            return 1
    inputs = {p.stem for p in tests.glob("*.c")}
    outputs = {p.stem for p in tests.glob("*.out")}
    names = inputs | outputs if suite == "public" else set(STUDENT_CASES)
    if case:
        if case not in names:
            print(f"FAIL: unknown test {case!r}. Use a filename stem, such as CASE=sample.")
            print("Available tests: " + (", ".join(sorted(names)) or "(none)"))
            return 1
        names = {case}
    if not names:
        print("No tests found. Add matching tests/<name>.c and tests/<name>.out files.")
        return 1
    results_relative = f"test-results/{suite}"
    results = project / results_relative
    try:
        results.mkdir(parents=True, exist_ok=True)
    except OSError as exc:
        print(f"FAIL: cannot create test-results/: {exc}")
        return 1
    passed = 0
    for name in sorted(names):
        actual_path = results / (name + ".actual")
        stderr_path = results / (name + ".stderr")
        try:
            # Remove only this case's generated results, including stale failures.
            actual_path.unlink(missing_ok=True)
            stderr_path.unlink(missing_ok=True)
            if name not in inputs or name not in outputs:
                print(f"FAIL {name}: provide both {tests.name}/{name}.c and {tests.name}/{name}.out")
                continue
            expected = (tests / (name + ".out")).read_bytes()
            try:
                returncode, status = run_case(
                    project, tests / (name + ".c"), actual_path, stderr_path,
                )
            except OSError as exc:
                print(f"FAIL {name}: cannot run src/subc: {exc}")
                print("  Build the completed grammar and table with make first.")
                continue
            if status != "finished":
                reason = (f"the {RUN_TIMEOUT}-second run limit (timeout)" if status == "timeout"
                          else f"the {OUTPUT_LIMIT // (1024 * 1024)}-MiB {status}")
                print(f"FAIL {name}: exceeded {reason}.")
                print(f"  Partial output: {results_relative}/{name}.actual and {name}.stderr")
                continue
            actual = actual_path.read_bytes()
            stderr = stderr_path.read_bytes()
        except OSError as exc:
            print(f"FAIL {name}: file error: {exc}")
            continue
        problems = []
        if returncode < 0:
            problems.append(f"terminated by signal {-returncode}")
        elif returncode != 0:
            problems.append(f"nonzero exit status {returncode}")
        if stderr:
            problems.append("unexpected stderr output")
        if problems:
            print(f"FAIL {name}: " + "; ".join(problems))
            if stderr:
                print("  stderr preview: " + repr(stderr[:240]))
        elif actual != expected:
            print(f"FAIL {name}: output differs")
            show_difference(expected, actual, name, suite)
        else:
            print(f"PASS {name}")
            passed += 1
            continue
        print(f"  Saved output: {results_relative}/{name}.actual and {name}.stderr")
    print(f"{passed}/{len(names)} tests passed. Results: test-results/{suite}/")
    return int(passed != len(names))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--case", default=os.environ.get("CASE") or None,
                        help="run only this filename stem (without .c or .out)")
    parser.add_argument("--suite", choices=("public", "student"), default="public")
    parser.add_argument("--check-student-layout", action="store_true",
                        help="check required pairs without building or running the analyzer")
    args = parser.parse_args()
    project = Path(__file__).resolve().parents[1]
    if args.check_student_layout:
        problems = student_layout(project)
        for problem in problems:
            print("WARNING: " + problem)
        raise SystemExit(bool(problems))
    raise SystemExit(check(project, args.case, args.suite))
