# Numerical Methods

Small numerical and optimisation programs in C++ that I wrote during my undergraduate degree (Mechanical Engineering, Nirma University). The programs are grouped by topic into three folders. Each one is a single self-contained source file that reads its inputs from the terminal or from text files.

## Numerical methods: [`numerical-methods/`](numerical-methods/)

| Folder | What it does |
|---|---|
| [`bisection-method/`](numerical-methods/bisection-method/) | Finds a root of a nonlinear function by bisection, printing each iteration's interval. |
| [`fourier-series/`](numerical-methods/fourier-series/) | Fourier series coefficients of a continuous function (trapezoidal integration) and of tabulated data (harmonic analysis). |
| [`collatz-conjecture/`](numerical-methods/collatz-conjecture/) | Writes the Collatz stopping time of every integer from 2 to 9999 to `Collatzfile.txt`. |

## Optimisation and model fitting: [`model-fitting/`](model-fitting/)

Part of an undergraduate research project on magnetorheological fluids: both programs fit the five parameters (B–F) of a shear-stress model to measured data.

| Folder | What it does |
|---|---|
| [`parameter-grid-search/`](model-fitting/parameter-grid-search/) | Exhaustive grid search, minimising the total absolute error. |
| [`genetic-algorithm/`](model-fitting/genetic-algorithm/) | Binary-coded genetic algorithm with tournament selection, single-point crossover and bitwise mutation. |

## Multi-criteria decision making: [`decision-making/`](decision-making/)

| Folder | What it does |
|---|---|
| [`topsis/`](decision-making/topsis/) | Ranks alternatives by closeness to the ideal and negative-ideal solutions. |
| [`promethee/`](decision-making/promethee/) | Ranks alternatives by net outranking flow from weighted pairwise preferences. |

## Build and run

With `make` and any C++17 compiler:

```sh
make                # builds every program into build/
./build/bisection   # each program is named after its source file
make clean          # removes build/
```

Programs that use text files read and write them in the directory you run them from.

Each program's README gives its inputs and an example.

## History

This repository brings together what used to be separate repositories: Numerical-Methods, Iterative-Method, Collatz-Conjecture, Fourier-Series, Genetic-Algorithm, TOPSIS and PROMOTHEE. Each was merged here with its commit history.
