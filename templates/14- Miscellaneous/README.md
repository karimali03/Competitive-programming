# Miscellaneous

Use the [contest preamble](<../01- Notes/main.cpp>). Keep generic names such as `INF` and `rng` in one snippet per translation unit, or rename them when combining templates.

| Need | Template | Cost and contract |
| --- | --- | --- |
| First missing nonnegative value once | [mex.cpp](mex.cpp) | O(n) time and space. Returns a value in `[0,n]`, ignoring negative and oversized entries. |
| MEX after replacements | [dynamic mex.cpp](<dynamic mex.cpp>) | O(n) construction and space, O(log n) point replacement, O(1) MEX. Fixed-size zero-based array. |
| Saturating a DP candidate | [overflow.cpp](overflow.cpp) | O(1) time and space. Both functions return `min(INF,(x-1)*c)` for `x >= 1` and `c >= 0`. Supports a zero multiplier. |
| Reproducible random ranges and shuffling | [randomizer.cpp](randomizer.cpp) | `rand_range(l,r)` samples the inclusive interval in expected O(1) time and O(1) space. `shuffle` takes O(n) time and O(1) extra space. Seed `rng` explicitly for repeatable runs on the same standard library. |
| Read an integer record by line | [read line.cpp](<read line.cpp>) | O(line length) time and space. `read_integer_line(values, in)` writes the integer prefix of one line. Blank lines give an empty vector and return true. EOF returns false. |
| Interact through a flushed query | [interactive.cpp](interactive.cpp) | O(query length) local output plus judge response time. `try_ask(question, response)` returns false on failed extraction. `ask` throws on the same failure. `ans(x,y)` emits `! x y` or `! -1` when `x == -1`. |
| Move a Mo window | [window.cpp](window.cpp) | O(endpoint distance) callback calls with O(1) extra space. Closed zero-based intervals and canonical empty ranges `[l,l-1]`. Use the callback overload or fill the hooks and reset the legacy globals for each test case. |
| Distribute fairly by position | [split.cpp](split.cpp) | O(n + max(2,k)) time and output space. Assign index `i` to `i % max(2,k)`, preserving the order within each group. Empty groups are possible. |
| Byte casing, consecutive deduplication, multiple sums, overlap | [functions.cpp](functions.cpp) | O(n) in-place string operations, O(1) multiple sum and intersection. The sum must fit `long long` and uses positive `c` and nonnegative `n`. Input closed intervals must have ordered endpoints. |

## Contest patterns

- Only `0..n` can be the MEX of `n` items. Under replacement, track how often each value occurs and whether its count crosses zero.
- For a nonnegative minimization DP, choose a cap above every relevant finite optimum. Check products before evaluating them. Widen or saturate later additions separately.
- Use the same solver seed to replay a failing trial locally. For randomized frequency sampling, if the one value you seek occupies fraction `p` of the sampled range, `r` independent draws miss it with probability `(1-p)^r`. A failed sample provides no exact absence certificate.
- When switching from `operator>>` to line records, discard the pending line once if the record begins on the next line. This preserves later blank records.
- Check judge-specific status codes before sending another query. The supplied helper treats signed integers such as `-1` as ordinary responses until your protocol decides otherwise.
- Expand both ends before shrinking either end in Mo's algorithm. Callbacks can temporarily visit the gap between disjoint ranges. Keep their frequency and aggregate updates symmetric.

```cpp
DynamicMex missing({0, 1, 3});
missing.set_value(2, 2);
cout << missing.mex() << '\n';  // 3
```

All nine current snippets compile separately under GNU C++17 in both integer modes. The stress driver checks actual sources, range membership and sum witnesses, MEX after each update, and six flushed-protocol transcripts per build. [Counterexamples, commands, and limits](<../../Stress Testing/audit/14-verification.md>)
