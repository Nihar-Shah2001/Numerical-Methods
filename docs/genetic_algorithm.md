# Genetic algorithm

Program: [`genetic_algorithm.cpp`](../apps/genetic_algorithm.cpp) · Header: [`genetic_algorithm.hpp`](../include/numerical/genetic_algorithm.hpp)

Fits the [shear-stress model](shear_stress_model.md) by evolving a population of candidate solutions.

## Method

Each parameter of a candidate is a string of *l* bits, read as an integer *g* and mapped onto its range:

```math
x = \text{lower} + \frac{g}{2^l - 1} (\text{upper} - \text{lower})
```

The first population is random. Each generation then goes through three steps:

1. **Tournament selection:** candidates are paired at random. The one with the lower error is copied twice, and the other is dropped.
2. **Single-point crossover:** for each parameter, candidates are paired at random again. With probability 10/11, a pair swaps the ends of their bit strings from a random point on.
3. **Mutation:** each bit string has one random bit flipped, with probability 2/11.

The result is the best candidate of the last generation, with its relative error at each data point.

## Input

- `Data.txt` in the working directory, as described for the [model](shear_stress_model.md#data-file).
- Typed in the terminal: the number of data points, the string length (1 to 52), the lower and upper bound of each parameter from B to F, the population size (even) and the number of generations.

A longer string gives a finer resolution: (upper − lower) / (2ˡ − 1).

## Example

```sh
cd examples/model-fitting
../../build/genetic_algorithm < genetic_algorithm_input.txt
```

This runs 100 generations of 50 candidates. The random numbers differ on every run, and so does the result.

## Limits

- It gives a good solution, not a proven best one. Run it several times and compare.
- The best candidate is not protected, so crossover or mutation can lose it and the error can rise between generations.

## Reference

D. E. Goldberg, *Genetic Algorithms in Search, Optimization, and Machine Learning*, Addison-Wesley, 1989.
