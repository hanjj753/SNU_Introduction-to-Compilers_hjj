"""Shared process limits and output comparison for course tools."""
import difflib
import itertools
import os
import selectors
import signal
import subprocess
import tempfile
import time

OUTPUT_LIMIT = 16 * 1024 * 1024
DIFF_BYTE_LIMIT = 16 * 1024


def run_process(command, cwd, input_bytes=b"", timeout=2, output_limit=OUTPUT_LIMIT):
    """Capture bounded streams and stop the process group on completion or timeout."""
    started = time.monotonic()
    output = {"stdout": bytearray(), "stderr": bytearray()}
    status, limited_stream = "finished", None
    with tempfile.TemporaryFile() as inp:
        inp.write(input_bytes)
        inp.seek(0)
        try:
            process = subprocess.Popen(command, cwd=cwd, stdin=inp, stdout=subprocess.PIPE,
                                       stderr=subprocess.PIPE, start_new_session=True)
        except OSError as exc:
            return {"status": "launch_error", "returncode": None,
                    "stdout": b"", "stderr": str(exc).encode(), "seconds": 0}
        try:
            with selectors.DefaultSelector() as selector:
                selector.register(process.stdout, selectors.EVENT_READ, "stdout")
                selector.register(process.stderr, selectors.EVENT_READ, "stderr")
                while selector.get_map() and status == "finished":
                    remaining = timeout - (time.monotonic() - started)
                    if remaining <= 0:
                        status = "timeout"
                        break
                    for key, _ in selector.select(remaining):
                        data = os.read(key.fd, 64 * 1024)
                        if not data:
                            selector.unregister(key.fileobj)
                            continue
                        stream = output[key.data]
                        available = output_limit - len(stream)
                        stream.extend(data[:available])
                        if len(data) > available:
                            status, limited_stream = "output_limit", key.data
                            break
            if status == "finished":
                try:
                    process.wait(timeout=max(0, timeout - (time.monotonic() - started)))
                except subprocess.TimeoutExpired:
                    status = "timeout"
        finally:
            try:
                os.killpg(process.pid, signal.SIGKILL)
            except ProcessLookupError:
                pass
            process.wait()
            process.stdout.close()
            process.stderr.close()
    return {"status": status, "returncode": process.returncode,
            **{key: bytes(value) for key, value in output.items()},
            "limited_stream": limited_stream, "seconds": round(time.monotonic() - started, 4)}


def run_case(project, source, actual_path, stderr_path, *, timeout=2, relative=False):
    argument = source.relative_to(project).as_posix() if relative else str(source)
    result = run_process([str(project / "src/subc"), argument], project, timeout=timeout)
    if result["status"] == "launch_error":
        raise OSError(result["stderr"].decode(errors="replace"))
    actual_path.write_bytes(result["stdout"])
    stderr_path.write_bytes(result["stderr"])
    status = (result["limited_stream"] + " output limit"
              if result["status"] == "output_limit" else result["status"])
    return result["returncode"], status


def show_difference(expected, actual, name, suite=None):
    """Show invisible bytes as well as a bounded, readable line diff."""
    offset = next((i for i, (a, b) in enumerate(zip(expected, actual)) if a != b),
                  min(len(expected), len(actual)))
    print(f"  First difference at byte {offset + 1} (byte strings show whitespace):")
    start, end = max(0, offset - 20), offset + 40
    print(f"  expected: {expected[start:end]!r}")
    print(f"  actual:   {actual[start:end]!r}")
    if expected.endswith(b"\n") and actual and not actual.endswith(b"\n"):
        print("  Actual output is missing its final LF newline.")
    if b"\r\n" in actual and b"\r\n" not in expected:
        print("  Actual output contains CRLF; expected output uses LF.")
    excerpt = max(len(expected), len(actual)) > DIFF_BYTE_LIMIT
    if excerpt:
        start = max(0, offset - 256)
        end = start + DIFF_BYTE_LIMIT
        expected, actual = expected[start:end], actual[start:end]
        print("  Diff shows a bounded excerpt near the first difference; "
              "compare the saved files for the full output.")
    label = " (excerpt)" if excerpt else ""
    diff = difflib.unified_diff(
        expected.decode("utf-8", errors="backslashreplace").splitlines(keepends=True),
        actual.decode("utf-8", errors="backslashreplace").splitlines(keepends=True),
        fromfile=f"{'student-tests' if suite == 'student' else 'tests'}/{name}.out{label}",
        tofile=f"test-results/{suite + '/' if suite else ''}{name}.actual{label}",
    )
    for index, line in enumerate(itertools.islice(diff, 81)):
        if index == 80:
            print("  ... diff truncated; compare the saved files for the full output.")
            break
        text = line.rstrip("\n")
        print(text if len(text) <= 200 else text[:200] + " ... [line truncated]")
        if not line.endswith("\n"):
            print(r"\ No newline at end of excerpt" if excerpt
                  else r"\ No newline at end of file")
