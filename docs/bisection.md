# Bisection method

Program: [`bisection.cpp`](../apps/bisection.cpp) · Header: [`bisection.hpp`](../include/numerical/bisection.hpp)

Finds a root of `f(x) = x² − 3x`. To solve another equation, edit `f` at the top of the program and rebuild.

## Method

If a continuous function has opposite signs at *a* and *b*, it has a root between them. Each step evaluates the midpoint and keeps the half where the sign changes. It stops when two successive midpoints differ by less than the tolerance, or when the midpoint is exactly a root.

After *n* steps the interval is 2ⁿ times shorter, so each extra decimal digit takes about 3.3 steps. The final estimate is within the tolerance of a root.

## Input

Typed in the terminal: the tolerance, then *a* and *b* in either order. If the function has the same sign at both ends, the program asks for another interval.

## Example

```sh
printf '0.0001\n2\n5\n' | ./build/bisection
# ... The root of the equation is: 3.00003
```

## Limits

- It finds one root, even if the interval holds several.
- It misses roots where the function touches zero without changing sign, such as x² at 0.
- A jump across zero, such as 1/x at 0, looks like a root.
