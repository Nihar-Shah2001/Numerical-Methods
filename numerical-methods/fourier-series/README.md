# Fourier series

Two programs that compute Fourier series coefficients.

## `fourier_series.cpp`: a continuous function

Asks for the number of terms and the interval `[a, b]`, then prints `a0 + Σ (an·cos(nπx/L) + bn·sin(nπx/L))` with `L = (b − a)/2`. The coefficients are integrated with the trapezoidal rule at step 1e-7. Change the function by editing `f(x)` at the top of the file (it defaults to `|sin x|`).

## `harmonic_analysis.cpp`: tabulated data

Asks for the number of harmonics *N* and the `(x, y)` data points (x in degrees). It prints the `y·cos(kx)` and `y·sin(kx)` table for each harmonic, then the resulting series `y = a0 + Σ (ak·cos kx + bk·sin kx)`.

## Run

From the repository root:

```sh
make
./build/fourier_series     # e.g. 2 terms, from 0 to 6.283185
# f(x) = 0.63662 + ... + -0.424413cos(2x) + ...   (2/π − 4/(3π)·cos 2x)
./build/harmonic_analysis  # asks for the harmonics and the data points
```

These programs used to be the Fourier-Series-of-a-Function and Fourier-Series-for-Discrete-Functions repositories (later the Fourier-Series repository), and were merged here with their history.
