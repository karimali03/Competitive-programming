# General Ideas

| Situation | Choose | Time and storage | Contract |
| --- | --- | --- | --- |
| Moving points follow fixed slopes or distances use Manhattan geometry | [Diagonal transforms](diagonal.md) | O(1) per transform, O(n log n) to sort events, O(n) space | Check parity and time windows. Widen sums and differences. |
| Partition a sequence or strict 2D dominance order into the fewest chains | [Chain partition](<chain partition.cpp>) · [Dilworth](dilworth.md) | O(n log n) time, O(n) space | Returns zero-based input indices. Strict by default. Pass `false` to allow ties. |
| Cover a DAG by reachability chains or direct-edge paths | [Dilworth](dilworth.md) · [Hopcroft–Karp](<../06- Graph Theory/Flow/HopcroftKarp.cpp>) | O((n+c)√n) time and O(n+c) space for matching on a split graph with c candidate edges. Reachability preprocessing costs extra. | Use comparable pairs for chains and direct arcs for vertex-disjoint paths. |
| Minimize total one-sided adjustments along a dependency chain | [Directional adjustment](<directional adjustment.cpp>) · [Proof](<min cost.md>) | O(n) time and space | Pass a `DirectionalAdjustment` output for the optimum sequence and widened cost. The functions return false when infeasible in signed 64 bits. Empty input gives cost zero. |

Use chains when pairs in the same group need to stay comparable. Look for an antichain to prove a lower bound. If the problem asks for the minimum capacity that makes adjustments possible, separate the budget from the construction and prove monotonic feasibility before binary searching.

The two callable templates use the contest preamble, accept repeated calls, and have no global state. The modeling notes received static review. [Verification and counterexamples](<../../Stress Testing/audit/12-verification.md>)
