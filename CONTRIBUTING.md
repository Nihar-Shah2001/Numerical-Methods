# Contributing

Bug reports, fixes and new methods are welcome. For anything larger than a small fix, please open an issue first so we can agree on the approach. Please follow the [code of conduct](CODE_OF_CONDUCT.md).

## Set up

You need CMake 3.21+ for the presets (3.16+ works without them), a C++17 compiler, and Python 3.8+ for the tests.

```sh
git clone https://github.com/Nihar-Shah2001/Numerical-Methods.git
cd Numerical-Methods
cmake --preset release
cmake --build --preset release
ctest --preset release
```

To catch memory errors with GCC or Clang, use the sanitizer build, which goes in `build-debug/`:

```sh
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

To lint, install the pinned tools once, then run the script:

```sh
python3 -m venv .venv
source .venv/bin/activate
pip install -r scripts/requirements-lint.txt

scripts/lint.sh          # check the C++, Python and workflow files
scripts/lint.sh --fix    # reformat first
```

## Add a program

1. Put one self-contained source file in the matching topic folder, such as `src/numerical-methods/newton_raphson.cpp`. Start it with a comment that says what it does.
2. Add it to `PROGRAMS` in `CMakeLists.txt`.
3. Add a class with the same name as the program to `tests/test_programs.py`. Check against a result you can work out by hand.
4. Describe the method, its inputs and an example in `docs/<program>.md`, add a row to the table in `README.md`, and add it to the list in `.github/ISSUE_TEMPLATE/bug_report.yml`.
5. If it reads files, put a small example in `examples/`.

## Open a pull request

1. Branch from `master`.
2. For a bug fix, add a test that fails without it.
3. Make sure the tests and `scripts/lint.sh` pass.
4. Add a line to `CHANGELOG.md` if users would notice the change.

CI runs the tests on Linux, macOS and Windows, plus the linter. By contributing, you agree that your work is released under the [MIT License](LICENSE).
