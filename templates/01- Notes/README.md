# Notes

| Need | Reference | Contract and cost | Verification |
| --- | --- | --- | --- |
| Start a submission | [main.cpp](main.cpp) | Read a nonnegative case count, then call `solve()` once per case. For a single case, initialize the count to 1 and remove the read. The driver uses O(1) extra space. | GNU C++17 in both integer modes and widened Clang ASan/UBSan |
| Compare a candidate against brute force | [testing.cpp](testing.cpp) | Seeded single-file driver with explicit failure status and a replayable first mismatch. The maximum-subarray demo takes O(n) optimized or O(n²) brute time, with O(1) extra space for either solver. | Differential and driver tests |
| Pick an algorithm under contest pressure | [ACPC quick patterns](<ACPC quick patterns.md>), [short.md](short.md) | Start with the property that drives the algorithm and check its prerequisites. | Static notes review |
| Work through a difficult problem | [tips.md](tips.md), [notes.md](notes.md), [log.txt](log.txt) | Read for problem modeling, complexity estimates and construction ideas. | Static notes review |

Load headers before `#define int long long` and keep `signed main()`. The preamble keeps `co`, `ctz`, and `clz` as constant-time operations on 64-bit words. For zero, `co` returns 0 and `ctz` and `clz` return 64. Guard 64 before using either count as a bit index or shift. For a native-width vector that must interoperate with an external API, spell the element type `int32_t` explicitly.

## Stress testing

```sh
g++ -std=gnu++17 -O2 'templates/01- Notes/testing.cpp' -o /tmp/notes-stress
/tmp/notes-stress 42 5000
python3 'Stress Testing/audit/01-run.py'
```

`testing.cpp` defaults to seed 1 and 1,000 trials. Seed and count are unsigned decimal integers and the count must be positive. On a mismatch, the program prints the seed, 1-based trial number and input, then exits with code 1. Invalid arguments exit with code 2. The demo treats the empty-array maximum as `LLONG_MIN` and requires every subarray sum to fit `long long`.

`rand_range(l,r)` requires `l <= r`, draws from the inclusive range, and uses expected O(1) time and O(1) space. Vector, string, and permutation generators require nonnegative sizes and use linear time and space. `rand_graph(n,m,directed)` returns distinct loop-free edges between labels 1 through `n`. It throws `invalid_argument` for an impossible size. With at most half the possible edges it uses expected O(m log(m+1)) time and O(m) space. Rejection sampling slows near a complete graph.

When comparing constructions, validate the claimed objective and every selected item or edge. An independent brute force can enumerate small witnesses and help distinguish a modeling error from an implementation error. For a wrong answer, keep the failing seed and shrink the instance while preserving failure. Favor edge classes the generator rarely emits, such as repeated keys, all-negative inputs, disconnected components, or an empty answer.

## Reproduced baseline failures

| Baseline input or call | Baseline result | Fix |
| --- | --- | --- |
| `-9223372036854775808` as the case count | UBSan reports overflow in the decrement | Reject negative counts before the loop |
| `ctz(0ULL)` and `clz(0ULL)` | UBSan reports zero passed to the builtin | Return 64 for either count |
| `rand_range(LLONG_MIN,LLONG_MAX)` | UBSan reports overflow in the range width | Use `uniform_int_distribution<long long>` |
| `rand_graph(2,2)` with undirected edges | Times out while trying to draw a second distinct edge | Validate graph size before sampling |
| Force a disagreement between the two stress solvers | Prints a failure but exits with status 0 | Return status 1, include the input and seed |

The retained driver reproduced all six baseline failures. Optimized GNU C++17 in each integer mode and widened Clang ASan/UBSan each passed 4,000 deterministic trials and 357,565 assertions, plus 5,000 CLI smoke trials, invalid arguments, and mismatch replay. The driver builds real repository sources, instruments `solve()` to observe the case loop, and reuses the repository's `various` generator and brute force. Large fixtures cover a 500,000-element subarray input, a 200,000-element permutation, and complete directed and undirected graphs on 150 vertices. The sanitizer run disabled LeakSanitizer in the ptrace sandbox. Random distribution quality and performance limits on every judge remain outside the checks. See the [full audit](../../ACPC-AUDIT.md).
