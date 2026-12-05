# Bitwise

Paste the chosen snippet at namespace scope after the contest preamble. Bit indices start at 0. The signed mask helpers accept nonnegative `long long` values and use bits 0 through 62. Use unsigned values for 64-bit words including bit 63. `#define int long long` leaves a literal like `1` at its original width. Use `1LL` for signed masks and `1ULL` for unsigned masks, with the shift strictly below the chosen width.

| Need | Template | Complexity | Contract |
| --- | --- | --- | --- |
| Print an integer in another base | [bin.cpp](bin.cpp) | O(d) time and space for d digits | `toBase(x,b)` uses uppercase digits for base 2–36 and handles zero. `fractionToBinary(x,k)` accepts finite x in [0,1), prints at most k fractional bits, and adds `...` if truncated. |
| Test, set, clear or toggle a bit | [bit_ops.cpp](bit_ops.cpp) | O(1) time and space | Use bits 0–62. Lowest and highest set-bit indices are −1 at zero. The adjacent-pair swap preserves bit 62. |
| Extract a field or compare sets | [masks.cpp](masks.cpp) | O(1) time and space | Extraction uses inclusive bit endpoints. Low masks clamp their size to 0–63. The duplicate helpers are guarded so both mask files can be pasted in either order. |
| Enumerate or count submasks | [submask.cpp](submask.cpp) | O(2^k) for enumeration with k set bits, O(63) for count, O(1) extra space | The count includes zero. The exact count is unsigned and can be 2^63. The older signed helper caps at `LLONG_MAX`. |
| Enumerate fixed-cardinality or one-bit-change masks | [submask.cpp](submask.cpp) | O(1) per Gosper successor or Gray code, O(63) to invert a Gray code, O(1) space | `nextSamePopcount(x, next)` writes the next unsigned 64-bit mask with equal popcount and returns true if it exists. The Gray helpers use nonnegative signed values. |
| Count ones over a consecutive range | [counting.cpp](counting.cpp) | O(1) per bit, O(63) for total, O(1) space | Endpoints are inclusive. The exact total uses `__int128`. The older signed total caps at `LLONG_MAX`. |
| Find reachable subset sums | [bitset.cpp](bitset.cpp) | O(n(S+1)) scalar time, O(S+1) bytes, or O(n ceil((S+1)/w)) word operations and O(S+1) bits with GNU `bitset` | Values are nonnegative, belong to a 0/1 subset, and sums greater than S are ignored. Set `MAX_SUBSET_SUM` for the packed variant and call `possibleSubsetSumsBitset(values)`. Test a target within the cap with `bits[target]`. |
| Reach, optimize, or rank subset XORs | [xor basis.cpp](<xor basis.cpp>) | O(63) insert and query, O(63) space | Arbitrary subsets of nonnegative values. `kthXor(k)` orders distinct answers from zero and returns −1 for out-of-range k. Rank counts independent pivots. |
| XOR a consecutive interval or cancel pairs | [xor.cpp](xor.cpp) | O(1) interval, O(n) pair cancellation, O(1) space | Range endpoints are inclusive and nonnegative. `singleNumberTwice` assumes exactly one unpaired value. It accepts signed values. |

## Modeling patterns

- **Count contributions per bit.** With c ones and z zeros, the number of unordered pairs contributing a set bit is c·z for XOR, C(c,2) for AND, and C(c+z,2)−C(z,2) for OR. Multiply by the bit's weight and widen the final sum if needed. Prefix XOR turns a subarray XOR into one XOR of two prefix values.
- **Count blocks instead of scanning values.** A bit at index b has 2^b zeros followed by 2^b ones. Use complete periods and the partial suffix. Convert an inclusive interval into a difference of prefixes with a separate check at the left endpoint zero.
- **Turn inclusion into a mask test.** A submask satisfies `(s & m) == s`. Enumerating every submask of every n-bit mask takes O(3^n). If the task aggregates all submasks for every mask, check SOS DP.
- **Use the basis when the choices are arbitrary subsets.** Elimination always removes the highest set bit, leaving at most one pivot at each position. The pivot bits divide sorted distinct XORs into equal blocks, which allows `kthXor` to choose one output bit per pivot. Use a binary trie when each candidate is one original number. Cardinality and contiguity constraints require extra state.
- **Exploit adjacent state changes.** Gray code changes one bit between successive states, so one insertion or removal updates the maintained score. Use Gosper's successor to enumerate sets of one fixed size. For an n-bit universe, stop once the successor uses a bit outside [0,n).
- **Prove the update direction.** Scalar subset-sum DP scans downward so an item can contribute once. The packed update `bits |= bits << value` uses the state before that item. A large value can be skipped when all values are nonnegative.
- **Use the sum–XOR gap as a monotone score.** Appending nonnegative x increases sum minus XOR by `2 * (oldXor & x)`. Keep the sum and weighted products wide enough when turning a bound on that gap into a sliding-window test.

## Verification

The differential suite compiles actual snippets and reuses the bitwise generators and brute library. Its independent checks enumerate subsets and submasks, validate the reachable and ranked XORs, and compare individual bit operations with `std::bitset`. It exercises all 63 pivots, signed extremes, overflow at the 64-bit successor boundary, and a 200,001-bit packed subset-sum case. The stress library includes a reusable sparse-submask enumerator.

All eight sources passed standalone GNU C++17 syntax checks in both integer modes. Optimized GNU and Clang ASan/UBSan builds each passed 3,000 deterministic seeds and 2,056,000 checks in each integer mode. The runs used the integrated Notes preamble. The sanitizer runs use `ASAN_OPTIONS=detect_leaks=0` for the ptrace sandbox.

| Baseline counterexample | Expected behavior |
| --- | --- |
| Paste `masks.cpp` and `submask.cpp` together. The two shared helper names were redefined. | Both paste orders compile and run. |
| `fractionToBinary(quiet_NaN(), 3)` returned `.000...`. | Return `Error`. |
| `possibleSubsetSums({}, LLONG_MAX)` overflowed inside the vector size expression with widened integers. | The allocation request fails with `length_error` on GNU libstdc++ before any DP work. |

Run from the repository root.

```sh
bash 'Stress Testing/audit/02-run.sh'
bash 'Stress Testing/audit/02-reproduce.sh'
```

Enumeration formulas in comments received static review. Runtime grows exponentially with submask or subset count. The large packed case checks correctness at one practical cap, while performance and memory remain instance-dependent. The scalar subset-sum vector requires a feasible allocation.
