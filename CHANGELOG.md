# Changelog

## Unreleased

### Changed

- The methods are now a library in `include/numerical/` and `src/`, and the programs in `apps/` only handle input and output.
- The programs ask for the same input in the same order, but their prompts and results are worded and laid out more clearly. Scripts that read the output or `Results.txt` need updating.
- `harmonic_analysis` prints a table of coefficients instead of every intermediate product.
- The programs stop with an error message and status 1 when input is missing or invalid, instead of carrying on with wrong values.
- `fourier_series` uses a million steps per integral instead of a fixed step of 1e-7, which is faster on the usual intervals.
- `grid_search` and `genetic_algorithm` both use μ0 = 1.257e-06. They used 1.3e-06 and 1.26e-06, so their fits change slightly.
- CMake replaces the Makefile.

### Added

- Unit tests, end-to-end tests, linting, a coverage check, CMake presets, and CI on Linux, macOS and Windows.
- A page for each method, an architecture guide and an API reference.
- Contributing guide, code of conduct, security policy and issue forms.
- Example inputs in `examples/`.
- MIT License.

### Fixed

- `bisection` could miss a root at the upper end of the interval and return a number that is not a root.
- `grid_search` could skip the upper bound because of rounding, returned zeros if every error was above a million, and never finished if two bounds were equal.
- `topsis` called the alternatives "criteria" in its results.
- The genetic algorithm never applied tournament selection to parameter D, and overwrote F twice.
- Crossover in the genetic algorithm wrote children over the wrong candidates, which lost some and duplicated others.
- The genetic algorithm reseeded from the clock at every step, so each generation could wait a second or more.
- The genetic algorithm never finished when the population size was odd.
