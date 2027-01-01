# Parameter grid search

Program: [`grid_search.cpp`](../apps/grid_search.cpp) · Header: [`grid_search.hpp`](../include/numerical/grid_search.hpp)

Fits the [shear-stress model](shear_stress_model.md) by trying every combination of parameter values on a grid.

## Method

The range of each parameter is cut into equal divisions, and every grid point, including both bounds, is a value to try. The combination with the lowest total absolute error wins.

With *n* divisions of each parameter there are (*n* + 1)⁵ combinations: 243 for *n* = 2, but over 4 million for *n* = 20. A practical approach is to search a coarse grid first, then a finer one around the best point.

## Input

- `Data.txt` in the working directory, as described for the [model](shear_stress_model.md#data-file).
- Typed in the terminal: the number of data points, the lower and upper bound of each parameter from B to F, then the number of divisions of each.

## Example

```sh
cd examples/model-fitting
../../build/grid_search < grid_search_input.txt
```

This finds the parameters behind the synthetic data: B = 1, C = 2.5, D = 1, E = 0.5 and F = 1.5. Its grid contains them exactly, which will not be the case for real data.

## Limits

The true optimum usually lies between grid points, and a coarse grid can settle near the wrong one. The [genetic algorithm](genetic_algorithm.md) searches the same ranges without trying every combination.
