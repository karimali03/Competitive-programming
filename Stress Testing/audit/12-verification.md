# General Ideas verification

The audit read the three original files, `diagonal.cpp`, `dilworth.cpp`, and `min cost.cpp`, at `481b989`. Their explanations now live in linked Markdown. The new executable templates return a minimum chain partition and the extremal feasible sequence for two common one-sided adjustment constraints.

## Retained baseline failures

| Original | Reproduction | Result |
| --- | --- | --- |
| `diagonal.cpp` | Compile the original. Compare the listed formula with the table at x=1 and t=0. | Un-commented table fails compilation. Its first table prints −1 where x−t gives 1. |
| `min cost.cpp` | Compile the original. Extract its decrement loop and run with `a={LLONG_MAX,LLONG_MAX}` and `K=1`, then `a={LLONG_MIN,LLONG_MAX}` and `K=0`. | Raw prose fails compilation. The extracted loop overflows when adding the step in the first case, and when subtracting to accumulate cost in the second. |
| `min cost.cpp` | For max rise 0, check `{4,4}` and then decrease its first coordinate to 3. | Feasibility can be lost when a predecessor is decreased. The new proof uses componentwise domination. |
| `dilworth.cpp` | Use arcs a→c, b→c, c→d, c→e. | Two reachability chains cover all vertices. An actual-edge split graph has maximum matching size 2 and needs three vertex-disjoint paths. The executable suite checks both matching sizes with the graph brute. |

## Executed checks

```bash
bash 'Stress Testing/audit/12-baseline.sh'
bash 'Stress Testing/audit/12-run.sh'
```

The baseline script reproduced both compiler failures and both sanitizer reports. The final suite compiles each actual snippet in both GNU C++17 integer modes. Each optimized GNU build and Clang ASan/UBSan build in both modes passed 4,000 independent deterministic seeds and 615,737 assertions, including 200,000-item chain partition and adjustment cases.

The suite uses the repository’s `various` generator and LIS brute, the graph reachability and matching brutes, a subset-partition oracle, and an exhaustive bounded dynamic program for adjustment costs. It checks chain membership, uniqueness and order, strict grid dominance with coordinate ties, and feasibility and recomputed cost of both returned adjustment witnesses. It checks full-width arithmetic and infeasible 64-bit outputs separately.

The diagonal proof, modeling patterns and coupling counterexample received static review. The tests use a fixed domain for small exhaustive comparisons and selected large inputs. Large reachability closures and one-sided changes on arbitrary dependency graphs remain outside the measured scope.
