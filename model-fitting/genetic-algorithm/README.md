# Genetic algorithm

Fits the same five-parameter magnetorheological-fluid shear-stress model as [`parameter-grid-search/`](../parameter-grid-search/), but with a binary-coded genetic algorithm instead of an exhaustive grid:

- each parameter B–F is an *l*-bit string mapped onto its `[lower, upper]` bounds
- tournament selection on the total absolute error `Σ|τ − τ_pred|`
- single-point crossover and bitwise mutation

After the last generation it prints the best parameters and the relative error at each data point.

Input: a `Data.txt` file in the working directory with one row per data point, `φ H τ M` (not included in this repository). The number of data points, the string length, the bounds for each parameter, the population size and the number of generations are read from the terminal.

From the repository root, with `Data.txt` there:

```sh
make
./build/genetic_algorithm
```

Written as part of an undergraduate research project at Nirma University.
