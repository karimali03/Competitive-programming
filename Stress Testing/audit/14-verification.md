# Miscellaneous verification

Run from the repository root. The optional baseline mode needs local commit `481b989` and reproduces its failures before running the fixed suite.

```sh
python3 'Stress Testing/audit/14-run.py' --baseline
python3 'Stress Testing/audit/14-run.py' --count 1 --first-seed 42
```

## Baseline counterexamples

| Source | Fixture | Observed at `481b989` |
| --- | --- | --- |
| `functions.cpp` | Compile with the contest preamble | Interval predicate used missing `.f` and `.s` pair members. |
| `mex.cpp` | Compile with `#define int long long` | The functional cast expanded to invalid `long long(...)`. |
| `split.cpp` | Compile with `#define int long long` | `max(2,k)` could deduce neither the narrow nor widened type. The existing minimum of two groups is preserved. |
| `randomizer.cpp` and `read line.cpp` | Paste at namespace scope | Scope-invalid example statements prevented compilation. The randomizer also had two global `rng` definitions. |
| `mex.cpp` | `{-1}` | Sanitizer diagnosed out-of-bounds access. Correct MEX is 0. |
| `overflow.cpp` | `calculateDirectCostMethod1(3,0)` | Sanitizer diagnosed division by zero. Correct result is 0. |
| `functions.cpp` | `sum_all(LLONG_MAX,LLONG_MAX)` | Sanitizer diagnosed signed overflow although the sum is `LLONG_MAX`. The fixture supplies the absent pair shorthands to isolate the arithmetic failure. |
| `randomizer.cpp` | `rand_range(LLONG_MIN, LLONG_MAX)` | Sanitizer diagnosed overflow when computing the width. The original callable prefix was isolated from the broken examples. |
| `randomizer.cpp` | Seed 41, 100 calls to `rand_range(0,1LL<<40)` | Every draw stayed at or below `UINT_MAX`. A single 32-bit engine result made all higher results unreachable. |
| `read line.cpp` | No prior extraction, input `4 7\n9\n` | The first line was lost. The callable helper reads one line and allows explicitly discarding a pending line after formatted extraction. |
| `interactive.cpp` | Reply `bad` to `? alpha` | The old helper passed 0 to the caller, which emitted `! 0 9` despite the invalid reply. An EOF can also leave the old local uninitialized, found by inspection. |

The case-conversion calls now pass `unsigned char` values to the C library. The original passed negative `char` values directly, violating its argument domain on signed-char implementations. The fixed C-locale run checks every byte.

## Executed checks

The driver passed 18 syntax checks for nine files in both GNU C++17 integer modes. Its differential suite reuses the data-structures generator and direct range-sum oracle and the game-theory sort-based MEX oracle. Each build passed 3,000 deterministic seeds and 6,036,741 checks, covering a 200,000-element fixed-size MEX array, large split and window cases, all byte values, and wide RNG and arithmetic boundaries. Six interactive transcripts passed per build with flushing, sentinel, malformed response, and EOF fixtures. The builds use optimized GNU C++17 in both modes and widened Clang with ASan and UBSan. Baseline mode reproduced five compiler failures, four sanitizer failures, and three additional behavior failures.

The simulated judge uses pipes. Real judge behavior, distributions across standard library implementations, locale behavior beyond the C locale, and deliberately invalid callback contracts remain outside this verification. LeakSanitizer is disabled for the workspace's ptrace restriction.
