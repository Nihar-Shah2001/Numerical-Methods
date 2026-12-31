# Fourier Series

Two small C++ programs that compute Fourier series coefficients, written during my undergraduate degree.

| Folder | What it does |
|---|---|
| [`continuous-function/`](continuous-function/) | Computes the first *n* terms of the Fourier series of any function on an interval `[a, b]`, using trapezoidal integration. Edit `f(x)` in the source to change the function (it defaults to `|sin x|`). |
| [`discrete-data/`](discrete-data/) | Computes the Fourier series up to the *N*th harmonic from tabulated `(x, y)` points (x in degrees), using the harmonic-analysis sums and printing the intermediate table. |

## Build and run

```sh
make                       # builds both programs into build/
./build/fourier_series     # e.g. 2 terms, from 0 to 6.283185
# f(x) = 0.63662 + ... + -0.424413cos(2x) + ...   (2/π − 4/(3π)·cos 2x)
./build/harmonic_analysis  # asks for the harmonics and the data points
```

`make clean` removes `build/`.

These programs used to be the Fourier-Series-of-a-Function and Fourier-Series-for-Discrete-Functions repositories (later the Fourier-Series repository), and were merged here with their history.
