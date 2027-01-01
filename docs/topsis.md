# TOPSIS

Source: [`topsis.cpp`](../src/decision-making/topsis.cpp)

Ranks alternatives by TOPSIS (Technique for Order of Preference by Similarity to Ideal Solution). The decision matrix is normalised by vector norm and weighted. Each alternative's distances to the ideal and negative-ideal solutions give its closeness score, and the highest score wins.

## Input

Three files in the working directory:

| File | Contents |
|---|---|
| `Data.txt` | The decision matrix, one row per criterion, one value per alternative. |
| `Quality.txt` | One value per criterion: `1` if higher is better, `0` if lower is better. |
| `Weights.txt` | One weight per criterion. |

Typed in the terminal: the number of criteria, then the number of alternatives (the prompt calls them "Decision_makers").

The closeness score of every alternative and the best one are written to `Results.txt`.

## Example

[`examples/decision-making/`](../examples/decision-making/) has 3 criteria, the first of them a cost, and 4 alternatives:

```sh
cd examples/decision-making
printf '3 4\n' | ../../build/topsis && cat Results.txt
# ... The best solution is of Alternative no. 3 and the values is: 0.646213
```

[PROMETHEE](promethee.md) reads the same files.
