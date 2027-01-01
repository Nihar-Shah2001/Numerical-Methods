# PROMETHEE

Source: [`promethee.cpp`](../src/decision-making/promethee.cpp)

Ranks alternatives by PROMETHEE (Preference Ranking Organisation Method for Enrichment Evaluation), with the "usual" preference function: on each criterion, an alternative is preferred to another whenever it scores strictly better, and that preference counts with the criterion's weight. The net outranking flow (leaving flow minus entering flow) ranks the alternatives.

Flows are divided by the number of alternatives *n*. Many texts divide by *n* − 1, which scales every flow but does not change the ranking.

## Input

The same files and prompts as [TOPSIS](topsis.md#input).

The net flow of every alternative and the best one are written to `Results.txt`.

## Example

```sh
cd examples/decision-making
printf '3 4\n' | ../../build/promethee && cat Results.txt
# ... The Best Alternative is of number: 3 and the value is: 0.075
```
