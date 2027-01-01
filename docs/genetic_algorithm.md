# Genetic algorithm

Source: [`genetic_algorithm.cpp`](../src/model-fitting/genetic_algorithm.cpp)

Fits the same five-parameter model as the [grid search](grid_search.md), with a binary-coded genetic algorithm instead of an exhaustive grid:

- each parameter B–F is an *l*-bit string mapped onto its `[lower, upper]` bounds
- tournament selection on the total absolute error `Σ|τ − τ_pred|`
- single-point crossover and bitwise mutation

After the last generation it prints the best parameters in the population and the relative error at each data point.

## Input

- `Data.txt` in the working directory, in the same format as the grid search.
- Typed in the terminal: the number of data points, the string length, the lower and upper bound of each parameter from B to F, the population size and the number of generations.

The population size must be even, or the program never finishes.

## Example

```sh
cd examples/model-fitting
../../build/genetic_algorithm < genetic_algorithm_input.txt
```

This is a tiny run that shows the input format. Results differ between runs, because the random numbers are seeded from the clock. Selection reseeds from the clock too, so a generation can take a second or more, even for a small population.

Written as part of an undergraduate research project at Nirma University.
