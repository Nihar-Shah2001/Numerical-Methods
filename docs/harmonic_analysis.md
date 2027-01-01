# Harmonic analysis of tabulated data

Program: [`harmonic_analysis.cpp`](../apps/harmonic_analysis.cpp) · Header: [`fourier.hpp`](../include/numerical/fourier.hpp)

Computes the Fourier series of data measured at points over one period. For a function given by a formula, see [Fourier series](fourier_series.md).

## Method

For *m* points, with *x* in degrees from 0 to 360, the series is

```math
y \approx a_0 + \sum_{k=1}^{n} \left( a_k \cos kx + b_k \sin kx \right)
```

```math
a_0 = \frac{1}{m}\sum_i y_i \qquad
a_k = \frac{2}{m}\sum_i y_i \cos k x_i \qquad
b_k = \frac{2}{m}\sum_i y_i \sin k x_i
```

## Input

Typed in the terminal: the number of harmonics, the number of points, then *x* and *y* of each point.

The points must be evenly spaced over the full period, without repeating the end: 0, 90, 180 and 270, but not 360. The program does not check this.

## Example

`y = 1 + 2 cos x`, sampled every 90°:

```sh
printf '1\n4\n0 3\n90 1\n180 -1\n270 1\n' | ./build/harmonic_analysis
# ... y = 1 + 2 cos(1x) + ...
```

## Limits

Use fewer than *m*/2 harmonics. Above that, *m* points cannot tell a high harmonic from a low one (aliasing), and at exactly *m*/2 the cosine coefficient comes out twice too large.
