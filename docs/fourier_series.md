# Fourier series of a function

Source: [`fourier_series.cpp`](../src/numerical-methods/fourier_series.cpp)

Computes the first *n* terms of the Fourier series of `f(x)` on `[a, b]`, with `L = (b − a)/2`:

```text
f(x) ≈ a0 + Σ (an·cos(nπx/L) + bn·sin(nπx/L))
```

The coefficients are integrated with the trapezoidal rule at step 1e-7, so wide intervals take longer.

To use a different function, edit `f` at the top of the source and rebuild. It defaults to `|sin x|`.

## Input

Typed in the terminal: the number of terms, then `a` and `b`.

## Example

```sh
printf '2\n0\n6.283185\n' | ./build/fourier_series
# f(x) = 0.63662 + ... + -0.424413cos(2x) + ...   (2/π − 4/(3π)·cos 2x)
```

For tabulated data instead of a formula, see [harmonic analysis](harmonic_analysis.md).
