# Documentation

## Programs

Each page covers the method, its input, an example, its limits and references.

- Numerical methods: [bisection](bisection.md), [Fourier series](fourier_series.md), [harmonic analysis](harmonic_analysis.md), [Collatz](collatz.md)
- Model fitting: [shear-stress model](shear_stress_model.md), [grid search](grid_search.md), [genetic algorithm](genetic_algorithm.md)
- Decision making: [input files](decision_problem.md), [TOPSIS](topsis.md), [PROMETHEE](promethee.md)

## Code

- [Architecture](architecture.md): how the code is organised, and why
- [Contributing](../CONTRIBUTING.md): set up, standards and how to add a method
- API reference: generated from the headers. With Doxygen 1.9.8+ and Graphviz installed, run this from the repository root and open `build/docs/html/index.html`:

```sh
cmake --preset release -DBUILD_DOCS=ON
cmake --build build --target docs
```
