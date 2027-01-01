# TOPSIS

Program: [`topsis.cpp`](../apps/topsis.cpp) · Header: [`topsis.hpp`](../include/numerical/topsis.hpp)

Ranks alternatives by TOPSIS, the Technique for Order of Preference by Similarity to Ideal Solution: the best alternative is close to an ideal one and far from the worst imaginable one.

## Method

1. Scale each criterion *i* so that units do not matter, and apply its weight:

   ```math
   v_{ij} = w_i \, \frac{x_{ij}}{\sqrt{\sum_j x_{ij}^2}}
   ```

2. Build the ideal solution from the best value of each criterion, and the negative-ideal solution from the worst.
3. Measure the Euclidean distance of each alternative *j* to the ideal solution, *d*⁺, and to the negative-ideal solution, *d*⁻.
4. Rate it by its closeness, from 0 to 1, where higher is better:

   ```math
   c_j = \frac{d_j^-}{d_j^+ + d_j^-}
   ```

If all alternatives score the same on every criterion, each gets 0.5.

## Input

See [decision making input](decision_problem.md).

## Example

```sh
cd examples/decision-making
printf '3 4\n' | ../../build/topsis
# ... Closeness of alternative 3: 0.646213 ... Best alternative: 3
```

## Limits

- A very good score on one criterion can make up for a very bad one on another.
- Adding or removing an alternative changes the scaling and the ideal solutions, which can reorder the others.

## Reference

C.-L. Hwang and K. Yoon, *Multiple Attribute Decision Making: Methods and Applications*, Springer, 1981. [doi:10.1007/978-3-642-48318-9](https://doi.org/10.1007/978-3-642-48318-9)
