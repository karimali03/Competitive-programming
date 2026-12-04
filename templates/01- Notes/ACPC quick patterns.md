# ACPC quick patterns

Use these triggers to choose a candidate algorithm, then prove the property it depends on.

| Pattern | Trigger | Cost / invariant |
|---|---|---|
| Binary lifting | kth ancestor, static path aggregate, jump while predicate holds | O(n log n) build, O(log n) query; root self-parent |
| HLD | path updates/queries, noncommutative path | O(n) decomposition and O(log² n) per operation with a segment tree. Reverse upward segments. |
| [Centroid decomposition](<../11- Trees/Centroid/README.md>) | count paths by length or weight, dynamic nearest marked node, radius updates | O(log n) centroid levels. Process paths crossing the centroid, then recurse into its components. |
| Centroid pair counting | count distance pairs | query previous child subtrees before inserting current subtree, or count all minus each child |
| Virtual tree | many queries on small subsets of vertices | sort by DFS order, add LCAs of consecutive nodes, connect by ancestor stack; O(k log k + k log n) |
| Rollback DSU | offline add/remove connectivity | edge lifetime intervals on time segment tree; snapshot then rollback; no path compression |
| Greedy dominance | choose among alternatives | compare remaining freedom, prove exchange or adjacent swap |
| Greedy with regret | maximize tasks under deadlines | sort deadline, push duration, remove longest when infeasible |
| Sweep + heap | intervals/resources unlock over time | insert eligible choices, discard expired ones |
| Binary search + greedy | minimize worst value / maximize feasible threshold | prove monotone feasibility, identify forced choices |
| XOR basis | reachable subset XOR / maximum XOR | reduce highest bit; distinct values 2^rank |
| Matching | choose distinct compatible objects | Bipartite matching when compatibility crosses two sets. Obtain a minimum vertex cover by alternating reachability after maximum matching. |
| Min cut | choose cheapest separation / incompatible choices | model penalties as capacities; cut reachable residual side |
| KMP automaton | DP over strings containing/avoiding patterns | state = longest prefix matched |
| SOS DP | aggregate all submasks | O(B 2^B); choose subset vs superset direction |
| Rerooting | answer for every possible root | move root across edge; subtract old contribution, add new |
| Inclusion-exclusion | avoid union of bad properties | alternate signs; verify overcount |
| Prefix sums | count subarrays by sum / XOR | transform interval to pair of prefixes |
| Constructive invariants | construct a sequence satisfying global constraints | Derive necessary conditions from small witnesses. Build a sequence from those conditions and prove sufficiency by checking every constraint. |
| Answer witness | optimize over many possible constructions | Keep the decision that led to each reachable state. Follow those decisions to reconstruct, then verify cost and feasibility on small cases. |

## Contest checklist
- Indexing: graph labels vs flattened positions; inclusive vs half-open.
- Identity: assignment zero is not a no-op; min/max identities must match domain.
- Numeric range: derive maximum sum, product, capacity and distance; use 64-bit or __int128 where needed.
- Graphs: parallel edges, self loops, disconnected vertices, negative weights.
- Strings: empty pattern, repeated characters, separator collisions, alphabet assumptions.
- Trees: n=1, path, star, nonzero root, u=v, reverse paths; recursive stack depth.
- Run small brute tests with fixed seeds before trusting a modified snippet.

## Paste-time contracts

- Dijkstra returns `vector<long long>`. Use `auto` or the explicit return type.
- Binary-lifting ancestor queries in the audited LCA template saturate at the root. Euler-tour LCA offers directed `add_edge` and `add_undirected`.
- Fenwick indices are strictly 1-based.

See the [audit report](../../ACPC-AUDIT.md) for verification evidence and remaining limits.
