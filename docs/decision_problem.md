# Decision making input

Header: [`decision_problem.hpp`](../include/numerical/decision_problem.hpp)

[TOPSIS](topsis.md) and [PROMETHEE](promethee.md) rate *alternatives* (the options) on several *criteria* (what matters), and read the same input.

Typed in the terminal: the number of criteria, then the number of alternatives.

Read from the working directory:

| File | Contents |
|---|---|
| `Data.txt` | The scores: one row per criterion, one value per alternative. |
| `Quality.txt` | One value per criterion: `1` if higher is better, `0` if lower is better. |
| `Weights.txt` | One weight per criterion, zero or more. They need not add up to 1. |

Both programs print the rating of every alternative and the number of the best one, and write the same text to `Results.txt`. If several alternatives tie for the best, the first is named.

## Example

[`examples/decision-making/`](../examples/decision-making/) has four alternatives and three criteria:

| Criterion | Better | Weight | 1 | 2 | 3 | 4 |
|---|---|---|---|---|---|---|
| 1 | lower | 0.4 | 250 | 200 | 300 | 275 |
| 2 | higher | 0.3 | 16 | 16 | 32 | 32 |
| 3 | higher | 0.3 | 12 | 8 | 16 | 8 |
