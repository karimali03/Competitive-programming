# DP regression and test record

`bash 'Stress Testing/audit/05-run.sh'` compiles the checked-in DP sources and runs the same seeded differential suite with GCC native int, GCC contest int and Clang ASan/UBSan contest int. The optional arguments choose the seed count and first seed, in that order. LeakSanitizer is disabled in this workspace.

`python3 'Stress Testing/audit/05-baseline.py'` extracts the original sources from `481b989`, compiles them with the original contest preamble, and reproduces these failures.

| Source | Reproduction | Baseline result | Fixed result |
| --- | --- | --- | --- |
| 2D assignment | `init(); dp[60][60]` | Old unreachable sentinel, 4611686018427387904 | 65534, checked independently with separate previous and next layers |
| 2D assignment and subset counting | Compile with ordinary `int` | Mixed integral arguments fail deduction in `std::min` | Both compile in native and contest integer modes |
| LIS | `calcLIS({})` or `calcLIS({INT_MAX})` with a named vector | Empty witness indexed | Empty vector or one valid index |
| Quadratic LIS | Named vector `{INT_MIN}` | Returns 0 and changes the vector size from 1 to 2 | Returns 1 and preserves the vector |
| Quadratic LIS | 2,501 zeros | Stack array indexed out of bounds | O(n) dynamic DP space |
| Decimal digit DP | `dp_digit(0,0)` | Calls `back()` on an empty witness after trimming | Returns 0 and sets `res="0"` |
| Binary digit DP | Three singleton intervals with values 2³², 0 and 0 | Truncates high bits and counts one triple | Counts zero |
| DAG path | `g={{1},{}}` | Returns vertices `1 0` | Returns `0 1` in directed path order |
| DAG path | Empty graph | Indexes a nonexistent predecessor | Returns an empty result |
| Subset counting | Six weight-1 items, capacity 3 | Counts four ways to total 1 | Counts six ways, since indices are distinct |
| Subset counting | Capacity 0 and one item with weight 0 or 1 | Counts one instead of two for weight 0. Out-of-bounds write for weight 1. | Coefficient 0 is two or one, respectively |
| Divide-and-conquer partition | One group and label −1 | Negative occurrence-array index | Cost 0 after compression |
| Divide-and-conquer partition | Solve `[0,0,10,0,10]`, then `[10,20]`, both with one group | Prints 5 then 2, retaining positions for label 10 | Prints 5 then 0 |
| Knuth optimization | `solve(0)` | Indexes an empty interval | Reports 0 |
| Knuth optimization | Customize `C` to return `LLONG_MAX`, solve a pair | Returns 10¹⁸ because the initial sentinel is smaller than the valid result | Returns `LLONG_MAX` |
| Maximum subarray | Compile with the actual contest preamble | Missing vector extraction overload | Reads each element explicitly |
| Maximum subarray | Supply the missing extraction shim, then solve `[1,2]` and `[-5]` | Prints 3 twice because the memo flags are stale | Prints 3 then −5 |
| Inequality permutations | Compile the full file | Duplicate global definitions and `solve` | Single rank-prefix implementation |
| Base-B SOS | Compile with the actual contest preamble | Undefined arithmetic hooks | Built-in signed arithmetic, with the required representable range documented |

## Public behavior

- `DAG` now returns a forward traversal and reports cyclic input with an empty vector. The legacy DFS helper is still present for manual topological traversal of DAGs.
- `knapsack_trick` returns exact index-subset counts. Binary bundles worked for feasibility, where several ways to choose or group identical weights are equivalent. Call `knapsack_remove_one` and `knapsack_add_one` around removal queries.
- `2d.cpp` uses a `long long` table in both integer modes and exposes `INF=LLONG_MAX`.
- For decimal SOS with modular arithmetic, pass the modulus explicitly to the transform and inverse, as in `SOS_subsets(dp, 7)` and `Inverse_SOS_subsets(dp, 7)`. The original code called global `add` and `sub` helpers. The review regression starts with `dp[0] = dp[1] = 6` under modulus 7. A plain sum gives 12, while the modular sum gives 5. The one-argument wrappers perform ordinary arithmetic.

## Runs

Each of the three builds completed seeds 1–3000 and 660,740 checks after the modular SOS fix. The baseline reproducer confirmed five compile failures and 17 runtime cases, including eight instrumented failures.

The automated stress suite uses `Stress Testing/lib/various` and `lib/bitwise`. It also uses cubic interval oracles, direct search over decimal ranges, complete small permutations and DAG paths, and direct componentwise aggregation for small nonbinary alphabets.

The large cases use a 200,000-vertex chain, 200,000-element LIS and Kadane inputs, bounded knapsack with capacity 200,000, a 35,005-element divide-and-conquer input, 2,005 leaves for Knuth, a permutation pattern of length 3,000, and full 2²⁰ and 10⁶ transform tables. The independent two-layer assignment recurrence compares all 4,096 table entries. Arbitrary user-defined Knuth costs and performance at the full D&C group bound were reviewed as contracts.
