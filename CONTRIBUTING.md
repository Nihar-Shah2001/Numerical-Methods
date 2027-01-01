# Contributing

Bug reports, fixes and new methods are welcome. For anything larger than a small fix, please open an issue first so we can agree on the approach.

## Set up

You need CMake 3.16+, a C++17 compiler, and Python 3.8+ for the tests.

```sh
git clone https://github.com/Nihar-Shah2001/Numerical-Methods.git
cd Numerical-Methods
cmake -S . -B build
cmake --build build --parallel 4
ctest --test-dir build --output-on-failure --parallel 4
```

To catch memory errors with GCC or Clang, use a separate sanitizer build:

```sh
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined"
cmake --build build-debug --parallel 4
ASAN_OPTIONS=detect_leaks=0 ctest --test-dir build-debug --output-on-failure --parallel 4
```

To lint, install the pinned tools once, then run the script:

```sh
python3 -m venv .venv
source .venv/bin/activate
pip install -r scripts/requirements-lint.txt

scripts/lint.sh          # check formatting and run clang-tidy
scripts/lint.sh --fix    # reformat first
```

## Add a program

1. Put one self-contained source file in the matching topic folder, such as `src/numerical-methods/newton_raphson.cpp`. Start it with a comment that says what it does.
2. Add it to `PROGRAMS` in `CMakeLists.txt`.
3. Add a class with the same name as the program to `tests/test_programs.py`. Check against a result you can work out by hand.
4. Describe the method, its inputs and an example in `docs/<program>.md`, and add a row to the table in `README.md`.
5. If it reads files, put a small example in `examples/`.

## Open a pull request

1. Branch from `master`.
2. For a bug fix, add a test that fails without it.
3. Make sure the tests and `scripts/lint.sh` pass.
4. Add a line to `CHANGELOG.md` if users would notice the change.

CI runs the tests on Linux, macOS and Windows, plus the linter. By contributing, you agree that your work is released under the [MIT License](LICENSE).
