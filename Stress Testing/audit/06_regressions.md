# Graph Theory audit evidence

Baseline `481b989`. The graph folder selection table indexes the 55 C++ and note files and documents their paste contexts and contracts.

## Counterexamples

Each row gives an input or call sequence for the original source, followed by the expected behavior in the updated template. Minimal wrappers need the contest preamble.

| Template | Reproducer | Baseline observation and fix |
|---|---|---|
| `BFS/01 bfs.cpp` | Paste inside a function with `int n=1,start=0; vector<vector<pair<int,int>>> adj(n);` | `adj[v]` used an undeclared variable. The helper visits `adj[cur]`; with only vertex 0 it returns `{0}`. |
| `BFS/BFS.cpp` | Include with the preamble and call `bfs(g,0)` for one isolated vertex | Compilation required an unrelated global `n`. The updated helper sizes from `g`; the additional overload records parents. |
| `Bridges , Arc Points/tarjain.cpp` | Include with the preamble | Bridge-tree DFS destructured adjacency pairs into three names. It now uses pairs, skips incoming edge IDs, and clears component IDs between builds. |
| `Bridges , Arc Points/BCC.cpp` | `vector<vector<int>> g(1); ArticPoints b(1,g);` | `b.id[0] == -1`. Isolated vertices now map to singleton blocks. |
| `Bridges , Arc Points/BCC edges.cpp` | Edges `0-1, 1-2`; construct `Biconnected`, then call `build_tree()` again | Degree of cutpoint 1 changed from 2 to 4. Building now resets the forest and uses an incidence stamp for linear-time deduplication. |
| `Bridges , Arc Points/online_bridge.cpp`, `Topological Sort/topo dfs.cpp` | Include with the contest preamble | Relied on `YES`, `NO`, `NA` or an overload for printing a vector. Examples now print explicitly. |
| `Topological Sort/dp_dag.cpp` | `g={{},{2},{}}`, `src=0`, `topo={0,1,2}` | Forward pass returned `0,0,1`; expected `0,-1,-1`. The backward pass also shared the forward buffer. Use the two modes of `longest_dag_paths` with fresh state. |
| `MST/prim.cpp` | Two vertices joined by an edge of weight 2,100,000,000 | Returned 0 due to the fixed smaller sentinel. Discovery is now tracked independently, including when weight equals the integer maximum. |
| `MST/kruskal tree.cpp` | Build twice on two vertices joined by a weight-1 edge | Roots reported 2 then 1. Build now resets DSU and children. Iterative find avoids a linear recursive call chain. |
| `MST/Prime dense.cpp` | Zero input points; separately, points whose coordinate subtraction exceeds the active integer type | Initialization indexed an empty vector and the distance expression subtracted integers before conversion. The code now handles the empty graph and widens operands ahead of subtraction. |
| `SP/Bellman.cpp` | `any_neg_cycle(0,{})` | UBSan reported invalid pointer offset from `par[-1]`. Empty input now returns an empty witness. |
| `SegTree Graph.cpp` | `SegTreeGraph g(1);` then call `g.RangeToRange(1,1,1,1,0)` seven times | ASan reported heap-buffer-overflow; auxiliary range vertices now extend adjacency storage. Dijkstra also skips distances at or beyond the supported INF before adding. |
| `Flow/hao_orlin.cpp` | Two vertices with both directed arcs at capacity `LLONG_MAX` | Cut value was correct with an empty side. First-cut initialization now returns a proper witness. |
| Flow and shortest-path snippets declaring `using ll` | Include after the preamble, which defines `ll` as a macro | Alias declarations became invalid. They are guarded. Bellman and Hao–Orlin also skip reincluding standard headers under the integer macro. |
| `Forward Star.cpp` | Include in global scope with the contest preamble | A bare example loop was at global scope. It now appears as a paste example in a comment. |
| `simple graph.cpp` | Integer-macro build, degree sequence `{LLONG_MAX, LLONG_MAX}` | An impossible degree exceeded the vertex count, and summing before validating could overflow. The degree bound now precedes addition. |

## Reproduction

Run from repository root. Pass `1 <seed>` to reproduce an individual random case.

```bash
python3 'Stress Testing/audit/06_compile.py'
g++ -std=gnu++17 -O2 'Stress Testing/audit/06_graph.cpp' -o /tmp/acpc_graph
/tmp/acpc_graph 5000 1
g++ -std=gnu++17 -O2 -DWIDE_GRAPH_TEST 'Stress Testing/audit/06_graph.cpp' -o /tmp/acpc_graph_wide
/tmp/acpc_graph_wide 5000 1
clang++ -std=gnu++17 -O1 -g -DWIDE_GRAPH_TEST -fsanitize=address,undefined \
  -fno-sanitize-recover=all -fno-omit-frame-pointer 'Stress Testing/audit/06_graph.cpp' -o /tmp/acpc_graph_san
ASAN_OPTIONS=detect_leaks=0 /tmp/acpc_graph_san 5000 1
```

The GNU C++17 paste-context check passed all 104 compilations, covering 52 compilable snippets in both integer modes. Three prose-only files were excluded.

The optimized native and widened harnesses and the widened ASan/UBSan harness each passed 5,000 seeds and 3,837,059 assertions. LeakSanitizer was disabled under ptrace. These runs include deterministic 200,000-vertex Euler and Kruskal-reconstruction chains. The harness uses the in-repository graph generator, deletion-based bridges and articulation points, reachability, exhaustive spanning trees, truth assignments, and Euler trail search. It uses small enumerators for short cycles, DAG longest paths and bounded walks and an explicit expanded graph for range-edge shortest paths.

The harness exercises BFS (including parents), 0–1 BFS, Dijkstra, Bellman–Ford and Floyd, Euler trail validation and reconstruction, SCC and condensation, offline and online bridge detection, vertex blocks, 2-ECCs, basic 2-SAT, Kahn order, DAG paths, DSU updates and rollback, offline dynamic connectivity, Prim, Kruskal and reconstruction, degree realizability, short-cycle counting, and range graphs. In signed graphs it verifies negative-cycle existence, affected vertices, path and cycle witnesses, and distances under an edge limit. Dynamic connectivity runs the actual input/output entry point and compares each query against a fresh component count. Optional 2-SAT cardinality helpers, lower-bound supply flows, recursive DFS utilities, functional graphs, dense Prim performance and flow scalability still warrant targeted tests.
