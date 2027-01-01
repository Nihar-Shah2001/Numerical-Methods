# PROMETHEE

Multi-criteria decision making by PROMETHEE (Preference Ranking Organisation Method for Enrichment Evaluation), with the "usual" preference function: on each criterion, an alternative is preferred to another whenever it scores strictly better, and that preference counts with the criterion's weight. The net outranking flow (leaving flow minus entering flow) ranks the alternatives.

## Input files

Same format as [`topsis/`](../topsis/): all three are read from the working directory, and the number of criteria and alternatives is asked for in the terminal.

| File | Contents |
|---|---|
| `Data.txt` | The decision matrix, one row per criterion, one value per alternative. |
| `Quality.txt` | One value per criterion: `1` if higher is better, `0` if lower is better. |
| `Weights.txt` | One weight per criterion. |

The net flow of every alternative and the best one are written to `Results.txt`.

## Example

With the same input files as the TOPSIS example:

```sh
g++ -std=c++17 PROMOTHEE.cpp -o promethee
printf '3 4\n' | ./promethee && cat Results.txt
# ... The Best Alternative is of number: 3 and the value is: 0.075
```
