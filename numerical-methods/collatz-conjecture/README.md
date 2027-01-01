# Collatz conjecture

Computes the number of steps each integer from 2 to 9999 takes to reach 1 under the Collatz map (n → n/2 if even, 3n + 1 if odd), and writes `n steps` pairs to `Collatzfile.txt`. The output from one run is included.

The output goes to the working directory, so to regenerate the included file, from the repository root:

```sh
make
cd numerical-methods/collatz-conjecture && ../../build/collatz
```
