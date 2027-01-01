# Fourier series of a function

Program: [`fourier_series.cpp`](../apps/fourier_series.cpp) · Header: [`fourier.hpp`](../include/numerical/fourier.hpp)

Expands `f(x) = |sin x|` on an interval you choose. To use another function, edit `f` at the top of the program and rebuild. For tabulated data, see [harmonic analysis](harmonic_analysis.md).

## Method

The function is repeated with period T = b − a and written as

```math
f(x) \approx a_0 + \sum_{k=1}^{n} \left( a_k \cos\frac{2\pi k x}{T} + b_k \sin\frac{2\pi k x}{T} \right)
```

with the coefficients

```math
a_0 = \frac{1}{T}\int_a^b f(x)\,dx \qquad
a_k = \frac{2}{T}\int_a^b f(x)\cos\frac{2\pi k x}{T}\,dx \qquad
b_k = \frac{2}{T}\int_a^b f(x)\sin\frac{2\pi k x}{T}\,dx
```

Each integral uses the trapezoidal rule with a million equal steps. Its error shrinks with the square of the step for smooth functions, and much faster if the repeated function is smooth too.

## Input

Typed in the terminal: the number of harmonics, then *a* and *b*.

## Example

```sh
printf '2\n0\n6.283185307\n' | ./build/fourier_series
# f(x) = 0.63662 + ... + -0.424413 cos(2x) + ...   (2/π − 4/(3π)·cos 2x)
```

Coefficients that should be zero are printed as tiny numbers, because of rounding.

## Limits

- Near a jump, including one between the two ends of the interval, the series overshoots by about 9% of the jump however many terms you use (the Gibbs phenomenon).
- The steps must be much shorter than the fastest oscillation of the function and of the highest harmonic.

## Reference

L. N. Trefethen and J. A. C. Weideman, "The Exponentially Convergent Trapezoidal Rule", *SIAM Review* 56(3), 385–458, 2014. [doi:10.1137/130932132](https://doi.org/10.1137/130932132)
