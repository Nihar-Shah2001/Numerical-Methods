# Collatz conjecture

Source: [`collatz.cpp`](../src/numerical-methods/collatz.cpp)

Computes the number of steps each integer from 2 to 9999 takes to reach 1 under the Collatz map: `n → n/2` if `n` is even, `3n + 1` if it is odd.

It takes no input, and writes one `n steps` pair per line to `Collatzfile.txt` in the working directory. The output is included as [`examples/numerical-methods/Collatzfile.txt`](../examples/numerical-methods/Collatzfile.txt).

## Example

```sh
./build/collatz
grep '^27 ' Collatzfile.txt
# 27 111
```
