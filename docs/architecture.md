# Architecture

The code has two layers:

| Layer | Folder | Responsibility |
|---|---|---|
| Library | `include/numerical/`, `src/` | The methods. No terminal input or output. |
| Programs | `apps/` | Ask for input, call the library and print the result. |

Keeping them apart lets the unit tests call each method directly, and lets other code use the library. The programs are thin: most only ask, call one function and print.

## Library

```mermaid
graph TD
  grid_search --> shear_stress_model
  genetic_algorithm --> shear_stress_model
  topsis --> decision_problem
  promethee --> decision_problem
  bisection
  collatz
  fourier
```

Arrows point to the header that a header includes. `bisection`, `collatz` and `fourier` stand alone.

To use it from another CMake project, add this repository with `add_subdirectory` and link to the `numerical` target.

## Decisions

- **Errors are exceptions.** A function checks its arguments and throws `std::invalid_argument` for a bad one, and `std::runtime_error` or `std::overflow_error` for a failure it could not foresee. Programs catch them in `console::run`, print the message to standard error and exit with status 1.
- **Randomness is passed in.** The genetic algorithm takes its random engine as an argument, so tests can repeat a run with a fixed seed. The program seeds it from `std::random_device`.
- **Loops count in integers.** Grid points and integration steps are computed from an integer index, so rounding never adds up and the last point is never skipped.
- **Numbers are `double`.** `long double` is no more precise than `double` on some platforms, so using it would make results depend on the machine.
- **The parameters B to F are an array.** One loop handles all five, instead of five copies of the code.

## Tests

| Tests | What they check |
|---|---|
| `tests/unit/` | Each library function, against results known from theory, and each error it throws |
| `tests/test_programs.py` | Each program from start to finish, on the files in `examples/` |

`tests/unit/check.hpp` holds the few helpers the unit tests need, so the build downloads nothing.
