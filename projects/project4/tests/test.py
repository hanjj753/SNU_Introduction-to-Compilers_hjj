#!/usr/bin/env python3
"""Compile a public input and compare the simulator's output with its .out file."""
import os
from pathlib import Path
import re
import sys
import tempfile

from read_assembly import read_assembly

PROJECT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(PROJECT.parents[1] / "scripts"))
from common import run_process, show_difference

RUN_TIMEOUT = 5


def successful(result):
    return result["status"] == "finished" and result["returncode"] == 0 and not result["stderr"]


def log_run(directory, phase, result):
    (directory / f"{phase}.stdout").write_bytes(result["stdout"])
    (directory / f"{phase}.stderr").write_bytes(result["stderr"])
    if result["status"] != "finished" or result["returncode"] != 0:
        print(f"  {phase}: {result['status']} (exit {result['returncode']})")
    if result["stderr"]:
        print(result["stderr"][:2048].decode(errors="replace").rstrip())


def run_case(source, expected, directory):
    directory.mkdir(parents=True, exist_ok=True)
    for filename in ("program.s", "program.actual", "subc.stdout", "subc.stderr", "sim.stdout", "sim.stderr"):
        (directory / filename).unlink(missing_ok=True)

    with tempfile.TemporaryDirectory(prefix="intcmp-project4-") as work:
        output = Path(work) / "program.s"
        compiled = run_process(
            [str(PROJECT / "src/subc"), source.relative_to(PROJECT).as_posix(), str(output)],
            PROJECT, timeout=RUN_TIMEOUT,
        )
        log_run(directory, "subc", compiled)
        if not successful(compiled) or compiled["stdout"]:
            if compiled["stdout"]:
                print("  subc must write assembly to the output file and keep stdout empty")
            return False
        try:
            assembly = read_assembly(output)
        except (OSError, ValueError) as exc:
            print(f"  generated assembly: {exc}")
            return False
        (directory / "program.s").write_bytes(assembly)
        simulated = run_process(
            [str(PROJECT / "simulator/sim"), str(output)], PROJECT, timeout=RUN_TIMEOUT,
        )
    log_run(directory, "sim", simulated)
    actual = simulated["stdout"]
    (directory / "program.actual").write_bytes(actual)
    if not successful(simulated):
        return False
    wanted = expected.read_bytes()
    if actual != wanted:
        show_difference(wanted, actual, source.stem)
        return False
    return True


def main():
    tests = PROJECT / "tests"
    inputs = {p.stem: p for p in tests.glob("*.c")}
    outputs = {p.stem: p for p in tests.glob("*.out")}
    if not inputs or inputs.keys() != outputs.keys():
        sys.exit(f"test pairs are incomplete: {', '.join(sorted(inputs.keys() ^ outputs.keys()))}")
    if any(not re.fullmatch(r"[A-Za-z0-9_-]+", name) for name in inputs):
        sys.exit("test stems must contain only letters, numbers, underscores or hyphens")
    selected = os.environ.get("CASE")
    if selected and selected not in inputs:
        sys.exit(f"unknown case {selected!r}; choose from: {', '.join(sorted(inputs))}")
    names = [selected] if selected else sorted(inputs)
    passed = 0
    for name in names:
        print(name, flush=True)
        result = run_case(inputs[name], outputs[name], PROJECT / "test-results" / name)
        passed += result
        print("  PASS" if result else "  FAIL")
    print(f"{passed}/{len(names)} passed")
    return 0 if passed == len(names) else 1


if __name__ == "__main__":
    sys.exit(main())
