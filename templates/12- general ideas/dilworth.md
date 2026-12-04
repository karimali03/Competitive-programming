# Dilworth’s theorem

In a finite partially ordered set, the minimum number of chains in a partition equals the maximum size of an antichain. Use a chain partition as an achievable upper bound and an antichain of the same size as an optimality witness.

## Sequence

Order indices by `i < j` and `a[i] < a[j]`. Chains are strictly increasing subsequences. Antichains, in index order, are nonincreasing subsequences. On a permutation, the minimum number of increasing subsequences equals the length of the longest strictly decreasing subsequence, and the symmetric statement holds for a decreasing partition. With duplicates, choose strict or weak inequalities before choosing a binary-search bound.

[`chain_partition`](<chain partition.cpp>) returns the index lists in O(n log n) time. Attach the new value to the largest compatible tail. If an extension used a smaller tail, swap the two chains' future suffixes. The smaller tail can accept anything the larger tail could accept, so the swap preserves feasibility and the chain count. If no tail is compatible, the next value must start a new chain in that extension.

## DAG

For the reachability order, add a bipartite edge from the left copy of `u` to the right copy of `v` whenever a **nonempty directed path** goes from `u` to `v`. A maximum matching of size `m` gives `n-m` chains. Its matched pairs are the successor links. With `c` comparable ordered pairs, Hopcroft–Karp uses O((n+c)√n) time and O(n+c) space after constructing reachability. Depth-first search from each vertex costs O(n(n+e)) time. Original vertices can be covered by a partition into chains even when the underlying paths connecting chain links overlap.

For a vertex-disjoint path cover using actual DAG edges, use the direct-edge split graph. This also gives `n-m` with its own matching size, and the width of the reachability order can be smaller. In the graph `a→c, b→c, c→d, c→e`, the largest reachability antichain has size 2. A direct-edge matching has size 2 and thus needs 3 vertex-disjoint paths. Two reachability chains can cover all five vertices, for example `a,c,d` and `b,e`. Realizing the second chain's link uses `c` again. [Hopcroft–Karp](<../06- Graph Theory/Flow/HopcroftKarp.cpp>)

For an antichain witness, use König’s theorem on the reachability split graph. Compute a minimum bipartite vertex cover after matching. Keep each original vertex whose two copies both lie outside that cover. Any comparable pair would leave a split edge uncovered. The selected vertices number at least `n-m`, and Dilworth’s theorem bounds them by `n-m`.

## Grid points

For strict dominance require both coordinates to increase. Sort by increasing `x` and descending `y` within equal-`x` groups, then partition the `y` values into strictly increasing subsequences. The tie order prevents any chain from using two equal-`x` points. Keep original IDs when sorting to recover the point chains. The same reduction gives longest chains by LIS.
