# Bisection method

Source: [`bisection.cpp`](../src/numerical-methods/bisection.cpp)

Finds a root of `f(x) = x² − 3x` inside an interval `[a, b]` where `f(a)·f(b) < 0`. Each step halves the interval and keeps the half where the sign changes. It stops when two successive midpoints differ by less than the tolerance.

To solve a different equation, edit `f` at the top of the source and rebuild.

## Input

Typed in the terminal: the tolerance, then `a` and `b`. If the sign does not change over the interval, the program asks for `a` and `b` again.

## Example

```sh
printf '0.0001\n2\n5\n' | ./build/bisection
# ... The root of the equation is: 3.00003
```
