# Shear-stress model

Header: [`shear_stress_model.hpp`](../include/numerical/shear_stress_model.hpp)

[Grid search](grid_search.md) and the [genetic algorithm](genetic_algorithm.md) both fit this model of the shear stress τ in a magnetorheological fluid:

```math
\tau = \frac{A^B}{A^B + 1} \, C \, \phi^D \mu_0 \, M^E H^F
\qquad
A = \frac{H}{a_1 (\phi M)^{a_2}}
```

| Symbol | Meaning |
|---|---|
| φ | Particle volume fraction |
| H | Magnetic field strength |
| M | Magnetisation of the particles |
| B, C, D, E, F | Parameters to fit |
| a₁ = 5678.83, a₂ = 0.212 | Empirical constants |
| μ₀ = 1.257 × 10⁻⁶ H/m | Permeability of free space |

A fit minimises the total absolute error over the measurements:

```math
\sum_i \left| \tau_i - \tau(\phi_i, H_i, M_i) \right|
```

Absolute error is less sensitive to outliers than squared error, but large stresses still count for more than small ones.

## Data file

Both programs read `Data.txt` from the working directory, with one measurement per row: `φ H τ M`, separated by spaces. Use the same units throughout as for the constants above. φ, H and M must be positive.

The data measured in the original research project is not in this repository. [`examples/model-fitting/Data.txt`](../examples/model-fitting/Data.txt) is synthetic: it was computed from the model with B = 1, C = 2.5, D = 1, E = 0.5 and F = 1.5.

## Limits

The parameters are not independent. If every measurement has the same M, as in the example, then C and E only appear together as `C · M^E`, so different pairs fit equally well. Measure at several values of M to tell them apart.

The model was part of an undergraduate research project at Nirma University.
