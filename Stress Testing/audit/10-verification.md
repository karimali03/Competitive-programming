# String Processing audit record

Reviewed all 12 originals in `templates/10- String Processing/` at `481b989`. The folder selection guide lists each original, the new suffix-array snippet, and their prerequisites.

## Reproduction

Run from the repository root.

```sh
bash 'Stress Testing/audit/10-run.sh'
bash 'Stress Testing/audit/10-regressions.sh' baseline
bash 'Stress Testing/audit/10-regressions.sh'
```

The first command also accepts a seed count and first seed. For example `bash 'Stress Testing/audit/10-run.sh' 1 75` replays seed 75. The regression runner uses a temporary export for the baseline and checks its expected failures without switching branches.

| Case | Baseline counterexample | Repair |
| --- | --- | --- |
| 1 | Aho inserts `aa` and calls `build()` twice. Filled fallback transitions are enqueued as trie arcs. UBSan sees `1073741824 + 1073741824` overflow in a cycle. | Build is idempotent and inserts must precede it. |
| 2 | Insert only `aa`. State 2 must be a failure-tree child of state 1, but the baseline attaches it to root by the nearest terminal link. | Build Euler intervals from failure edges and use an explicit stack. |
| 3 | Aho inserts the empty pattern and searches `a`. Expected starts are `{0,1}` and baseline reports none. | Emit one match per boundary per empty pattern. |
| 4 | Construct SAM for `aa`, then call `build_topology_and_counts()` again. Count of `a` increases from 2 to 3. | Reset all state contributions before suffix-link propagation. |
| 5 | Construct SAM for `a`, append `a`, then count `a`. Baseline returns stale count 1. | Rebuild on first frequency query after append. |
| 6 | Empty pattern in SAM for `a` returns 1 instead of 2. | Return text length + 1 for the empty pattern. |
| 7 | `prefix_substr("")` returns `{0}`. The empty prefix has one boundary. | Set the zero-length prefix count explicitly. |
| 8 | Construct Manacher for `abba`, clear its public text, and call `build()`. The returned count vector still has size 4. | Refresh dimensions from the current text when building. |
| 9 | `HASH{}({4,-1})` shifts a negative signed value left. UBSan rejects it. | Combine two unsigned hash results. |
| 10, 11 | Plain integer single and double hash `INIT()` multiply residues by their bases in 32-bit arithmetic. UBSan observes overflow during both precomputations. | Widen products and grow tables in linear time using one inverse per base. |
| 12, 13 | Prepopulate valid powers, then hash 16 copies of `z`. UBSan catches 32-bit overflow of character coefficient times residue in both constructors. | Widen character terms before addition. |
| Compile | `gp hash.cpp` references the extension namespace before including its header. The header also requires ordinary `int` and the example declares a macro-sensitive `int main`. | Include before namespace usage, temporarily restore `int` for the system header, and make the example callable. |
| Compile | `xor hashing.cpp` assigns a vector of long long to a vector of int in plain mode. | Keep 64-bit storage independently of the macro. |
| Compile | `perodic string.cpp` starts with un-commented Markdown. | Keep the period definitions in comments and expose three helpers over the KMP prefix array. |

The two eager hash initialization APIs remain available. The Aho count-only overload now returns the total instead of being a placeholder. It and the occurrence-list overload accept read-only inputs. `build_failTree()` gives actual suffix-failure ancestry. If a caller needs only terminal hops, follow `exit_link`. `gp hash.cpp` now provides `gp_hash_example()` for an optional call from the caller's `main`.

## Executed checks

- Seeds 1–4000 passed in each of GNU C++17 optimized plain and widened modes and Clang ASan/UBSan widened mode. Each run executed 6,824,722 assertions including deterministic boundary and large cases.
- The 13 sources passed 26 individual GNU C++17 syntax checks after the actual Notes preamble, once per integer mode.
- The reference suite directly compares suffix-array ranks, LCPs, KMP and Z, palindromes by interval and endpoint, dictionary matches and positions, failure-ancestry intervals, SAM counts and witnesses, and modular hashes with naive references. It also checks hash-table state against an ordered map, sizes and contents during deletion, and the XOR parity behavior.
- Large cases include long uniform texts of length 200,000 for SAM, Aho’s failure tree, the suffix array and Manacher. Hash checks reach capacities of 1,000,005 and 200,005.
- LeakSanitizer was disabled because it cannot run under the workspace's ptrace restriction. Hash arithmetic was verified against the defining formulas. The suite does not certify collision resistance, expected hash-table timings on adversarial keys, or memory/performance at lengths beyond the exercised cases.
