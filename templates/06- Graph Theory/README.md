# Graph Theory

Vertices are 0-based unless the row says otherwise. Complexities use (V) vertices and (E) input edges. Choose one snippet per task or put snippets in separate namespaces when generic names such as `edge`, `dsu`, and `INF` collide. For executable examples, copy the algorithm and keep a single `main`. Load standard headers before `#define int long long`.

## Traversal and shortest paths

| Need | Template | Time / extra space and contract |
|---|---|---|
| Fewest edges and a path | `BFS/BFS.cpp` | O(V+E) / O(V). Input outgoing adjacency. `bfs(g,s,parent)` resets parents, returns -1 for unreachable, and enables `bfs_path(parent,s,t)`. |
| Binary transition costs | `BFS/01 bfs.cpp` | O(V+E) / O(V+E). Weights must be 0 or 1. First deque pop finalizes a vertex. Unreachable is -1. |
| Shortest cycle or parity-constrained walk | `BFS/BFS Ideas.cpp` | O(V(V+E)) / O(V) for directed girth, including self-loops. O(V+E) time/space for even-length shortest walk via two states per vertex. Both return -1 on failure. |
| Tree diameter | `BFS/get diameter.cpp` | O(V) time/space. Two BFS runs on a connected unweighted tree. Paste with adjacency `vector<vector<pair<int,int>>> adj`; the second field is ignored. |
| Ancestor checks | `DFS/is_ansestor.cpp` | O(V) build, O(1) query, O(V) stack and active arrays. Supply compile-time `N`, reset timer, and DFS a tree. Predicate includes a vertex itself. |
| Connected contiguous section of a tree walk | `DFS/edge walk.cpp` | O(V) time/space. Paste into a solve function. Reads 1-based edges and emits an internal 0-based walk that traverses each tree edge twice. |
| Analyze DFS edges | `DFS/Edge Classifications.cpp` | O(V+E) time and O(V) timestamps, colors and recursion stack. Size/reset arrays before DFS; a directed edge to a gray vertex (including itself) closes a cycle. |
| Traverse each edge exactly once | `DFS/Euler.cpp` | O(V+E) time/space. `euler_trail(n,edges,directed)` checks degrees and edge coverage and returns `{vertices,edge_ids}`. Parallel arcs and loops use distinct edge IDs. Legacy recursive `dfs` consumes adjacency and requires manual validity checks. |
| Nonnegative weighted distances | `SP/Dijkstra.cpp` | O((V+E) log(V+E)) / O(V+E). Returns `vector<long long>`. Finite distances must be less than `INF`. |
| Negative weights, cycle witnesses, or a hop limit | `SP/Bellman.cpp` | O(V+VE), O(V) auxiliary space for basic runs, O(V+E) for affected-vertex propagation. Bounded version O(K(V+E)) via previous-layer distances. Prefix distances must be below `INF` and all additions fit long long. `bellman_neg_inf` uses `-INF` for cycle-affected vertices. |
| All-pairs shortest paths | `SP/flyod.cpp` | O(V³) build, O(V²) space, O(1) distance, O(V) negative-cycle check/path. Weights and finite shortest-path subdistances must lie strictly within the sentinels. Add all edges before `run()`, call `mark_neg_inf()` last if needed. |
| Range of arcs with identical cost | `SegTree Graph.cpp` | O(V) initial graph; O(log V) edges/insertion, one extra vertex per range-to-range arc. O((V'+E') log(V'+E')) shortest-path run and O(V'+E') space for the expanded graph. Original vertices and closed range endpoints are **1-based**. |
| Forward-star storage | `Forward Star.cpp` | O(V) reset, O(1) edge insertion, O(outdegree) traversal. Fixed arrays O(N+M); check capacity, count two arcs per undirected edge, call `init` before inserting. |

## Connectivity, cycles, and ordering

| Need | Template | Time / extra space and contract |
|---|---|---|
| Directed strongly connected components | `Bridges , Arc Points/scc.cpp` | O(V+E) time/space. Initialize globals, DFS every unvisited vertex, then optionally call `condensation(n)` for unique DAG arcs. IDs are contiguous, sink first. |
| Bridge IDs or articulation vertices | `Bridges , Arc Points/tarjain.cpp` | O(V+E) time/space. Undirected edge IDs in 0..E-1; add both incidences and skip the parent edge. `bridge_tree` fills representative IDs after bridge detection. |
| Components robust to one edge deletion | `Bridges , Arc Points/2ECC.cpp`, `2ECC edges.cpp` | O(V+E) time/space. First version indexes the bridge forest by representative vertices; edge-list version returns compact component IDs and preserves internal edge IDs. |
| Blocks robust to one vertex deletion | `Bridges , Arc Points/BCC.cpp`, `BCC edges.cpp` | O(V+E) time/space. Use loopless undirected graphs. Edge-list version partitions edge IDs; vertex-list version supports a singleton block for an isolated vertex. Original non-cutpoint nodes can leave unused slots in the returned block forest. |
| Bridges under insertions | `Bridges , Arc Points/online_bridge.cpp` | O(V) init/space. Re-rooting costs O(V log V) total across component merges. Simplified 2-ECC compression has a conservative O((V+E) log(V+1)) total bound. `add_edge` updates global `bridges`; `find_2ecc(u)==find_2ecc(v)` tests a common 2-ECC. |
| Binary choices with implications | `Bridges , Arc Points/2SAT.cpp` | O(V+C) solve/space, including auxiliary variables and clauses; O(1) per clause. Literal `(x,true)` means negated. `AT_MOST_ONE_TRUE` takes O(k) additional variables/clauses. Read `assignment` only after success. |
| Recognize bridge versus block versus SCC | `Bridges , Arc Points/connectivity.cpp` | Modeling notes. For directed weak connectivity, ignore arc directions. |
| Bipartition | `Cycles/bipartie.cpp` | O(V+E) time, O(V) active stack/arrays. Needs `Forward Star.cpp`. Reset `vis,l,r,vld`, and visit every component. |
| Find a directed cycle | `Cycles/find_cycle.cpp` | O(V+E) / O(V). Fill outgoing adjacency and call `find_cycle()`. Prints a witness or `Acyclic`; vertex repeats at the end. |
| Successor orbit enters a cycle | `Cycles/cycle.cpp` | O(number of states) total time/active space over calls. Supply `N`, reset using `init`, and use successor -1 as the sink. `dfs(u)` includes vertices that lead into cycles. |
| Count triangles and 4-cycles | `Cycles/3,4 Cycles.cpp` | O(V+E√E) time, O(V+E) space. Simple undirected graph, **1-based**. Clear adjacency between cases and recompute degrees. Degree orientation limits outgoing adjacency. |
| Topological order | `Topological Sort/topo bfs.cpp`, `topo dfs.cpp` | O(V+E) time and O(V) space. Kahn returns an empty vector on cyclic or empty input. DFS example reads and prints **1-based** IDs and reports `IMPOSSIBLE`. |
| Longest path in DAG | `Topological Sort/dp_dag.cpp` | After topological sort, O(V+E) / O(V). `longest_dag_paths` returns lengths from one endpoint, or to it in reverse order. Unreachable vertices stay -1. |
| Realizable degree sequence | `simple graph.cpp` | O(V log V) / O(V). Erdős–Gallai with descending sort and a monotone cutoff. Returns a boolean for a simple undirected graph. |

## DSU, spanning trees, and matching

| Need | Template | Time / extra space and contract |
|---|---|---|
| Merge and query ordinary components | `DSU/DSU.cpp` | O(V) init/space, amortized O(α(V)) operations. `merge` returns whether two distinct components merged. |
| Distance in the union tree | `DSU/DSU with len.cpp` | O(V) init/space, amortized O(α(V)) operations. Supports labels 0 through n. `len[x]` after `find(x)` is the accumulated distance in the chosen **union tree**. |
| Set additions preserving old vertex values | `DSU/Lazy DSU.cpp` | O(V) init/space. Worst-case O(V) for a lookup, addition or merge due to a potentially deep virtual-node chain. Compression transfers pending additions from crossed ancestors. |
| Relative values or parity | `DSU/Weighted DSU.cpp`, `DSU Parity.cpp` | O(V) init/space, amortized O(α(V)) operations. Merge enforces `value[x]-value[y]=w` or `parity[x]^parity[y]=w`, returning false on contradiction. |
| Undo connectivity or constraints | `DSU/DSU rollback.cpp`, `Weighted rollback DSU.cpp`, `Parity Rollback.cpp` | O(V) init, O(log V) lookup/merge, O(1) snapshot and undo per recorded operation. Space O(V+history). Save a current ancestor snapshot, and avoid path compression. |
| Insert/remove undirected edges offline | `DSU/Dynamic Connectivity offline.cpp` | O(Q log(Q+1) log(V+1)+V) time, O(Q log(Q+1)+V) space. Input **1-based**, edge insert/delete events must alternate per pair. Run DFS once: its leaf entries store answers afterward. |
| Sparse minimum spanning forest or tree | `MST/kruskal.cpp` | O(V+E log(E+1)) time, O(V) auxiliary space. Sorts the input in place. Use a distinct output vector to get chosen edges; it contains V-1 edges iff a nonempty graph is connected. |
| Sparse MST from an adjacency list | `MST/prim.cpp` | O(V+E log(E+1)) time, O(V+E) space. Result covers the source component. Total weight must fit `int` under your preamble. |
| Implicit dense MST | `MST/Prime dense.cpp` | O(V²) time, O(V) storage. Euclidean complete graph example. Provide a distance function for the problem. |
| Many minimax path / threshold queries | `MST/kruskal tree.cpp` | O(V+E log(E+1)) construction time, O(V) extra space. `build` returns the last-created root; `roots()` lists all forest roots in O(V). For distinct connected endpoints, LCA weight is the bottleneck; preprocess a separate LCA table for O(log V) queries. |
| Matching, assignment, capacity, or cuts | [Flow reference](Flow/README.md) | Lists flow templates, complexity, scope, and run commands. |

## Modeling patterns

- **Choose the state before the shortest-path algorithm.** When the future depends on parity, remaining coupons, or last direction, promote that quantity to a vertex dimension. Reverse edges for “distance to any target.” Add all sources with distance zero for nearest-source BFS.
- **Separate edge failure from vertex failure.** Compress 2-ECCs for bridge removal queries. Build the block-cut forest for vertex separators. In either forest, path queries reduce to LCA or subtree tests.
- **Use SCCs before DAG DP.** If a path can circulate inside a component, solve or summarize that component before combining along the condensation. Tarjan IDs in this library decrease along arcs.
- **Choose a representation for constraints.** “Equal/different” relations fit parity DSU; implications between independent binary choices fit 2-SAT. At-most-one is expressible with pairwise conflicts or a linear number of auxiliary variables. At-least-one over three arbitrary choices generally needs a different formulation.
- **Turn a graph threshold into a merge history.** Sort edges by weight and union monotonically. For fixed offline thresholds, sweep queries with the edges. For arbitrary repeated thresholds and pair bottlenecks, use a Kruskal forest.
- **Turn deletions into intervals.** Store each edge's active interval in a segment tree over time. Keep a rollback snapshot when entering each node. If the input only deletes edges, reverse time and use ordinary DSU.
- **Make witnesses use original IDs.** Preserve original edge IDs for Euler trails, parallel-edge-sensitive bridge algorithms, and flow. If two distance labels agree on a shortest path, the corresponding original edge must still exist and have the stated cost.

## Verification

`Stress Testing/audit/06_compile.py` checks each compilable snippet in its paste context with the contest preamble, with and without the integer macro. `Stress Testing/audit/06_graph.cpp` includes actual repository sources and reuses `Stress Testing/lib/graph`. Its assertions distinguish distances from path, cut, matching-independent assignment, spanning tree and Euler witnesses. See [counterexamples and execution record](../../Stress%20Testing/audit/06_regressions.md) and the [flow verification record](Flow/README.md).

Recursive DFS, Tarjan, and virtual-node DSU snippets may hit the process stack limit on deep inputs. Review the declared capacities before using forward-star or global-array variants.
