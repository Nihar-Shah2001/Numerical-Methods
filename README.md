# Numerical Methods

Small numerical programs in C++ that I wrote during my undergraduate degree (Mechanical Engineering, Nirma University). Each folder holds one self-contained program that reads its inputs from the terminal.

| Folder | What it does |
|---|---|
| [`bisection-method/`](bisection-method/) | Finds a root of a nonlinear function by bisection, printing each iteration's interval. |
| [`parameter-grid-search/`](parameter-grid-search/) | Fits the five parameters (B–F) of a magnetorheological-fluid shear-stress model to measured data by exhaustive grid search, minimising the absolute error. Part of an undergraduate research project. |
| [`collatz-conjecture/`](collatz-conjecture/) | Writes the Collatz stopping time of every integer from 2 to 9999 to `Collatzfile.txt`. |

## Build and run

Any C++17 compiler works:

```sh
g++ -std=c++17 "bisection-method/Bisection Method.cpp" -o bisection && ./bisection
```

This repository is archived. It used to be three repositories (Numerical-Methods, Iterative-Method and Collatz-Conjecture), which were merged here with their history.
