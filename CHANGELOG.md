# Changelog

## Unreleased

### Changed

- Sources are grouped by topic in `src/` and have lowercase names, and each program's documentation is in `docs/`.
- CMake replaces the Makefile.
- `grid_search` and `genetic_algorithm` both use μ0 = 1.257e-06. They used 1.3e-06 and 1.26e-06, so their fits change slightly.

### Added

- Tests, linting, CMake presets, and CI on Linux, macOS and Windows.
- Contributing guide, code of conduct, security policy and issue forms.
- Example inputs in `examples/`.
- MIT License.

### Fixed

- The genetic algorithm never applied tournament selection to parameter D, and overwrote F twice.
- The genetic algorithm reseeded from the clock at every step, so each generation could wait a second or more.
- The genetic algorithm never finished when the population size was odd. It now reports an error.
- Crossover in the genetic algorithm wrote children over the wrong candidates, which lost some and duplicated others.
