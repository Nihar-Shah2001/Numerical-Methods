# Bisection method

Finds a root of `f(x) = x² − 3x` (edit `f` to change the function) inside an interval `[a, b]` where `f(a)·f(b) < 0`. The program asks for the tolerance and the interval, then prints every iteration until two successive midpoints differ by less than the tolerance.

From the repository root:

```sh
make
printf '0.0001\n2\n5\n' | ./build/bisection   # tolerance, a, b; converges to x = 3
```
