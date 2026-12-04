# Data Structures verification

The [selection table](../../templates/04-%20Data%20Structures/README.md) inventories all 13 original sources and the new Li Chao tree. The differential harness includes all 14 sources. It uses the existing `lib/data-structures` seeded generators, line maximum oracle, and sorted-vector multiset oracle. Trie results are compared against direct scans and sorting of original keys.

## Reproducing baseline failures

Open the indicated source at `481b989`, prepend the contest headers and paste the test into `main`. Use `-std=gnu++17` and enable UBSan or ASan for the runtime errors. The cases are retained in `04-structures.cpp`.

| Source | Reproduction against baseline | Observed failure |
|---|---|---|
| `Trie/Binary Trie.cpp` | Insert 5 and 2, remove 5, then run `search(5)` and `find_max_xor(0)`. | Search returned true and maximum returned 5. Both followed stale edges. |
| `Trie/Binary Trie.cpp` | Call `rm(5)` on an empty instance. | UBSan detected vector access through a missing edge. |
| `Trie/Binary Trie.cpp` | Insert 0 twice and query `mex(0)`. | Returned 0 instead of 1 because multiplicity hid a full one-leaf branch. |
| `Trie/Binary Trie.cpp` | Insert 1 and query `calc(0,-1)`. | Counted a key even though XOR scores are nonnegative. |
| `Trie/Binary Trie 2.cpp` | Insert 1 and call `count_xor_leq(0, LLONG_MAX)`. | UBSan reported signed overflow on `limit + 1`. Range counting used the same overflowing expression for its right bound. |
| `Trie/trie.cpp` | Insert `""`, then call `word_exist("")`. | Returned false for the inserted empty word. |
| `Trie/trie.cpp` | Default alphabet, `auto_complete("{", output)`. | UBSan reported index 26 outside the child array. |
| `Trie/Digit Trie.cpp` | Call `insert_num(-1)`. | UBSan reported invalid subscript after conversion to `"-1"`. |
| `coordinate compression.cpp` | Build from `{8,2,2}`, then call `idx(5)`. | Returned 0 and inserted a third key into the lookup map. |
| `STLs/ordered set.cpp` | Parse after the preamble, with or without integer widening. | Plain mode fails on example statements at file scope. Wide mode also fails while parsing PBDS headers. |
| `STLs/rope.cpp` | Parse after `#define int long long`. | GNU rope's headers fail with duplicate integer type traits. |
| `STLs/set.cpp` | Parse the original file at namespace scope. | Its loop requires a caller and cannot compile there. It is now a callable predicate-based helper. |

The pointer trie allocated children with `new` and lacked a destructor. This leak was identified by reading the original code. The fix uses unique ownership. The invalid `less_equal` comparator in the original PBDS alias was also identified statically because it returns true for equal keys. The alias and the broken unguarded example were replaced with the strict pair-key wrapper and a bounded rank example.

## Executed checks

- GNU C++17 syntax checks accepted all 14 sources under the repository preamble in both ordinary and widened integer modes, for 28 successful checks.
- The differential runner below compiles and runs the same 3,000 seeds in optimized GNU C++17 ordinary and widened builds and a widened Clang build with ASan and UBSan. Each build passed all 3,000 seeds and 8,995,571 assertions after the review fixes.
- Candidate `5dc2eea` overflowed the stack on destruction after inserting a 200,000-character word under ASan. Autocomplete and teardown now use explicit stacks. The corrected suite tests lookup, autocomplete, move assignment and scope exit on a long key. An independent probe used a 400,000-character key.
- Candidate `5dc2eea` kept 200,000 coordinate slots after deduplicating 200,000 copies of one value. Both coordinate compression and Li Chao now retain storage proportional to distinct coordinates. The large fixture also reinitializes a Li Chao tree containing 200,000 distinct coordinates.
- Large cases covered 200,000 query coordinates and lines with known maximizing IDs, and 200,000 persistent XOR prefixes. Signed 64-bit line values and coordinates at both extremes were checked with wide products. Witness checks include the chosen XOR original key, PBDS rank, autocomplete ordering and owning line ID.
- Dense trie inputs used their documented alphabets. Random persistence queries used roots along a prefix timeline. The test also checked that inserting forks preserved the old counts. Worst-case rope timings and a fully saturated 31-bit XOR universe remain outside the tested capacity. LeakSanitizer was disabled under ptrace.

```sh
bash 'Stress Testing/audit/04-run.sh'
python3 'Stress Testing/audit/compile-snippets.py' --diagnostics 04
```
