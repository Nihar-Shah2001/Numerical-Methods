# Numerical Methods

Small numerical and optimisation programs in C++ that I wrote during my undergraduate degree (Mechanical Engineering, Nirma University). Each folder holds one self-contained program that reads its inputs from the terminal or from text files.

## Numerical methods

| Folder | What it does |
|---|---|
| [`bisection-method/`](bisection-method/) | Finds a root of a nonlinear function by bisection, printing each iteration's interval. |
| [`fourier-series/`](fourier-series/) | Fourier series coefficients of a continuous function (trapezoidal integration) and of tabulated data (harmonic analysis). |
| [`collatz-conjecture/`](collatz-conjecture/) | Writes the Collatz stopping time of every integer from 2 to 9999 to `Collatzfile.txt`. |

## Optimisation and model fitting

Part of an undergraduate research project on magnetorheological fluids: both programs fit the five parameters (B–F) of a shear-stress model to measured data.

| Folder | What it does |
|---|---|
| [`parameter-grid-search/`](parameter-grid-search/) | Exhaustive grid search, minimising the total absolute error. |
| [`genetic-algorithm/`](genetic-algorithm/) | Binary-coded genetic algorithm with tournament selection, single-point crossover and bitwise mutation. |

## Multi-criteria decision making

| Folder | What it does |
|---|---|
| [`topsis/`](topsis/) | Ranks alternatives by closeness to the ideal and negative-ideal solutions. |
| [`promethee/`](promethee/) | Ranks alternatives by net outranking flow from weighted pairwise preferences. |

## Build and run

Any C++17 compiler works:

```sh
g++ -std=c++17 "bisection-method/Bisection Method.cpp" -o bisection && ./bisection
```

Each folder's README gives its inputs and an example.

## History

This repository brings together what used to be separate repositories: Numerical-Methods, Iterative-Method, Collatz-Conjecture, Fourier-Series, Genetic-Algorithm, TOPSIS and PROMOTHEE. Each was merged here with its commit history.
