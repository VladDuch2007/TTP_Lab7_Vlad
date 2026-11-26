# TPP Laboratory Work 7 - Regression Analysis

Student: Duchinsky Vladyslav Stanislavovych, FIT-3-17.

This project modernizes the **RegressionLib** component from laboratory work 4
(`linearRegression`, `predict`, `rSquared`, `residuals`).
Source project: https://github.com/VladDuch2007/TPP_Lab4_Duchinsky_Verhunenko

## Requirements

- C++20, Visual Studio with CMake and Ninja, vcpkg (`gtest` from `vcpkg.json`)
- Compile with CMake (`Build -> Build All`)

## Targets

- `Lab7_Regression_Demo` - library, normal operations, exception flow and RAII
- `Lab7_Regression_AntipatternDemo` - int/string throwing, catch(...), slicing
- `Lab7_Regression_Tests` - ordinary Google Test suite (should pass)
- `Lab7_Regression_NegativeTest` - deliberately broken library (must fail)

## Invariants

`RegressionDataset` has at least two finite observation pairs with equal numbers of X and Y,
nonzero X variance, nonzero Y variance, and a finite computable regression model including R-squared.
Both observations and model always refer to the same dataset.

## Exception hierarchy and examples

`std::runtime_error` -> `RegressionException` ->
- `InsufficientDataException` (sample size)
- `InvalidObservationException` (index, field, received value)
- `DegenerateRegressionException` (constant X)
- `UndefinedDeterminationException` (constant Y, R-squared undefined)

Standard exceptions:
- `std::invalid_argument` for X/Y size mismatch or invalid prediction X
- `std::overflow_error` for unrepresentable calculated output

## Safety contracts

- `RegressionDataset::replaceObservations()` **strong**: check and calculate everything before `swap` and model assignment; on any exception both old observations and model survive.
- `RegressionDataset::size()`, `observations()`, `model()` **no-throw** (read only).
- `predict()`, `residuals()`, library calculations **strong** for owning dataset: no mutations.
- `ScopeLogger::~ScopeLogger()` **no-throw** and demonstrates stack unwinding.

## Expected RAII trace (written before execution)

```
[ENTER] level1
[ENTER] level2
[ENTER] level3
[EXIT] level3
[LOG] level2: All X values are identical
[EXIT] level2
[EXIT] level1
[MAIN] caught All X values are identical
```

These events demonstrate reverse-order destruction and `throw;` preserving exception type.

## Expected numerical results

For X = {1,2,3,4,5}, Y = {5,8,11,14,17}:
- slope 3, intercept 2, prediction at x=6 is 20, R-squared 1, five zero residuals.

## Negative self-control

The build contains a separate **fault-injected copy** of the library with `LAB7_INJECT_BUG=1`.
Its `replaceObservations()` mutates its internal vector before calculating the new model.
Running `Lab7_Regression_NegativeTest.exe` produces an **expected FAILED** assertion because
strong guarantee is violated. The ordinary library has no injected defect and its tests PASS.
This isolates the intentional bug and demonstrates both defect detection and recovery.
The negative executable is NOT added to the default CTest set.

## Build and test

Read `docs/RUN_UA.md` for exact Visual Studio steps. To use CTest after building:

```
ctest --test-dir out/build/default --output-on-failure
```

Do not commit `out/`, `.vs/`, binary files or build caches.
