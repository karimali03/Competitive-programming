# Centroid Decomposition

Use it when a path condition can be checked by combining two summaries at a separator. A centroid splits its current component into pieces of at most half the size. Each vertex belongs to O(log n) components, and each pair has one first centroid that is an endpoint or puts the endpoints in different branches.

## Which snippet to use

| Problem pattern | Snippet and call | Cost | Practice |
|---|---|---|---|
| Exactly k edges | [Path Counts](<Path Counts.cpp>) · `count_exact(k)` | O(n log n) time and O(n) space | [CSES 2080](https://cses.fi/problemset/task/2080) |
| Between lo and hi edges | [Path Counts](<Path Counts.cpp>) · `count_range(lo, hi)` | O(n log n) time and O(n) space | [CSES 2081](https://cses.fi/problemset/task/2081) |
| At most L edges **and** total weight at most W | [Path Counts](<Path Counts.cpp>) · `count_close(L, W)` | O(n log² n) time and O(n) space | [Codeforces 293E](https://codeforces.com/contest/293/problem/E) |
| Toggle marks and find the nearest mark | [Nearest Marked](<Nearest Marked.cpp>) · `toggle_marked(v)`, `nearest_marked(u, distance)` | O(n log n) build and space. O(log² n) update, O(log n) query | [SPOJ QTREE5](https://www.spoj.com/problems/QTREE5/) |
| Paint a weighted-distance ball and read the latest color | [Radius Paint](<Radius Paint.cpp>) · `paint_ball(v, radius, color)`, `color_at(u)` | O(n log n) build. O(log n) amortized paint, O(log n log(q+2)) query, O((n+q) log n) worst-case space after q paints | [Codeforces Gym 100633D](https://codeforces.com/gym/100633/problem/D) |
| Count palindrome-permutable paths through **every** vertex | [Palindrome Paths](<Palindrome Paths.cpp>) · `count_through(labels)` | O(Bn log n) time and O(n + 2ᴮ) working space, B = 20 | [Codeforces 914E](https://codeforces.com/contest/914/problem/E) |

Copy [Centroid Decomposition](<Centroid Decomposition.cpp>) below your contest preamble, then copy the functions for the problem you need. For either online pattern, copy [Centroid Paths](<Centroid Paths.cpp>) before the query functions. Omit the local file includes when pasting the snippets into a single file.

Call `init_centroid(n)` at the start of each test case, then add the edges. The arrays hold one connected 0-based tree at a time. Set `CENTROID_MAXN` to the problem's vertex limit. Fixed arrays reserve space for that many vertices. Edges default to weight 1. Weighted calls accept nonnegative weights, and every tree distance must fit `long long`.

```cpp
init_centroid(n);
for (int i = 1; i < n; ++i) {
    int u, v;
    cin >> u >> v;
    add_centroid_edge(u - 1, v - 1);
}

cout << count_exact(k) << '\n';
```

For a custom problem, write `void process(int c)` and call `build_centroid(process)`. During `process(c)`, call `collect_branch(c, v, w)` for a neighbor `{v, w}` in `centroid_adj[c]`. The collected vertices, parent indices, depths, and weighted distances are in the branch arrays at indices `[0, branch_size)`. Each call overwrites those arrays. Component walks are iterative, and only the decomposition recurses. The build resets the removed flags before each run.

## Count pairs at their first separating centroid

- **Exact length means a complement.** Seed `freq[0] = 1` for the centroid. A vertex at depth d needs a partner at `k-d`. Query each whole branch before inserting its depths. This counts every cross-branch pair once and also handles paths that end at the centroid.
- **A depth interval means a prefix-sum query.** A vertex at depth d needs partner depth in `[lo-d, hi-d]`. Form a histogram and prefix sums. Compute `pairs(all depths including 0) - sum(pairs(one branch))`. For each histogram, remove one self-pair per eligible entry and divide by two. Size each histogram by its largest observed depth. A branch with maximum depth D contains at least D vertices, so the total histogram work is linear per level.
- **Two limits mean a sweep plus a Fenwick tree.** Store `(weight, depth)`. For a point `(w, d)`, the partner must satisfy `weight <= W-w` and `depth <= L-d`. Sweep eligible weights into a Fenwick tree over depths. Your original sweep used the other axis and an ordered multiset. Both count the same rectangle. Keep the all-minus-branches formula and the self-pair correction.

These three routines count distinct endpoints. Depth and distance pruning works because deeper paths add edges and nonnegative weight. Clear only the frequencies touched by the current component, or a prefix bounded by its maximum depth.

## Online queries use the centroid ancestors

`build_centroid_paths()` stores `(centroid, distance)` entries for each vertex, including itself. For a pair u, v, at least one shared centroid lies on the actual u→v path. At other shared centroids, the sum of distances is an upper bound by the triangle inequality. This explains both online queries.

- **Nearest mark.** For every centroid ancestor of a marked vertex, insert its distance into that centroid's multiset. A query minimizes `dist(v,c) + smallest_marked_distance[c]` over its ancestors. Use `erase(find(d))` to erase one occurrence because distinct vertices can have equal distances. If marks only ever get added, one minimum per centroid is enough.
- **Radius painting.** At every ancestor c of the paint center u, save `radius - dist(u,c)` when it is nonnegative. A query at v can use the update if `dist(v,c)` fits that residual radius. Take the greatest timestamp across qualifying ancestors. A new residual radius dominates every older radius that is smaller or equal, so pop those from the back. The surviving radii decrease, timestamps increase, and binary search finds the last qualifying update.

```cpp
build_centroid_paths();
init_nearest_marked();
toggle_marked(v);
long long distance;
if (nearest_marked(u, distance)) cout << distance << '\n';
else cout << -1 << '\n';
```

For radius painting, call `build_centroid_paths()` and `init_radius_paint()` after adding the edges. Then use `paint_ball(v, radius, color)` and `color_at(u)`. The initial color defaults to 0.

## Palindrome paths need parity and propagation

1. Record the XOR of label bits along each centroid-to-vertex path, excluding the centroid. Combining endpoint masks x and y through c gives `x ^ y ^ bit[c]`. A palindrome permutation is possible when this mask has at most one bit set.
2. Put every branch mask in the frequency table and include mask zero for the centroid endpoint. Temporarily remove the current branch, then for each endpoint count the exact target mask and all targets one bit away. Restore that branch afterward.
3. Walk the branch in reverse parent order. Accumulate endpoint hits into the parent so every vertex on the endpoint-to-centroid segment gets credit. A cross-branch path contributes to both of its disjoint branch segments.
4. At c, cross-branch paths appear twice in the endpoint total and paths ending at c appear once. Add the number ending at c before halving, then add one for the singleton c. Clear the recorded masks and the centroid entry before decomposing again.

The labels for `count_through` are `a` through `t`. The returned count for each vertex includes its singleton and uses `long long`.

## Verify locally

```sh
bash 'Stress Testing/audit/centroid-run.sh'
```

The audit passed 2,000 deterministic seeds and 1,301,263 checks per build with GNU C++17, both optimized and with ASan/UBSan, with and without the contest preamble’s wide integers. The tests compare all six patterns against direct tree paths, check examples from the linked statements, and exercise chains and stars up to 200,000 vertices plus 100,000 online radius paints.
