# Local tests

Extract `project4.zip` into `intcmp/projects/` in the course workspace.
From `intcmp/projects/project4/` in the Dev Container, build the starter and
try the supplied assembly.

```sh
make
./simulator/sim simulator/test.s
```

The simulator prints `hello world` followed by a newline. Once your compiler
generates assembly, run the public tests.

```sh
make test CASE=sample
make test
```

Each `.c` file is paired with a `.out` file containing the expected simulator
stdout. `sample.out` includes a final newline and `quiet.out` is empty. The
checker compares bytes, including spaces, tabs, and line endings.

To add a local case, place `my-case.c` and `my-case.out` directly in `tests/`
and run `make test CASE=my-case`. The value of `CASE` is the filename stem.

The checker saves logs under `test-results/<name>/`. Read `subc.stderr` for
compiler diagnostics, `program.s` for generated assembly, and `sim.stderr`
for simulator diagnostics. When the simulator runs, its stdout is in
`program.actual`.
