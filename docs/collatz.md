# Collatz conjecture

Program: [`collatz.cpp`](../apps/collatz.cpp) · Header: [`collatz.hpp`](../include/numerical/collatz.hpp)

Counts the steps each integer from 2 to 9999 takes to reach 1.

## Method

The Collatz map sends *n* to *n*/2 if it is even and to 3*n* + 1 if it is odd. The conjecture, which is still unproven, says that every positive integer reaches 1. The number of steps it takes is the *total stopping time*. The program applies the map until it reaches 1.

## Output

There is no input. The program writes one `n steps` pair per line to `Collatzfile.txt` in the working directory. The output is included in [`examples/numerical-methods/`](../examples/numerical-methods/Collatzfile.txt).

## Example

```sh
./build/collatz
grep '^27 ' Collatzfile.txt
# 27 111
```

## Limits

Values must fit in 64 bits. The function throws an exception if they do not, which cannot happen for the range used here.

## Reference

J. C. Lagarias, "The 3x + 1 Problem and Its Generalizations", *The American Mathematical Monthly* 92(1), 3–23, 1985. [doi:10.1080/00029890.1985.11971528](https://doi.org/10.1080/00029890.1985.11971528)
