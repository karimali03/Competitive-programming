# ACPC template audit

The audit starts from `481b989`, the fetched tip of `origin/acpc-template-audit`. It preserves that branch’s existing flow work and leaves uncommitted changes in the original checkout intact. The audit concerns `templates/` and the associated stress tests.

## Evidence

- **Differential** means a harness compiled the repository source and compared results against an independent reference. The folder report names the input domain and any witness checks.
- **Compile** means GNU C++17 accepted the source with the listed context. Linkage and algorithmic correctness require additional tests.
- **Static** means the audit inspected the implementation, notes, or integration requirements. A fragment may require a caller, another snippet, or problem-specific state.

The baseline compile sweep ran on 203 `.cpp` files. With the contest preamble, 138 passed syntax checking with ordinary `int` and 132 passed with `#define int long long`. The sets overlap on 128 files. The inputs include notes stored as `.cpp` and fragments that intentionally depend on an enclosing program.

The final sweep tested 209 `.cpp` files. Exactly 197 passed with the preamble alone in both integer modes. Eleven further snippets require the paste context described in their folder guide. Their dependencies include enclosing variables or statements, `Dinic`, convolution helpers, a caller-supplied modulus, or the data needed by `Sparse Table2.cpp`. The twelfth file is the prose reference `Flow/Modeling.cpp`. Every source that passed the preamble-only sweep on the baseline and remains a `.cpp` file still passes in the same modes.

```sh
python3 'Stress Testing/audit/compile-snippets.py' --diagnostics
```

The existing flow suite at `481b989` passed seeds 1–5000 with 831,888 assertions and seeds 100001–103000 with 504,718 assertions and Hao–Orlin enabled. Both batches ran with `g++ -std=gnu++17 -O2` and with Clang ASan and UBSan. The Clang runs used `ASAN_OPTIONS=detect_leaks=0` because LeakSanitizer cannot run under this workspace’s ptrace sandbox.

```sh
g++ -std=gnu++17 -O2 'Stress Testing/flow_stress.cpp' -o /tmp/acpc-flow
/tmp/acpc-flow 5000 1
/tmp/acpc-flow 3000 100001 hao
clang++ -std=gnu++17 -O1 -g -fsanitize=address,undefined \
  -fno-sanitize-recover=all -fno-omit-frame-pointer \
  'Stress Testing/flow_stress.cpp' -o /tmp/acpc-flow-san
ASAN_OPTIONS=detect_leaks=0 /tmp/acpc-flow-san 5000 1
ASAN_OPTIONS=detect_leaks=0 /tmp/acpc-flow-san 3000 100001 hao
```

## Folder results

The counts below refer to a single run unless the row specifies additional suites. Folder guides list the templates and intended paste contexts. Regression records identify inputs and the baseline outcomes they reproduce.

| Folder | Changes and executed checks | Reproduction |
| --- | --- | --- |
| [Notes](<templates/01- Notes/README.md>) | Preserved the preamble, defined zero bit counts, fixed the test-count loop, and made the testing example replayable. Three builds passed 4,000 trials and 357,565 checks each. The runner also passed 5,000 CLI trials and reproduced six baseline failures. | [Runner](<Stress Testing/audit/01-run.py>) |
| [Bitwise](<templates/02- Bitwise/README.md>) | Fixed snippet composition, NaN handling and subset sizing. Added packed subset sums, ranked XOR-basis queries and a full-width Gosper successor. Sixteen syntax checks passed. Four builds passed 3,000 seeds and 2,056,000 assertions each, plus three retained regressions. | [Runner](<Stress Testing/audit/02-run.sh>), [Regressions](<Stress Testing/audit/02-reproduce.sh>) |
| [Combinatorics](<templates/03- Combinatorics/README.md>) | Fixed binomial and factorial arithmetic, group counting, and Bayesian updates. Added Lucas queries and two reusable oracles. All ten sources compiled in both integer modes. Four builds passed 3,000 seeds each, including million-entry cases and 15 retained regressions. | [Verification](<Stress Testing/audit/03-verification.md>) |
| [Data Structures](<templates/04- Data Structures/README.md>) | Fixed trie deletion, MEX, ownership and lookup edge cases. Added compressed Li Chao and original-key witnesses. All 14 sources compiled in both integer modes. Three differential builds passed 3,000 seeds and 8,995,571 assertions each, including 200,000-size cases. | [Verification](<Stress Testing/audit/04-verification.md>) |
| [DP](<templates/05- DP/README.md>) | Fixed LIS boundaries, stale DP state, subset counts and widened XOR bounds. Added bounded knapsack, path witnesses, callable Knuth and partition DP, and SOS transforms. Three builds passed 3,000 seeds and 660,740 checks each. Five compilation and 17 runtime failures reproduced on the baseline. | [Verification](<Stress Testing/audit/05-counterexamples.md>) |
| [Graph Theory](<templates/06- Graph Theory/README.md>) | Fixed traversal, connectivity, shortest paths, spanning tree, and flow edge cases. Added iterative Euler trail, path and condensation helpers. 52 snippets compiled in their intended paste contexts in both integer modes. Three differential builds passed 5,000 seeds and 3,837,059 assertions each. The separate flow suite and wide-capacity tests also passed. | [Verification](<Stress Testing/audit/06_regressions.md>), [Flow](<templates/06- Graph Theory/Flow/README.md>) |
| [Number Theory](<templates/07- Number Theory/README.md>) | Fixed CRT, divisor and sieve state, convolution contracts, and signed arithmetic. Added floor sum and linear-congruence witnesses. All 30 sources passed native syntax checks in their intended contexts. Optimized and sanitized runs passed 42,000 cases each, plus targeted sieve and convolution sizes. | [Verification](<Stress Testing/audit/07-counterexamples.md>) |
| [Range Queries](<templates/08- Range Queries/README.md>) | Fixed identities, lazy state, splits, threshold witnesses, and overflow. Added two-Fenwick range addition and summation. Three builds passed 3,000 seeds each, including selected large cases and all 23 retained regressions. | [Runner](<Stress Testing/audit/08-run.sh>) |
| [Searching and Sorting](<templates/09- Searching and Sorting/README.md>) | Fixed widened counts, circular infeasibility and ternary termination. Added full-domain first-true and reusable range kth-largest queries. All seven sources compiled in both modes. Three builds passed 4,000 seeds and 691,441 checks each, plus 10 baseline reproductions. | [Runner](<Stress Testing/audit/09-run.py>) |
| [String Processing](<templates/10- String Processing/README.md>) | Fixed automaton resets and failure links, empty-pattern counts, and hash arithmetic. Added suffix array with LCP, match counts and string witnesses. Thirteen sources compiled in both integer modes. Three builds passed 4,000 seeds and 6,824,722 checks each, plus the 16 retained cases. | [Verification](<Stress Testing/audit/10-verification.md>) |
| [Trees](<templates/11- Trees/README.md>) | Fixed weighted and hashed LCA, subtree state and rerooting. Added a virtual tree and reusable subtree routines. All 12 sources compiled in both modes. Four differential builds passed 4,000 seeds and 3,678,534 checks each. Eight separate baseline regressions reproduced and passed after fixes. | [Runner](<Stress Testing/audit/11-run.sh>), [Regressions](<Stress Testing/audit/11-reproduce.sh>) |
| [General Ideas](<templates/12- general ideas/README.md>) | Corrected the diagonal invariant and the distinction between reachability chains and vertex-disjoint paths. Added a chain-partition witness and directional adjustment. Four builds passed 4,000 seeds and 615,737 checks each, with selected 200,000-element inputs and four baseline reproductions. | [Verification](<Stress Testing/audit/12-verification.md>) |
| [Game Theory](<templates/13 - Game Theory/README.md>) | Corrected strategy stealing and added iterative Grundy values, subtraction tables, and normal and misère Nim witnesses. Three builds passed 4,000 seeds and 633,903 checks each. The baseline prose compilation failure reproduced. | [Runner](<Stress Testing/audit/13-run.sh>) |
| [Miscellaneous](<templates/14- Miscellaneous/README.md>) | Fixed MEX, RNG, overflow, and interactive parsing. Added dynamic MEX, callable text and window helpers, and safer interactive responses. All nine sources passed isolated paste checks in both modes. Three builds passed 3,000 seeds, 6,036,741 checks, and six simulated judge transcripts each. | [Verification](<Stress Testing/audit/14-verification.md>) |

## Static review

The folder guides record the algorithm-selection criteria, indexing, assumptions, complexities, and invariants. Prose, proofs, and the combinatorics reference PDF received static review. Where a concrete implementation needs caller-supplied state, another snippet, or a problem-specific cost, the guide lists the required context. Independent reviewer findings and unresolved exercise cases appear below.

## Shared stress tooling

The original `stress.sh` returned success after a checker rejection and compiled over existing files named `sol`, `brute`, `gen`, and `chk`. To reproduce, run the `481b989` runner in a disposable copy of `Stress Testing/` using its intentionally faulty pair-sum `sol.cpp`. Seed 7 gives input `8 -2` followed by `-2 1 -1 -1 1 2 1 -1`. The buggy solution prints 2 and the brute force prints 3.

The updated runner returns failure and preserves that seed’s artifacts. It also accepts optional count and first-seed arguments so a batch can be reproduced exactly. GNU C++17 smoke runs compiled the generator and brute from each of the 11 pre-existing `lib/` topics and piped seeds 1, 5, and 42 through them successfully. The smoke runs check that the example commands execute. The folder suites provide the differential checks.

In a temporary copy, the updated runner accepted 3,000 consecutive seeds starting at 51 after applying the demo’s documented one-line fix. It also rejected the intentionally buggy demo on seed 7, stopped on a missing source and on a solution that exited with status 3, and left pre-existing local files intact.

## Independent checks

The integrated 128-bit CRT and floor-sum snippets independently matched Python integer arithmetic in 5,000 wide CRT systems and 5,000 floor sums. The test sampled 64-bit moduli and signed residues, and uses direct summation for the floor-sum oracle. The optimized GNU and Clang ASan/UBSan builds each passed all 10,000 cases using the actual contest preamble. [Reproduction](<Stress Testing/audit/07-wide-review.py>)

At `481b989`, a single `LLONG_MAX`-capacity edge exceeded the default bound for lower-bound and min-cost flow. Two forward edges with capacities `LLONG_MAX` and 3, plus a reverse edge fixed at 3, independently reproduced signed overflow in both cut and path witness accumulation. The fixed code uses a `LLONG_MAX` capacity limit and widens net witness arithmetic. It passed all three retained modes under optimized GNU C++17 in both integer modes and under widened Clang ASan/UBSan. The existing flow suite was rerun after the fix and passed 5,000 seeds in both normal and Hao–Orlin modes, with 831,888 and 841,888 assertions respectively, under both optimized and sanitized builds. [Boundary driver](<Stress Testing/audit/06-wide-flow.cpp>)

```sh
g++ -std=gnu++17 -O2 -DWIDE_INT 'Stress Testing/audit/06-wide-flow.cpp' -o /tmp/acpc-wide-flow
for mode in limits cut paths; do /tmp/acpc-wide-flow "$mode"; done
```

### Standards review

The independent reviewer reran the full Bitwise, Combinatorics, Data Structures and Miscellaneous suites on candidate `5dc2eea`. Each completed its listed GNU C++17 and sanitizer modes. The reviewer reproduced excessive retained capacity after deduplication in coordinate compression and Li Chao, and a pointer-trie crash on destruction after a successful lookup of a 200,000-character key under ASan. The corrected implementations compact the retained arrays and use explicit stacks for autocomplete and teardown. Independent optimized and sanitized probes also passed with 400,000-character keys and with reinitialization from 200,000 distinct coordinates to one.

The reviewer also flagged missing XOR-trie domain documentation and unchecked arithmetic in the stress runner's count and seed handling. Before the fix, a count of `18446744073709551615` wrapped and could report success without testing. Independent retests rejected out-of-range counts or seeds before compilation and checked both bounded and open-ended runs at `LLONG_MAX`.

### Spec review

The independent reviewer reran Notes, DP, Searching and Sorting, String Processing, General Ideas and Game Theory. The completed candidate runs matched the folder results for the unchanged suites. The separate exhaustive probe checked suffix-array order and LCP on 29,524 inputs, chain width and witnesses on 29,524 inputs per comparison mode, and 93,312 normal and misère Nim state checks.

The original decimal SOS caller could supply modular `add` and `sub` hooks. Candidate `5dc2eea` returned 12 instead of 5 for `dp[0] = dp[1] = 6` under modulus 7. The fix accepts a modulus explicitly. An independent widened ASan/UBSan probe passed all four million-entry transforms at moduli 7 and `LLONG_MAX`, including both inverse checks. [Migration and case](<Stress Testing/audit/05-counterexamples.md>)

### Algorithm review

The independent reviewer reran 5,000 graph and flow seeds each, 42,000 number-theory cases, all three range-query builds with 3,000 seeds each, and all four tree builds with 4,000 seeds each. Targeted ASan/UBSan probes reproduced three additional issues in `5dc2eea`:

- **Two-Fenwick endpoint overflow.** On two positions, add −1 to the first, 1 to the second, then `LLONG_MAX` to the first. The final total fits, while a shared Fenwick cell previously overflowed between endpoint updates. Both internal arrays and the query arithmetic are now wide.
- **Progression contribution overflow.** Start from `{-1,-1}` and add the constant `LLONG_MAX/2+1` across both widened positions. The contribution overflows `long long`, while the stored sum is `LLONG_MAX-1`. The updated tree widens the contribution and partial query arithmetic.
- **Large modulus FWHT overflow.** The singleton AND convolution of `mod-1` with itself at modulus 4,000,000,000 should return 1. The updated implementation widens modular arithmetic. An independent direct oracle matched 15,002 comparisons using wide moduli, including AND/OR near `LLONG_MAX` and XOR modulo `2^61−1`.

The two range probes and the FWHT probe passed independently after the fixes. The full affected suites also passed on the corrected sources. [Range runner](<Stress Testing/audit/08-run.sh>), [FWHT case](<Stress Testing/audit/07-counterexamples.md>)

## Outstanding risks

- Differential runs cover the finite domains and witnesses listed in each guide. Some optional graph variants, including the 2-SAT cardinality helpers and lower-bound supply flows, have compilation or static evidence only. Several proof and modeling files contain prose or illustrative fragments.
- Deep recursive graph and tree utilities still depend on the judge stack. Selected large runs covered 200,000-element or vertex cases, one-million-entry tables, and dense convolutions with 131,072 coefficients. The largest supported transform lengths and maximum flow performance on large adversarial graphs remain unmeasured.
- Floating-point convolution and ternary search remain sensitive to magnitude and conditioning. String hashes retain collision risk. Interactive tests used a simulated judge, and LeakSanitizer was unavailable under ptrace.
- Compatibility changes and replacements are linked from each folder guide. The original checkout retains its uncommitted files. The integrated branch is local and has the same contest solutions as `main`.
