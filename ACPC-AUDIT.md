# ACPC template audit

The audit starts from `481b989`, the fetched tip of `origin/acpc-template-audit`. It preserves that branch’s existing flow work and leaves uncommitted changes in the original checkout intact. The audit concerns `templates/` and the associated stress tests.

## Evidence

- **Differential** means a harness compiled the repository source and compared results against an independent reference. The folder report names the input domain and any witness checks.
- **Compile** means GNU C++17 accepted the source with the listed context. Linkage and algorithmic correctness require additional tests.
- **Static** means the audit inspected the implementation, notes, or integration requirements. A fragment may require a caller, another snippet, or problem-specific state.

The baseline compile sweep ran on 203 `.cpp` files. With the contest preamble, 138 passed syntax checking with ordinary `int` and 132 passed with `#define int long long`. The sets overlap on 128 files. The inputs include notes stored as `.cpp` and fragments that intentionally depend on an enclosing program.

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
