# PROMETHEE

Program: [`promethee.cpp`](../apps/promethee.cpp) · Header: [`promethee.hpp`](../include/numerical/promethee.hpp)

Ranks alternatives by PROMETHEE, the Preference Ranking Organisation Method for Enrichment Evaluation, which compares them in pairs. This is the variant called PROMETHEE II, which gives a complete ranking.

## Method

The preference for alternative *a* over *b* is the sum of the weights of the criteria on which *a* scores strictly better:

```math
\pi(a, b) = \sum_i w_i \, [\, a \text{ is better than } b \text{ on criterion } i \,]
```

This is the "usual" preference function: any difference counts fully, however small. The rating is the net flow, how much *a* outranks the others minus how much they outrank it:

```math
\varphi(a) = \frac{1}{n} \sum_b \left( \pi(a, b) - \pi(b, a) \right)
```

The net flows add up to zero, and higher is better. Here *n* is the number of alternatives. Many texts divide by *n* − 1 instead, which scales every flow but does not change the ranking.

## Input

See [decision making input](decision_problem.md).

## Example

```sh
cd examples/decision-making
printf '3 4\n' | ../../build/promethee
# ... Net flow of alternative 3: 0.075 ... Best alternative: 3
```

## Limits

- The size of a difference is ignored: winning by 1 counts as much as winning by 100.
- Adding or removing an alternative can reorder the others.

## Reference

J. P. Brans and Ph. Vincke, "A Preference Ranking Organisation Method", *Management Science* 31(6), 647–656, 1985. [doi:10.1287/mnsc.31.6.647](https://doi.org/10.1287/mnsc.31.6.647)
