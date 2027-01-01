# Parameter grid search

Fits the parameters B, C, D, E and F of a shear-stress model

```
A     = H / (a1 · (φ·M)^a2)
τ_pred = (A^B / (A^B + 1)) · C · φ^D · μ0 · M^E · H^F
```

to measured data by trying every combination on a user-defined grid, keeping the one with the lowest total absolute error `Σ|τ − τ_pred|`.

Input: a `Data.txt` file in the working directory with one row per data point, `φ H τ M`. That data file is not included in this repository. Bounds and grid divisions for each parameter are read from the terminal.

Written as part of an undergraduate research project at Nirma University.

From the repository root, with `Data.txt` there:

```sh
make
./build/grid_search
```
