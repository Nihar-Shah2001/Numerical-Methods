# Parameter grid search

Source: [`grid_search.cpp`](../src/model-fitting/grid_search.cpp)

Fits the parameters B, C, D, E and F of a shear-stress model for magnetorheological fluids:

```text
A      = H / (a1 · (φ·M)^a2)
τ_pred = (A^B / (A^B + 1)) · C · φ^D · μ0 · M^E · H^F
```

It tries every combination on a grid and keeps the one with the lowest total absolute error `Σ|τ − τ_pred|`. The cost is the product of all five grid sizes, so keep the divisions small. The constants `a1`, `a2` and `μ0` are at the top of the source.

## Input

- `Data.txt` in the working directory, with one row per data point: `φ H τ M`.
- Typed in the terminal: the number of data points, the lower and upper bound of each parameter from B to F, then the number of divisions of each. The bounds must differ.

## Example

The measured data from the original project is not in this repository. [`examples/model-fitting/`](../examples/model-fitting/) has synthetic data made from the model with B = 1, C = 2.5, D = 1, E = 0.5 and F = 1.5, which the search recovers:

```sh
cd examples/model-fitting
../../build/grid_search < grid_search_input.txt
```

The [genetic algorithm](genetic_algorithm.md) fits the same model without trying every combination.

Written as part of an undergraduate research project at Nirma University.
