/*
Hopcroft-Karp — Bipartite Maximum Matching
O((V+E) sqrt(V)) time, O(V+E) space. Each phase scans the left vertices.

ml[u] = right matched with left u   (-1 if unmatched)
mr[v] = left matched with right v   (-1 if unmatched)

Usage:
    HopcroftKarp H(n, m);              // left 0..n-1, right 0..m-1 (separate numbering)
    H.add_edge(u, v);                  // left u -- right v
    int M = H.max_matching();
    auto pairs = H.matching_edges();
    auto [cl, cr] = H.min_vertex_cover();     // |cl| + |cr| == M
    auto [il, ir] = H.max_independent_set();  // |il| + |ir| == n + m - M
All "after max matching" functions need max_matching() called first
(matching_stats() calls it itself).
dfs is recursive: very long augmenting paths (~1e5+) may overflow the stack.

Uses:
    - maximum bipartite matching
    - minimum vertex cover
    - maximum independent set
    - DAG minimum path cover

Konig:
    Max Matching = Min Vertex Cover

After max matching:
    alternating BFS from unmatched LEFT
    L -> R : unmatched edges
    R -> L : matched edges
    Min Vertex Cover = unvisited LEFT + visited RIGHT

Bipartite MIS:
    |L| + |R| - max_matching

DAG min path cover:
    n - max_matching
*/
struct HopcroftKarp {
    int n, m;
    vector<vector<int>> g;
    vector<int> ml, mr, dist;
    int shortest;

    // Empty bipartite graph: left 0..n-1, right 0..m-1.
    HopcroftKarp(int n, int m)
        : n(n), m(m), g(n), ml(n, -1), mr(m, -1), dist(n) {}

    // Edge left u -- right v. Duplicates are fine.
    void add_edge(int u, int v) {
        g[u].push_back(v);
    }

    // INTERNAL: layers from unmatched LEFT; sets shortest = length of shortest
    // augmenting path. True if any augmenting path exists.
    bool bfs() {
        queue<int> q;
        fill(dist.begin(), dist.end(), -1);

        for (int u = 0; u < n; u++) {
            if (ml[u] == -1) {
                dist[u] = 0;
                q.push(u);
            }
        }

        shortest = INT_MAX;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if(dist[u] >= shortest) continue;

            for (int v : g[u]) {
                int nxt = mr[v];

                if (nxt == -1)
                    shortest = dist[u]+1;
                else if (dist[nxt] == -1) {
                    dist[nxt] = dist[u] + 1;
                    q.push(nxt);
                }
            }
        }

        return shortest != INT_MAX;
    }

    // INTERNAL: finds one shortest augmenting path from left u and flips it.
    // On failure sets dist[u] = -1 so u is not retried this phase.
    bool dfs(int u) {
        for (int v : g[u]) {
            int nxt = mr[v];

            if ((nxt == -1 && dist[u]+1 == shortest) ||
                (nxt != -1 && dist[nxt] == dist[u] + 1 && dfs(nxt))) {

                ml[u] = v;
                mr[v] = u;
                return true;
            }
        }

        dist[u] = -1;
        return false;
    }

    // Computes maximum matching and returns its TOTAL size; fills ml / mr.
    // Safe to call again (e.g. after adding edges): extends the current matching.
    int max_matching() {
        int ans = count_if(ml.begin(),ml.end(),[](int v){return v!=-1;});

        while (bfs()) {
            for (int u = 0; u < n; u++)
                if (ml[u] == -1 && dfs(u))
                    ans++;
        }

        return ans;
    }

    // Matched pairs as {left u, right v}.
    vector<pair<int,int>> matching_edges() {
        vector<pair<int,int>> ans;

        for (int u = 0; u < n; u++)
            if (ml[u] != -1)
                ans.push_back({u, ml[u]});

        return ans;
    }

    // After max_matching: {left vertices, right vertices} in minimum vertex cover
    // (fewest vertices touching every edge). Size == max matching (Konig).
    pair<vector<int>, vector<int>> min_vertex_cover() {
        vector<bool> L(n), R(m);
        queue<int> q;

        // start from unmatched LEFT
        for (int u = 0; u < n; u++) {
            if (ml[u] == -1) {
                L[u] = true;
                q.push(u);
            }
        }

        // alternating paths:
        // L -> R through unmatched edges
        // R -> L through matched edges
        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : g[u]) {
                if (ml[u] == v) continue;

                if (!R[v]) {
                    R[v] = true;

                    if (mr[v] != -1 && !L[mr[v]]) {
                        L[mr[v]] = true;
                        q.push(mr[v]);
                    }
                }
            }
        }

        vector<int> left_cover, right_cover;

        // MVC = unvisited LEFT + visited RIGHT
        for (int u = 0; u < n; u++)
            if (!L[u])
                left_cover.push_back(u);

        for (int v = 0; v < m; v++)
            if (R[v])
                right_cover.push_back(v);

        return {left_cover, right_cover};
    }

    // After max_matching: {left vertices, right vertices} in maximum independent set
    // (most vertices with no edge between them) = complement of min vertex cover.
    // Size == n + m - max matching. O(V+E).
    pair<vector<int>,vector<int>> max_independent_set() {
        auto [a,b]=min_vertex_cover();
        vector<bool> A(n),B(m);
        for(int u:a) A[u]=true;
        for(int v:b) B[v]=true;
        a.clear(); b.clear();
        for(int u=0;u<n;u++) if(!A[u]) a.push_back(u);
        for(int v=0;v<m;v++) if(!B[v]) b.push_back(v);
        return {a,b};
    }

    // After max_matching, DAG split graph ONLY:
    //   HopcroftKarp H(n, n); H.add_edge(u, v) for every DAG arc u -> v.
    // Returns min number of vertex-disjoint paths covering all vertices,
    // each path = vertices in order. #paths == n - max matching. O(n).
    vector<vector<int>> dag_path_cover() {
        assert(n==m);
        vector<vector<int>> paths;
        for(int u=0;u<n;u++) if(mr[u]==-1) {
            paths.push_back({});
            for(int v=u;v!=-1;v=ml[v]) paths.back().push_back(v);
        }
        return paths;
    }

    // After max_matching: vis[u] = true if LEFT u is unmatched in SOME maximum
    // matching (removing u keeps matching size). false => u is essential
    // (matched in every maximum matching).
    vector<bool> left_swappable() {
        vector<bool> vis(n);
        queue<int> q;

        // start from currently unmatched LEFT vertices
        for (int u = 0; u < n; u++) {
            if (ml[u] == -1) {
                vis[u] = true;
                q.push(u);
            }
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            // alternating path:
            // LEFT --unmatched edge--> RIGHT --matched edge--> LEFT
            for (int v : g[u]) {
                if (ml[u] == v) continue;      // need unmatched edge

                int nxt = mr[v];               // matched edge back to LEFT

                if (nxt != -1 && !vis[nxt]) {
                    vis[nxt] = true;
                    q.push(nxt);
                }
            }
        }

        return vis;
    }


    // After max_matching: same as left_swappable, for RIGHT vertices.
    vector<bool> right_swappable() {
        vector<vector<int>> rg(m);

        for (int u = 0; u < n; u++)
            for (int v : g[u])
                rg[v].push_back(u);

        vector<bool> vis(m);
        queue<int> q;

        // start from currently unmatched RIGHT vertices
        for (int v = 0; v < m; v++) {
            if (mr[v] == -1) {
                vis[v] = true;
                q.push(v);
            }
        }

        while (!q.empty()) {
            int v = q.front();
            q.pop();

            // mirror alternating path:
            // RIGHT --unmatched edge--> LEFT --matched edge--> RIGHT
            for (int u : rg[v]) {
                if (mr[v] == u) continue;      // need unmatched edge

                int nxt = ml[u];               // matched edge back to RIGHT

                if (nxt != -1 && !vis[nxt]) {
                    vis[nxt] = true;
                    q.push(nxt);
                }
            }
        }

        return vis;
    }


/*
Swappable vertices in maximum bipartite matching:

A vertex is swappable if it is unmatched, or can become
unmatched without decreasing the maximum matching size.

LEFT swappable:
    start from unmatched LEFT
    L -> R using unmatched edge
    R -> L using matched edge

RIGHT swappable:
    mirror traversal from unmatched RIGHT

Idea:
    flipping an alternating path moves the "free" vertex
    to another vertex while keeping matching size unchanged.

Useful when:
    adding/changing an edge and asking whether matching can increase.
*/
// Runs max_matching itself (no need to call it first).
// Returns {matching size, #swappable LEFT, #swappable RIGHT}.
array<int,3> matching_stats() {
    int M = max_matching();

    auto L = left_swappable();
    auto R = right_swappable();

    return {
        M,
        (int)count(L.begin(), L.end(), true),
        (int)count(R.begin(), R.end(), true)
    };
}
};