# Flow — ACPC reference

All vertices are 0-based unless noted; use long long for capacities/costs.
These snippets assume the contest preamble (bits/stdc++.h, using namespace std, vi where needed).

| Problem | Template | Complexity |
|---|---|---|
| s-t max flow / min cut | Dinic.cpp | O(V²E) general, O(E sqrt(V)) unit networks |
| Dense max flow | PushRelabel.cpp | FIFO O(V³); fresh graph per solve |
| Bipartite cardinality matching | HopcroftKarp.cpp | O(E sqrt(V)), plus O(V) initialization |
| General cardinality matching | Blossom.cpp | O(V³) simple graphs |
| Rectangular assignment, all left matched | Hungarian.cpp | O(n²m), n <= m |
| Cost + capacity, optional or fixed flow | MCMF.cpp | O(VE + A(V+E)log(V+E)), A augmentations |
| Lower/upper capacity bounds | Lower Bound.cpp | 1 or 2 Dinic runs |
| Undirected global cut | global min cut.cpp | O(V³) |
| Directed global cut | hao_orlin.cpp | advanced; small-case tests passed, large-case performance not certified |
| All-pairs undirected cut values | GomoryHu.cpp | n-1 maxflows + O(n²); query O(n) or O(log n) with separate min-lifting |

## Quick contracts
- Dinic max_flow returns **additional** flow from the current residual state. Optional third argument is a flow limit. Min-cut helpers only certify a min cut after full max-flow.
- MCMF returns {flow,cost}. For exactly k units check flow == k. For optional profit use min_cost_profitable_flow and negate cost. No initial negative-cost residual cycles; detects reachable ones and throws, not a general minimum-cost circulation algorithm. All numeric intermediates must fit.
- LowerBoundFlow requires Dinic and a fresh instance for each solve. min_flow and max_flow optimize nonnegative s-t value; exact_flow(s,t,k) checks feasibility. add_supply is for feasible_circulation only, positive = required net outflow. Read edge_flow only after success. Min-cut helper only after max_flow.
- HopcroftKarp max_matching returns total current size, including on repeated calls. Call before cover/independent/swappable/path-cover helpers. DAG path cover requires the split graph of a DAG.
- Hungarian returns {LLONG_MAX,{}} if n>m; forbidden costs must be a sufficiently large finite penalty; check assignment_feasible afterward. Keep arithmetic within ll.
- Blossom is unweighted matching only. GomoryHu requires Dinic; use for repeated undirected cuts.
- For cut modeling, see Modeling.cpp (especially pair cost, all optimal cuts, and convex marginal costs). Use an INF larger than the total finite penalty, not a magic constant.

## Verification
A local compiled test of manually copied, whitespace/comment-condensed repository implementations passed:
- Dinic, MCMF, LowerBoundFlow, Stoer-Wagner: 5,000 seeds, 366,825 assertions.
- PushRelabel, HopcroftKarp, Hungarian: 5,000 seeds, 447,550 assertions.
- Hao-Orlin: 5,000 seeds, 10,000 assertions.
- First group ASan/UBSan: 1,000 seeds, 74,145 assertions, no diagnostics.
- New Blossom: 5,000 seeds, 26,765 assertions against subset DP.
- New Gomory-Hu: 2,000 seeds, 24,677 all-pairs cut comparisons against exhaustive cuts.

These are small-case differential tests, not maximum-size benchmarks. Repository checkout was unavailable in the test container; the combined repository harness below has not itself been compiled there. It includes the repository sources directly and reuses lib/graph/gen.cpp and brute.cpp.

From repository root:

```bash
g++ -std=c++17 -O2 "Stress Testing/flow_stress.cpp" -o /tmp/flow_stress
/tmp/flow_stress 1000 1
/tmp/flow_stress 1000 1 hao
g++ -std=c++17 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer "Stress Testing/flow_stress.cpp" -o /tmp/flow_san
/tmp/flow_san 100 1
```

The first failing seed and check are printed. Reproduce seed 42 with /tmp/flow_stress 1 42. Do not merge until the combined harness is run against the checkout.
