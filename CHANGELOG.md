# Changelog

## Unreleased

### Changed

- Sources are grouped by topic in `src/` and have lowercase names, and each program's documentation is in `docs/`.
- CMake replaces the Makefile.

### Added

- Tests, linting, and CI on Linux, macOS and Windows.
- Example inputs in `examples/`.
- MIT License.

### Fixed

- The genetic algorithm never applied tournament selection to parameter D, and overwrote F twice.
