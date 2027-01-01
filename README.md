# Numerical Methods

[![CI](https://github.com/Nihar-Shah2001/Numerical-Methods/actions/workflows/ci.yml/badge.svg)](https://github.com/Nihar-Shah2001/Numerical-Methods/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

Numerical, optimisation and decision making methods in C++, as a small library with a terminal program for each method. They began as programs I wrote during my undergraduate degree (Mechanical Engineering, Nirma University).

## Programs

Each name links to a page with the method, its input, an example and its limits.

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

The model-fitting programs fit a [shear-stress model](docs/shear_stress_model.md), and were part of an undergraduate research project on magnetorheological fluids.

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

## Use the library

```cpp
#include "numerical/bisection.hpp"

#include <iostream>

int main()
{
    const auto f = [](double x) { return x * x - 2; };
    std::cout << numerical::bisect(f, 1, 2, 1e-9).root << '\n'; // 1.41421
}
```

In CMake, add this repository with `add_subdirectory` and link to the `numerical` target. Every function is documented in its [header](include/numerical/), and the [documentation index](docs/README.md) says how to build the API reference.

## Layout

| Folder | Contents |
|---|---|
| `include/numerical/` | The library's documented headers |
| `src/` | The library's implementation |
| `apps/` | The terminal programs |
| `docs/` | A page per method, and the [architecture](docs/architecture.md) |
| `examples/` | Example input files and sample output |
| `tests/` | Unit tests of the library, and end-to-end tests of the programs |
| `scripts/` | Linting and coverage |

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). Changes are listed in [CHANGELOG.md](CHANGELOG.md).

## History

This repository brings together what used to be separate repositories: Numerical-Methods, Iterative-Method, Collatz-Conjecture, Fourier-Series (itself two repositories, for continuous functions and discrete data), Genetic-Algorithm, TOPSIS and PROMOTHEE. Each was merged here with its commit history.

## License

[MIT](LICENSE)
