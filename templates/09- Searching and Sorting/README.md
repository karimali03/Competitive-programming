# Searching and Sorting

Copy one snippet below the contest preamble, then place calls inside `solve()`. Array indices are 0-based except for the explicitly 1-based circular weights.

| Need | Template | Time / space | Contract |
| --- | --- | --- | --- |
| Locate a value or monotone boundary | [Binary search](binary_search.cpp) | O(log(m+1)) time, O(1) space | `lower_bound` gives first value ≥ x and `upper_bound` gives first > x in sorted `[start,end)`. Both return `end` when absent. `first_true(lo, hi, feasible, answer)` checks a closed integer range and returns true if it writes the first feasible value. |
| Count crossed pairs or adjacent swaps | [Inversions](<count inversions.cpp>) | O(m log(m+1)) time, O(m) extra space | `countInversions` returns a 64-bit count and sorts the inclusive subrange in place. Equal values never count. A reversed or empty range gives zero. |
| Sort letters with a known alphabet | [Counting sort](<count sort.cpp>) | O(n + 26) time, O(26) extra space beyond output | `count_sort` returns a sorted copy of lowercase ASCII letters. Empty input gives an empty string. |
| Sort by several keys or choose a priority | [Comparators](custom_sort.cpp) | O(1) per comparison, O(n log(n+1)) to sort, O(log(n+1)) per heap or tree update | Pair examples compare first key, then second. `node` gives a heap with smallest distance at top. |
| kth largest in many static ranges | [Parallel binary search](<parallel binary search.cpp>) | O(n log(n+1)) sort, O((n+q) log²(n+1)) total for n ≥ 1, O(n+q) extra space | Batch of `{l,r,k}` with inclusive array indices and 1-based k. Repeated values count separately. Check each result's `found` flag before reading `value`. An empty array is handled in O(q). |
| Find a peak in a unimodal objective | [Ternary search](ternary_search.cpp) | O(log(m+1)) integer evaluations or a fixed real iteration budget, O(1) extra space | Climb and descent must be strict outside any flat maximum. Both new helpers return a maximizing point, approximately in the real case. The old integer wrapper returns a point and the real wrapper returns the objective value. |
| Count distinct-bounded subarrays or minimize circular length | [Two pointers](two_pointers.cpp) | O(n log(d+1)) time and O(d) space for distinct-bounded counts, where d is the smaller of the limit and distinct count. O(M) time and O(1) extra space for the circle. | `atMostK` counts nonempty subarrays and returns zero for k ≤ 0. `circular_two_pointer` expects `cnt[1..M]` nonnegative, returns zero for NEED ≤ 0, and returns −1 when impossible. |

## Patterns

- **Search the decision boundary.** For a minimum feasible answer, prove feasibility survives an increase. Keep the first true point in the live interval. Use `first_true` when the endpoint can equal the largest representable integer.
- **Sweep shared state once per round.** For range kth largest, activate indices from highest value to lowest and use an interval count. Each query can binary-search its first sufficient prefix. The same pattern works for earliest connectivity when each round replays link operations in order with a fresh DSU.
- **Count crossings during a merge.** When taking an element from the left half, every already-taken element on the right is smaller. Taking the left copy first on ties keeps duplicates from contributing inversions. Transform a distinct permutation into positions in the desired order to count adjacent swaps.
- **Charge each pointer movement once.** For at most K distinct values, every start at or after the current left endpoint gives a valid subarray ending at the current right. Subtract two at-most counts for exactly K. A circular nonnegative sum can use the same sweep over virtual positions up to twice the array size, with each window capped at M.
- **Order ties intentionally.** For strict LIS with two keys, sorting one key ascending and breaking ties on the other descending can forbid choosing equal first keys. For heaps, the comparator reports which argument has lower priority.
- **Check the shape before ternary search.** Flat regions below the maximum can make equal comparisons ambiguous. For a discrete convex cost, binary search the sign of the successive difference when that sign is monotone.

```cpp
auto answers = parallel_kth_largest(a, {{0, 5, 2}});
int first;
if (first_true(0LL, upper, feasible, first)) cout << first << '\n';
auto best = ternary_argmax_int(0LL, limit, objective);
```

`0LL` in the examples matches the widened preamble. The snippet argument types follow the chosen integer mode.

## Verification

[Audit runner](<../../Stress Testing/audit/09-run.py>) includes all seven actual snippets and extracts the current contest preamble. It reuses the repository's random vector/string generators and brute inversion, distinct-count and rank references. Additional checks enumerate circular windows, scan binary-search and ternary witnesses, and verify sort and heap order.

```sh
python3 'Stress Testing/audit/09-run.py'
python3 'Stress Testing/audit/09-run.py' --baseline
```

All seven files passed independent GNU C++17 syntax checks in both integer modes. Optimized GNU C++17 in both modes and widened Clang ASan/UBSan each passed seeds 1–4000 and 691,441 assertions. Capacity checks exercised 200,000 inversions inputs, window inputs, letters, and range queries. The Clang run used `ASAN_OPTIONS=detect_leaks=0` for this sandbox.

The baseline runner compiles original source from `481b989` and checks the failures below.

| Original source | Input or condition | Baseline behavior |
| --- | --- | --- |
| Counting sort, comparator examples, parallel search | Paste after the preamble at namespace scope | Statements at namespace scope fail compilation. The parallel example also had an unspecified segment tree dependency. |
| Inversion count | 100,000 descending integers in native mode | Signed overflow for the 4,999,950,000 inversions. |
| At most K distinct | 100,000 copies of 1 with K=1 in native mode | Signed overflow for the 5,000,050,000 valid subarrays. |
| At most K distinct | `{1,2}` with K=−1 | Returns 3 after an unsigned size comparison. The result should be zero. |
| Circular window | `{0,1}` with M=1 and NEED=2 | Returns 1 for an impossible query. |
| Circular window | Two weights of `INT_MAX-2` and NEED=`INT_MAX`, native mode | Signed overflow when the two-element window reaches the target. |
| Integer ternary search | The full `[LLONG_MIN,LLONG_MAX]` domain in widened mode | Signed overflow computing the interval width. |
| Real ternary search | `[1e30,nextafter(1e30,DBL_MAX)]` | Interior points round to the endpoints and the loop fails to progress. |

Native callers that store the inversion or distinct-window count in `int` should widen their receiving variable. The old circular example reported M both for a full-circle solution and for failure. The new −1 distinguishes failure. The original counting-sort and parallel-search fragments are now callable and return results. The integer `calc` example now returns `__int128` to compare the full signed domain. The legacy overloaded `ternary_search` uses typed integer or double bounds. Real search accuracy depends on scale and on the precision of the objective.
