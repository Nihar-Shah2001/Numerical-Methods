# TOPSIS

Multi-criteria decision making by TOPSIS (Technique for Order of Preference by Similarity to Ideal Solution). The decision matrix is normalised by vector norm and weighted; each alternative's distances to the ideal and negative-ideal solutions give its closeness score, and the highest score wins.

## Input files

All three are read from the working directory; the number of criteria and alternatives is asked for in the terminal.

| File | Contents |
|---|---|
| `Data.txt` | The decision matrix, one row per criterion, one value per alternative. |
| `Quality.txt` | One value per criterion: `1` if higher is better, `0` if lower is better. |
| `Weights.txt` | One weight per criterion. |

The closeness score of every alternative and the best one are written to `Results.txt`.

## Example

From the repository root:

```sh
make
printf '250 200 300 275\n16 16 32 32\n12 8 16 8\n' > Data.txt   # 3 criteria, 4 alternatives
printf '0\n1\n1\n' > Quality.txt                                # cost is lower-better
printf '0.4\n0.3\n0.3\n' > Weights.txt
printf '3 4\n' | ./build/topsis && cat Results.txt
# ... The best solution is of Alternative no. 3 and the values is: 0.646213
```
