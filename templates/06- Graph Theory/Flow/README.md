# Flow — ACPC reference

All vertices are 0-based unless noted; use long long for capacities/costs.
These snippets assume the contest preamble (bits/stdc++.h, using namespace std, vi where needed).

| Problem | Template | Complexity |
|---|---|---|
| s-t max flow / min cut | Dinic.cpp | O(V²(E+1)) general, O((V+E) sqrt(V)) unit networks |
| Dense max flow | PushRelabel.cpp | FIFO O(V³ + VE). Use a fresh graph per solve. |
| Bipartite cardinality matching | HopcroftKarp.cpp | O((V+E) sqrt(V)). Each phase scans the left vertices. |
| General cardinality matching | Blossom.cpp | O(V³) simple graphs |
| Rectangular assignment, all left matched | Hungarian.cpp | O(n²m), n <= m |
| Cost + capacity, optional or fixed flow | MCMF.cpp | O(VE + (A+1)(V+E)log(V+E)), A augmentations |
| Lower/upper capacity bounds | Lower Bound.cpp | 1 or 2 Dinic runs |
| Undirected global cut | global min cut.cpp | O(V³), with a `vector<vector<long long>>` capacity matrix |
| Directed global cut | hao_orlin.cpp | advanced; small-case tests passed, large-case performance not certified |
| All-pairs undirected cut values | GomoryHu.cpp | n-1 maxflows + O(n²); query O(n) or O(log n) with separate min-lifting |

## Quick contracts
- Dinic max_flow returns **additional** flow from the current residual state. Optional third argument is a flow limit. Min-cut helpers only certify a min cut after full max-flow.
- MCMF returns {flow,cost}. For exactly k units check flow == k. For optional profit use min_cost_profitable_flow and negate cost. No initial negative-cost residual cycles; detects reachable ones and throws, not a general minimum-cost circulation algorithm. All numeric intermediates must fit.
- LowerBoundFlow requires Dinic and a fresh instance for each solve. min_flow and max_flow optimize nonnegative s-t value; exact_flow(s,t,k) checks feasibility. add_supply is for feasible_circulation only, positive = required net outflow. Read edge_flow only after success. Min-cut helper only after max_flow.
- The lower-bound solver needs representable per-vertex balance updates and total positive balance. The default bounds for maximum and profitable flow support values through `LLONG_MAX`. Keep min-cost distances strictly inside their documented distance sentinel, and keep cost arithmetic representable.
- HopcroftKarp max_matching returns total current size, including on repeated calls. Call before cover/independent/swappable/path-cover helpers. DAG path cover requires the split graph of a DAG.
- Hungarian returns {LLONG_MAX,{}} if n>m; forbidden costs must be a sufficiently large finite penalty; check assignment_feasible afterward. Keep arithmetic within ll.
- Blossom is unweighted matching only. GomoryHu requires Dinic; use for repeated undirected cuts.
- For cut modeling, see Modeling.cpp (especially pair cost, all optimal cuts, and convex marginal costs). Use an INF larger than the total finite penalty, not a magic constant.

## Verification

The combined repository harness includes the actual templates and independent references in `Stress Testing/lib/graph`. It checks small-case matching, cost and capacity constraints, min-cut sides, and witnesses such as edge membership, disjointness, and conservation.

From the repository root:

```bash
g++ -std=gnu++17 -O2 'Stress Testing/flow_stress.cpp' -o /tmp/flow_stress
/tmp/flow_stress 5000 1
/tmp/flow_stress 5000 1 hao
clang++ -std=gnu++17 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer \
  -fno-sanitize-recover=all 'Stress Testing/flow_stress.cpp' -o /tmp/flow_san
ASAN_OPTIONS=detect_leaks=0 /tmp/flow_san 5000 1
ASAN_OPTIONS=detect_leaks=0 /tmp/flow_san 5000 1 hao
```

Both optimized and sanitized runs passed 5,000 seeds and 831,888 assertions in normal mode, and 5,000 seeds and 841,888 assertions with Hao–Orlin enabled. LeakSanitizer was disabled because of the workspace's ptrace restriction. These are differential checks on small graphs. Large-instance flow performance remains unverified.

The first failing seed and check are printed. Reproduce seed 42 with `/tmp/flow_stress 1 42` or add `hao` for the directed-cut variant.

The [wide-flow regressions](<../../../Stress Testing/audit/06-wide-flow.cpp>) exercise `LLONG_MAX` flow values and wide intermediate cut and path sums. All three modes passed under GNU C++17 in both integer modes and under Clang ASan/UBSan with the widened preamble.
