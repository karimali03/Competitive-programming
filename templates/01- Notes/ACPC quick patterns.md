# ACPC quick patterns

Use these as recognition triggers, not as substitutes for proofs.

| Pattern | Trigger | Cost / invariant |
|---|---|---|
| Binary lifting | kth ancestor, static path aggregate, jump while predicate holds | O(n log n) build, O(log n) query; root self-parent |
| HLD | path updates/queries, noncommutative path | O(log² n) with segment tree; reverse upward segments |
| Centroid decomposition | count paths by length / distance, dynamic nearest marked node | O(log n) centroid levels; process paths crossing centroid, recurse into components |
| Centroid pair counting | count distance pairs | query previous child subtrees before inserting current subtree, or count all minus each child |
| Virtual tree | many queries on small subsets of vertices | sort by DFS order, add LCAs of consecutive nodes, connect by ancestor stack; O(k log k + k log n) |
| Rollback DSU | offline add/remove connectivity | edge lifetime intervals on time segment tree; snapshot then rollback; no path compression |
| Greedy dominance | choose among alternatives | compare remaining freedom, prove exchange or adjacent swap |
| Greedy with regret | maximize tasks under deadlines | sort deadline, push duration, remove longest when infeasible |
| Sweep + heap | intervals/resources unlock over time | insert eligible choices, discard expired ones |
| Binary search + greedy | minimize worst value / maximize feasible threshold | prove monotone feasibility, identify forced choices |
| XOR basis | reachable subset XOR / maximum XOR | reduce highest bit; distinct values 2^rank |
| Matching | choose distinct compatible objects | bipartite matching; minimum vertex cover via alternating reachability |
| Min cut | choose cheapest separation / incompatible choices | model penalties as capacities; cut reachable residual side |
| KMP automaton | DP over strings containing/avoiding patterns | state = longest prefix matched |
| SOS DP | aggregate all submasks | O(B 2^B); choose subset vs superset direction |
| Rerooting | answer for every possible root | move root across edge; subtract old contribution, add new |
| Inclusion-exclusion | avoid union of bad properties | alternate signs; verify overcount |
| Prefix sums | count subarrays by sum / XOR | transform interval to pair of prefixes |

## Contest checklist
- Indexing: graph labels vs flattened positions; inclusive vs half-open.
- Identity: assignment zero is not a no-op; min/max identities must match domain.
- Numeric range: derive maximum sum, product, capacity and distance; use 64-bit or __int128 where needed.
- Graphs: parallel edges, self loops, disconnected vertices, negative weights.
- Strings: empty pattern, repeated characters, separator collisions, alphabet assumptions.
- Trees: n=1, path, star, nonzero root, u=v, reverse paths; recursive stack depth.
- Run small brute tests with fixed seeds before trusting a modified snippet.

## Audit status
This branch is a targeted static review of 20 existing snippets, not a certification of every template. Earlier LCA/HLD differential tests cover the root fixes and directed edge query; newly added helpers and other edits still need compilation and stress tests against repository versions. Dijkstra now returns vector<long long>; use auto or adapt explicit vector<int> callers. Ancestor queries saturate at the root. Euler-tour LCA retains directed add_edge and adds add_undirected. Fenwick indices are strictly 1-based.
