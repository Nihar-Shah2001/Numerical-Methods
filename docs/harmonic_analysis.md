# Harmonic analysis of tabulated data

Source: [`harmonic_analysis.cpp`](../src/numerical-methods/harmonic_analysis.cpp)

Computes the Fourier series up to the *N*th harmonic from *n* tabulated points `(x, y)`:

```text
y ≈ a0 + Σ (ak·cos kx + bk·sin kx)
a0 = Σy / n     ak = 2·Σ(y·cos kx) / n     bk = 2·Σ(y·sin kx) / n
```

The points should be evenly spaced over one full period, without repeating the end point. The program prints the table of products for each harmonic, then the series.

## Input

Typed in the terminal: *N*, *n*, then each `x` (in degrees) and `y`.

## Example

`y = 1 + 2 cos x`, sampled every 90°:

```sh
printf '1\n4\n0 3\n90 1\n180 -1\n270 1\n' | ./build/harmonic_analysis
# ... y = 1 + 2cos1x + ...
```

For a function given by a formula, see [Fourier series](fourier_series.md).
