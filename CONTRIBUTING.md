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

To lint and measure coverage, install the pinned tools once. The Markdown check also needs Node.js.

```sh
python3 -m venv .venv
source .venv/bin/activate
pip install -r scripts/requirements-lint.txt

scripts/lint.sh          # check the C++, Python, Markdown and workflow files
scripts/lint.sh --fix    # reformat first
scripts/coverage.sh      # run the tests and check coverage
```

To build the API reference, see the [documentation index](docs/README.md#code).

## Standards

CI enforces the rules marked with a star.

### Code

- **Layers:** methods go in the library and never read or print. Programs in `apps/` only handle input and output. See the [architecture](docs/architecture.md).
- **Warnings:** the code compiles without warnings on GCC, Clang and MSVC. ★
- **Static analysis:** `clang-tidy` passes. Turn a check off only in `.clang-tidy`, with the reason. ★
- **Format and names:** `clang-format` settles the layout. Types are `CamelCase`, and everything else is `lower_case`. ★
- **Errors:** check every argument and throw `std::invalid_argument` if it is wrong. Never return a special value or loop forever.
- **Memory:** use containers, not `new` and `delete`.

### Tests

- Compare with a result known from theory, not with the output of an earlier run.
- Test each error a function can throw.
- Cover every line in `src/`. ★
- Pass with the address and undefined behaviour sanitizers. ★

### Documentation

- Document every function, type and member in a header, including its parameters, return value and exceptions. The API reference fails to build otherwise. ★
- In a `.cpp` file, comment on why, not on what.
- Each method has a page in `docs/` with these sections: Method, Input, Example, Limits and, if there is one, Reference. Run the example before you write down its output.

## Add a method

1. Declare and document it in `include/numerical/<name>.hpp`, and implement it in `src/<name>.cpp`.
2. Add a program in `apps/<name>.cpp`.
3. Add unit tests in `tests/unit/<name>_test.cpp`, and an end-to-end test in `tests/test_programs.py`.
4. List the new files in `CMakeLists.txt` and `tests/CMakeLists.txt`.
5. Write `docs/<name>.md`, and link to it from `README.md` and `docs/README.md`. Add the header to `docs/api.dox`.
6. Add the program to the list in `.github/ISSUE_TEMPLATE/bug_report.yml`.
7. If it reads files, put a small example in `examples/`.

## Open a pull request

1. Branch from `master`.
2. For a bug fix, add a test that fails without it.
3. Make sure the tests, `scripts/lint.sh` and `scripts/coverage.sh` pass.
4. Add a line to `CHANGELOG.md` if users would notice the change.

CI runs the tests on Linux, macOS and Windows, plus the linters, the coverage check and the API reference build. By contributing, you agree that your work is released under the [MIT License](LICENSE).
