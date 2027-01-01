# Numerical Methods

[![CI](https://github.com/Nihar-Shah2001/Numerical-Methods/actions/workflows/ci.yml/badge.svg)](https://github.com/Nihar-Shah2001/Numerical-Methods/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

Small numerical and optimisation programs in C++ that I wrote during my undergraduate degree (Mechanical Engineering, Nirma University). Each one is a single self-contained source file that reads its inputs from the terminal or from text files.

## Programs

Each name links to a page with the method, its inputs and an example.

| Program | What it does |
|---|---|
| **Numerical methods** | |
| [`bisection`](docs/bisection.md) | Finds a root of a nonlinear function, printing each iteration's interval. |
| [`fourier_series`](docs/fourier_series.md) | Fourier series of a function, by trapezoidal integration. |
| [`harmonic_analysis`](docs/harmonic_analysis.md) | Fourier series of tabulated data. |
| [`collatz`](docs/collatz.md) | Collatz stopping time of every integer from 2 to 9999. |
| **Model fitting** | |
| [`grid_search`](docs/grid_search.md) | Fits a five-parameter shear-stress model by exhaustive search. |
| [`genetic_algorithm`](docs/genetic_algorithm.md) | Fits the same model with a binary-coded genetic algorithm. |
| **Multi-criteria decision making** | |
| [`topsis`](docs/topsis.md) | Ranks alternatives by closeness to the ideal and negative-ideal solutions. |
| [`promethee`](docs/promethee.md) | Ranks alternatives by net outranking flow from weighted pairwise preferences. |

The model-fitting programs were part of an undergraduate research project on magnetorheological fluids.

## Build and run

You need CMake 3.16+, a C++17 compiler, and Python 3.8+ for the tests (add `-DBUILD_TESTING=OFF` to the first command to skip them).

```sh
cmake -S . -B build
cmake --build build --parallel 4
ctest --test-dir build --parallel 4    # optional: run the tests

./build/bisection
```

Programs that use text files read and write them in the directory you run them from. To try one with the example data:

```sh
cd examples/decision-making
printf '3 4\n' | ../../build/topsis && cat Results.txt
```

## Layout

| Folder | Contents |
|---|---|
| `src/` | The programs, grouped by topic |
| `docs/` | One page per program |
| `examples/` | Example input files and sample output |
| `tests/` | Runs every program and checks its results |
| `scripts/` | Formatting and static analysis |

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). Changes are listed in [CHANGELOG.md](CHANGELOG.md).

## History

This repository brings together what used to be separate repositories: Numerical-Methods, Iterative-Method, Collatz-Conjecture, Fourier-Series (itself two repositories, for continuous functions and discrete data), Genetic-Algorithm, TOPSIS and PROMOTHEE. Each was merged here with its commit history.

## License

[MIT](LICENSE)
