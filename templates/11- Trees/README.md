# Trees

Choose one snippet for each role. Several alternatives reuse names such as `LCA`, `HLD`, `N`, and `init`. Unless specified, vertices are 0-based and edges go into both adjacency lists of a connected tree. Here `n` is the number of vertices and `N` is a fixed capacity.

| Need | Template | Build, queries, and space | Contracts |
|---|---|---|---|
| Static LCA and jumps | [Binary lifting](<LCA/LCA.cpp>) | O(n log n) build and space, O(log n) per query | Root parents itself. `get_kth` saturates at the root. `kth_on_path` is 0-based from the first endpoint and returns -1 outside the path. `rerooted_lca` reuses the same table. |
| Many static LCA queries | [Euler tour + RMQ](<LCA/LCA O(1).cpp>) | O(n log n) build and space, O(1) per query | `add_edge` registers parent → child. For undirected input use `add_undirected`. Query the minimum depth between first occurrences. Rebuild an undirected tree from any root. |
| Static path weight aggregate | [Weighted edge lifting](<LCA/LCA edge weight.cpp>) | O(n log n) build and space, O(log n) per query | Default labels and root are 1-based. The root carries the identity. Use an associative, commutative merge and identity. An empty edge path returns the identity. |
| Fixed-capacity path sums | [Global weighted lifting](<LCA/lca weight.cpp>) | O(n log N) reset/build, O(log N) per query, O(N log N) space | `init(n)` clears the active graph. Rebuild for a different root with the same edges. Uses 64-bit sums and handles signed weights. `find_node` takes the LCA and returns -1 for an invalid position. |
| Directional path equality or palindrome | [Lifting hash](<LCA/lca string.cpp>) | O(MAXN + log M) once for powers, O(n log N) reset/build, O(log N) per query, O(MAXN + N log N) space | Set `ch[u]` in [0,M) after reset. Includes both endpoint labels, with the first vertex at degree 0. Compare hashes of equal-length paths. Equality and `is_palindrome` are probabilistic. |
| Dynamic vertex path queries or updates | [Vertex HLD](<HLD.cpp>) | O(n) build/space, O(log n) path intervals, O(log² n) per path operation with a segment tree | Inclusive vertex intervals. `subtree(u)` gives one inclusive interval in O(1). `lca` takes O(log n). |
| Dynamic edge path queries or updates | [Edge HLD](<hld edge.cpp>) | O(n) build/space, O(log n) path intervals, O(log² n) per path operation with a segment tree | Store edge ID once at its deeper endpoint. `mp[id]` locates it in `val`. IDs are distinct in [0,n). Exclude the LCA position. Equal endpoints give zero intervals. |
| Connected subsets containing each vertex | [Rerooting products](<dp reroot.cpp>) | O(n) time/space, O(1) to read one answer | Modulus is positive and may be composite or 1. Each side contributes one empty choice plus its connected subsets. Prefix/suffix products exclude the outgoing side. |
| Distance sum from each vertex | [Weighted distance rerooting](<sum subtree.cpp>) | O(n) reset/build, O(1) per query, O(N) space | Set `n`, call `init()`, then add edges and call `build_subtree_distances(root)`. `dp1[u]` sums to descendants and `dp2[u]` to vertices outside that subtree. Their sum is the answer. All intermediate sums fit 64 bits. |
| Best root-connected selection for each size | [Tree knapsack](<merge subtrees.cpp>) | O(nk) build, O(1) per answer, O(n) space for one run | At most `k` vertices, with result indices equal to exact size. The empty choice scores 0. A nonempty choice contains the root. The parent side draws zero vertices or a child solution containing that child. |
| All subtree color-frequency answers | [DSU on tree](<sack.cpp>) | O(n log n) build, O(1) to read an answer, O(N) storage | Uses a global scratch bag. `build_sack(root)` starts and ends with an empty bag. Colors are scores in [0,N), including zero. Result is the sum of all colors tied for maximum frequency. |
| Process many queries with sparse marked sets | [Virtual tree](<Virtual Tree.cpp>) | O(k log k + k · LCA) time and O(k) space for k marks, after DFS order and LCA preprocessing | Supply DFS subtree intervals [in[u],out[u]) and LCA under the same root. Returns original vertex IDs and ancestor-to-descendant arcs. Repeated marks and empty sets are allowed. |
| Pair counting by path length, nearest marks, radius painting, or palindrome permutations | [Centroid decomposition](Centroid/README.md) | O(n log n) for the decomposition. The guide gives each variant's time and space. | Combine summaries at the first centroid that separates the endpoints. Store centroid distances for online queries. |

## Patterns to recognize

- **Turn ancestor tests into intervals.** A subtree is contiguous in DFS order. Use a Fenwick tree for point update plus subtree sum. Use HLD only when queries also cross chains.
- **Keep the direction of paths.** For string concatenation or matrix products, HLD's `query_directed(u,v)` splits the path into two lists. Consume the first list in order with each interval read right-to-left. Consume the second list in reverse segment order with each interval read left-to-right. Store both directions in segment-tree nodes.
- **Move a root across one edge.** A child-side subtree of size `s` moves one edge closer to the child root. The other `n-s` vertices move one edge farther. For edge weight `w`, the total changes by `(n-2*s)*w`. Products of choices use prefix/suffix exclusion when division may fail.
- **Keep only the state the parent needs.** In a knapsack merge, the size measures resource use. A separate boundary state can remember whether the parent edge remains usable. The size-only routine reaches O(nk) by bounding the loops to the represented subtree sizes. One way to count merge pairs is with `F(s) = sum_{i=0}^{s-1} min(i,k)`. A merge of groups of sizes `s,t` checks at most `F(s+t)-F(s)-F(t)` pairs with positive taken sizes.
- **Compress sparse marks.** Consecutive marked vertices in DFS order expose all branching LCAs. For nearest-marked or pair-distance DP, put the original depth difference on each virtual-tree edge. Shortest paths in the compressed tree then retain the original distances between marks.
- **Charge light-child work.** In sack, re-adding the smaller children costs O(n log n) because a vertex crosses O(log n) light edges. This is useful when subtree answers need an unusual frequency statistic with cheap add and remove.

An HLD preprocessor can supply the virtual-tree intervals directly.

```cpp
vi out(n);
for (int u = 0; u < n; ++u) out[u] = hld.in[u] + hld.sz[u];
auto [vertices, arcs] = virtual_tree(marks, hld.in, out,
    [&](int u, int v) { return hld.lca(u, v); });
```

## Verification and limits

The [tree stress suite](../../Stress%20Testing/audit/11-trees.cpp) includes all 11 original template paths and the virtual-tree addition. It uses the actual contest preamble and the repository's tree generators and brute-force parent, path, distance, and subtree routines. Additional references enumerate connected vertex subsets, evaluate path polynomials explicitly, count subtree color frequencies, and compute virtual-tree closure and parent arcs independently.

```bash
bash 'Stress Testing/audit/11-run.sh' 4000 1
bash 'Stress Testing/audit/11-reproduce.sh'
```

All 12 sources passed GNU C++17 syntax checks with both integer modes. The suite exercises rerooting and repeated builds, singletons, relabelled paths and stars, negative values and weights, composite moduli, 64-bit path sums, path witness order, 200,005-node weighted LCA and monochromatic sack cases, a 100,005-node hash chain, and a 200,000-node rerooting star with modulus `LLONG_MAX`. Recursive variants such as HLD, Euler-tour RMQ, the class-based lifting templates, and subtree DPs still need adequate process stack on deep trees.

Seeds 1–4,000 and the fixed cases passed 3,678,534 checks in each of four runs. Two used optimized GNU C++17 and two used Clang ASan/UBSan. Each compiler ran with both ordinary and widened integers. The sanitizer runs disabled LeakSanitizer in the ptrace workspace.

### Reproduced on `481b989`

| Case | Old result | Fixed result |
|---|---|---|
| Chain 0…131073, lift vertex 131073 by 131072 | Returned 131073 | Returns 1 |
| Two edges of 1,500,000,000, weighted LCA chain and weighted rerooting star | Both overflowed native `int` | Each yields 3,000,000,000 for the checked sum |
| Initial powers for base 41 | Native `int` overflowed before the modulo at power 6 | Power 6 is 750,104,205 |
| Add colors 0 and 1, then remove 1 | Reported maximum frequency 0 | Frequency remains 1 |
| 200,005-node monochromatic star | Bucket 200,005 exceeded the array | Root answer is 1 |
| Single-vertex reroot case modulo 1 | No output | Prints 0 |
| Two adjacent vertices with values -5 and 2, selecting both using the old sketch's documented initialization | Kept the impossible sentinel | Returns -3 |

The global weighted LCA now returns a `long long` sum from `get_dist` with ordinary `int` as well. The old tree-knapsack paste fragment is a callable root-connected example. The unused empty `merge` placeholder in the hash snippet was removed. The legacy low-level sack functions remain available. If using `sack(root,-1,1)` directly, remove its retained subtree before rebuilding.
