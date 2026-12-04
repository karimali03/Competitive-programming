# Dynamic Programming

Each snippet is designed for the [contest preamble](<../01- Notes/main.cpp>). Pick the relevant file, since several snippets use the same globals. The test runner places each snippet in its own namespace and exercises both integer modes.

| Problem | Template | Time and space | Contract |
| --- | --- | --- | --- |
| Increasing or nondecreasing subsequence | [LIS.cpp](LIS.cpp) | O(n log n) time, O(n) space. Quadratic reference takes O(n²) time | `calcLIS(v)` returns increasing zero-based indices. `lis_indices(v,true)` permits equal values. `lengthOfLIS(v)` leaves input reusable. |
| Common subsequence | [LCS.cpp](LCS.cpp) | O(mn) table build and space, O(1) prefix-length lookup, O(m+n) witness | `dp[i][j]` describes prefix lengths i and j. Reconstruct with the same strings and table. |
| Maximum contiguous subarray | [max subarray.cpp](<max subarray.cpp>) | O(n) time, O(1) helper space | Chooses a nonempty subarray when possible. Returns 0 for empty input. Best sum fits `long long`. |
| Longest DAG path | [dp_dag.cpp](dp_dag.cpp) | O(V+E) time, O(V) extra space | Zero-based outgoing adjacency. `DAG(n,g)` returns vertices in traversal order. Empty result indicates an empty or cyclic graph. |
| Two target sums sharing single-use items | [2d.cpp](2d.cpp) | O(62·64²) build, O(64²) space, O(1) lookup | For sums in [0,63], each v in [1,62] contributes v to at most one sum at cost 2^v. `LLONG_MAX` denotes unreachable. Call `init()` first. |
| Count subsets and remove a known item | [knapsack trick.cpp](<knapsack trick.cpp>) | O((n+1)(W+1)) build, O(W+1) per change, O(W+1) DP space plus input copy, O(1) count lookup | Counts exact weights of subsets of item indices modulo 10⁹+7. Nonnegative weights, with zero handled as a factor of two. |
| Maximize value with bounded multiplicities | [Bounded Knapsack.cpp](<Bounded Knapsack.cpp>) | O((types+1)(W+1)) build, O(W+1) space, O(1) capacity lookup | Types hold {positive weight, signed value, nonnegative count}. Returns optimum for each at-most capacity. Results fit `long long`. |
| Split an array into g pieces with monotone optimal splits | [D&C.cpp](<D&C.cpp>) | O(n log n) label compression, O(gn log n) DP, O(KN) fixed table and O(N) window | The example minimizes the sum of first-to-last occurrence spans. Arbitrary signed labels, 0 ≤ n ≤ N, 0 ≤ g ≤ K. Nonempty input requires 1 ≤ g ≤ n. Invalid count or capacity gives −1. |
| Adjacent interval merges with monotone split bounds | [Knuth.cpp](Knuth.cpp) | O(n²) solve with O(1) cost, O(MAXN²) fixed space, O(1) interval lookup | Zero-based closed intervals. Use `knuth(n,cost)`. Singletons cost 0. The rightmost optimal split is in `opt[i][j]`. Each computed optimum fits `long long`. |
| Decimal digit property over an interval | [dp digits.cpp](<dp digits.cpp>) | O(B·10³) search, O(B·10²) memo storage, O(B·10) reconstruction for B digits | `dp_digit(l,r)` minimizes max digit minus min digit. Bounds are nonnegative representable integers. Global `res` holds the smallest optimal number. |
| Count XOR-zero triples in three intervals | [dp bits.cpp](<dp bits.cpp>) | O(B·2⁶·2³) time, O(B·2⁶) storage for B=64 | The full helper accepts unsigned 64-bit bounds. Intervals are closed, empty intervals give zero, counts use 10⁹+7. The `calc` wrapper takes signed nonnegative bounds. |
| Permutation with adjacent inequalities | [permutation.cpp](permutation.cpp) | O(n²) time, O(n) space | `count_inequality_permutations(s)` counts ranks 1 to `s.size()+1` satisfying `<` or `>`, modulo 10⁹+7. An empty pattern counts the singleton. |
| Componentwise subset/superset aggregation | [SOS.cpp](SOS.cpp), [sos b-base.cpp](<sos b-base.cpp>) | O(N log N) binary or O(DN) base-B for N=B^D. O(1) auxiliary space, O(1) transformed lookup | Ordinary sums must fit `long long`. Binary `sos_transform` takes a `vector<long long>` or a `long long` array and its length. For modular decimal sums, pass a positive modulus, for example `SOS_subsets(dp, 7)`, and supply canonical residues. Undo with the same direction and modulus. Binary wrappers use 2²⁰ entries and decimal wrappers use 10⁶ entries. |

## Problem-solving patterns

- **State only what affects future transitions.** In digit DP, track tightness independently on each bound and keep a started flag when leading zeros change the property. A counting query over [l,r] can often subtract two prefix counts. A minimum or witness over [l,r] needs the actual interval constraints.
- **Choose update order by item reuse.** A single-use knapsack update descends the weight dimension. A reusable item update ascends. In two-dimensional assignment, descend both coordinates so one item cannot be assigned to both totals.
- **Distinguish subset counts from feasibility.** Binary splitting multiplicities preserves feasible weights. For counting distinct subsets, one factor per physical item gives `(1+x^w)^count`. Remove a known positive weight w by solving `old[j]=new[j]+new[j-w]` in ascending j. For bounded maximum value, group capacities by residue modulo the weight and take a sliding maximum of adjusted scores.
- **Prove where the split can move.** Divide and conquer needs nondecreasing optimal cuts along a DP row. Knuth needs both neighboring interval bounds. Nonnegative interval sums satisfy the two Knuth cost conditions. The divide-and-conquer example sums weights of consecutive equal-label pairs fully contained in each segment, which gives the needed quadrangle inequality. Use unrestricted transitions if the proof fails.
- **Rank instead of value for inequalities.** When inserting a new permutation value, only its rank among the prefix and the previous last rank matter. The two sets of allowed predecessors are a prefix and suffix, enabling one prefix sum per row.
- **Record witness links when the state changes.** For LIS, store the predecessor from the previous length before changing the tails table. For DAG paths, update a vertex's predecessor only when its path length improves. For merge intervals the split table recursively recovers the merge tree.
- **Use transforms for componentwise order.** The count of masks disjoint from m is the subset aggregate at its complement within the chosen bits. To count exact OR values, apply subset SOS, map counts to powers of two, then invert. Decide whether the empty subset belongs before reading the coefficient for mask zero.

Example of a callable interval cost.

```cpp
auto cost = [&](int l, int r) { return prefix[r+1] - prefix[l]; };
auto answer = knuth(n, cost);
```

## Verification

The [runner](<../../Stress Testing/audit/05-run.sh>) compiles the actual source of all 13 existing snippets and the new bounded-knapsack implementation in GNU C++17 with ordinary and widened `int`, and in Clang ASan/UBSan with widened `int`. Each test batch runs 3,000 deterministic seeds by default. References include the existing LIS, LCS, max-subarray, 0/1 knapsack and submask routines, as well as independent enumeration and unrestricted transitions. The tests check witness indices, subsequences, paths, decimal values, and optimal splits. [Counterexamples and test record](<../../Stress Testing/audit/05-counterexamples.md>)

The callable functions have differential coverage within the documented sample domains. Large checks cover selected constraints. User-supplied costs, alternate DAG DFS consumers, and amendments to the problem-specific DP recurrence need their own tests.
