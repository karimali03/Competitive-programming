// Highest-label push-relabel with gap heuristic + global relabeling.
// O(V^2 sqrt(E)) time, O(V+E) space. Call max_flow ONCE on a fresh graph.
// Nonnegative capacities; total flow must fit ll.
//
// Usage:
//   PushRelabel P(n);                    // vertices 0..n-1
//   int id = P.add_edge(u, v, cap);      // keep id for edge_flow(u, id)
//   ll f = P.max_flow(s, t);             // call ONCE
//   P.edge_flow(u, id); P.getMinCut(s); P.get_flow_paths(s, t);
// Use Dinic by default; switch to this if Dinic is too slow (dense graphs,
// big capacities). Same API, so swapping is just changing the struct name.
/*
Push-Relabel — Max Flow

Idea:
    allow temporary excess flow at vertices,
    push it "downhill" until it reaches t or returns to s

excess[v]:
    incoming - outgoing

height[v]:
    flow can push u -> v only if height[u] == height[v] + 1

Highest label:
    always discharge the active vertex with the largest height

Global relabel (every n relabels):
    recompute exact heights by BFS from t (and from s
    for vertices that can't reach t)

Gap heuristic:
    if no vertex has height k (< n), every vertex with
    k < height < n can no longer reach t -> lift to n + 1
    (its excess will go back to s)

Answer:
    excess[t]
*/
#ifndef ll
using ll = long long;
#endif

struct PushRelabel {
    struct Edge {
        int to, rev;
        ll cap, org;   // cap = residual capacity, org = original (0 for reverse edges)
    };

    int n, S = -1, T = -1;
    vector<vector<Edge>> g;
    vector<ll> ex;
    vector<int> h, cur, cnt;
    vector<vector<int>> bucket;   // bucket[k] = active vertices with height k
    int relabels = 0;

    // Graph with vertices 0..n-1.
    PushRelabel(int n) : n(n), g(n) {}

    // Directed edge u -> v with capacity cap (>= 0).
    // Returns id = index in g[u]; save it for edge_flow(u, id). Self-loops OK.
    int add_edge(int u, int v, ll cap) {
        assert(cap >= 0);
        int id = g[u].size();

        g[u].push_back({v, (int)g[v].size() + (u == v), cap, cap});
        g[v].push_back({u, id, 0, 0});

        return id;
    }

    // After max_flow: flow on the edge returned by add_edge(u, ...) as id.
    ll edge_flow(int u, int id) {
        return g[u][id].org - g[u][id].cap;
    }

    // INTERNAL: send f along e (from u); activates e.to if it just got excess.
    void push(int u, Edge &e, ll f) {
        int v = e.to;

        if (!ex[v] && f && v != S && v != T)
            bucket[h[v]].push_back(v);

        e.cap -= f;
        g[v][e.rev].cap += f;
        ex[u] -= f;
        ex[v] += f;
    }

    // INTERNAL: height[u] = 1 + lowest residual neighbor, then gap check.
    // (gap only for heights < n, so it never touches h = 2n vertices)
    // Returns the new height of u.
    int relabel(int u) {
        relabels++;
        int old = h[u], nh = INT_MAX;

        for (int i = 0; i < (int)g[u].size(); i++) {
            auto &e = g[u][i];
            if (e.cap && e.to != u && h[e.to] + 1 < nh) {
                nh = h[e.to] + 1;
                cur[u] = i;
            }
        }

        h[u] = nh;
        cnt[h[u]]++;

        // gap: nobody left at height old -> vertices above it can't reach t
        if (--cnt[old] == 0 && old < n) {
            for (int i = 0; i < n; i++) {
                if (old < h[i] && h[i] < n) {
                    cnt[h[i]]--;
                    h[i] = n + 1;
                    cnt[h[i]]++;
                }
            }
        }

        return h[u];
    }

    // INTERNAL: exact heights by BFS on residual graph:
    //   can reach t      -> h = distance to t        (< n)
    //   else can reach s -> h = n + distance to s
    //   else             -> h = 2n (never used again)
    // Rebuilds cnt / bucket / cur. Returns highest active height.
    int global_relabel() {
        h.assign(n, 2 * n);
        fill(cnt.begin(), cnt.end(), 0);
        for (auto &b : bucket) b.clear();

        auto bfs = [&](int root, int base) {
            queue<int> q;
            h[root] = base;
            q.push(root);
            while (!q.empty()) {
                int v = q.front(); q.pop();
                for (auto &e : g[v]) {
                    int u = e.to;
                    // residual edge u -> v exists
                    if (h[u] == 2 * n && g[u][e.rev].cap > 0) {
                        h[u] = h[v] + 1;
                        q.push(u);
                    }
                }
            }
        };

        bfs(T, 0);
        bfs(S, n);

        int hi = 0;
        for (int v = 0; v < n; v++) {
            cnt[h[v]]++;
            cur[v] = 0;
            if (ex[v] > 0 && v != S && v != T) {
                bucket[h[v]].push_back(v);
                hi = max(hi, h[v]);
            }
        }

        relabels = 0;
        return hi;
    }

    // Max flow s -> t (s != t). Returns its value. Call ONCE per graph.
    ll max_flow(int s, int t) {
        assert(s != t);
        S = s; T = t;

        ex.assign(n, 0);
        h.assign(n, 0);
        cur.assign(n, 0);
        cnt.assign(2 * n + 1, 0);
        bucket.assign(2 * n + 1, {});

        h[s] = n;
        cnt[0] = n - 1;
        cnt[n] = 1;

        // saturate edges from source
        for (auto &e : g[s])
            if (e.cap && e.to != s)
                push(s, e, e.cap);

        for (int hi = global_relabel();;) {
            if (relabels >= n)
                hi = global_relabel();

            while (bucket[hi].empty())
                if (!hi--) return ex[t];

            int u = bucket[hi].back();
            bucket[hi].pop_back();

            // discharge u
            while (ex[u] > 0) {
                if (cur[u] == (int)g[u].size()) {
                    hi = relabel(u);
                    continue;
                }

                auto &e = g[u][cur[u]];

                if (e.cap && h[u] == h[e.to] + 1)
                    push(u, e, min(ex[u], e.cap));
                else
                    cur[u]++;
            }
        }
    }

    // ---------------- Flow Paths ----------------

    // After max_flow: splits the flow into s->t paths {vertices in order, amount}.
    // Amounts sum to max flow. Doesn't modify the graph; flow on cycles is skipped.
    vector<pair<vector<int>, ll>> get_flow_paths(int s, int t) {
        assert(s != t);
        vector<vector<ll>> used(n);

        for (int u = 0; u < n; u++) {
            used[u].resize(g[u].size());

            for (int i = 0; i < (int)g[u].size(); i++) {
                auto &e = g[u][i];

                if (e.org)
                    used[u][i] = e.org - e.cap;
            }
        }

        vector<pair<vector<int>, ll>> paths;

        while (true) {
            vector<int> par(n, -1), pe(n, -1);
            queue<int> q;

            par[s] = s;
            q.push(s);

            while (!q.empty() && par[t] == -1) {
                int u = q.front();
                q.pop();

                for (int i = 0; i < (int)g[u].size(); i++) {
                    auto &e = g[u][i];

                    if (used[u][i] > 0 && par[e.to] == -1) {
                        par[e.to] = u;
                        pe[e.to] = i;
                        q.push(e.to);
                    }
                }
            }

            if (par[t] == -1)
                break;

            ll f = 4e18;

            for (int v = t; v != s; v = par[v])
                f = min(f, used[par[v]][pe[v]]);

            vector<int> path;

            for (int v = t;; v = par[v]) {
                path.push_back(v);
                if (v == s) break;
            }

            reverse(path.begin(), path.end());

            for (int v = t; v != s; v = par[v])
                used[par[v]][pe[v]] -= f;

            paths.push_back({path, f});
        }

        return paths;
    }

    // ---------------- Min Cut ----------------

    // After max_flow: vis[v] = true if v reachable from s in residual graph
    // = SOURCE side of the min cut closest to s.
    vector<bool> min_cut_side(int s) {
        vector<bool> vis(n);
        queue<int> q;

        vis[s] = true;
        q.push(s);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (auto &e : g[u]) {
                if (e.cap && !vis[e.to]) {
                    vis[e.to] = true;
                    q.push(e.to);
                }
            }
        }

        return vis;
    }

    // After max_flow: original edges (u, v) crossing S-side -> T-side.
    // Sum of their capacities == max flow.
    vector<pair<int,int>> getMinCut(int s) {
        auto vis = min_cut_side(s);

        vector<pair<int,int>> cut;

        for (int u = 0; u < n; u++) {
            if (!vis[u]) continue;

            for (auto &e : g[u]) {
                if (e.org && !vis[e.to])
                    cut.push_back({u, e.to});
            }
        }

        return cut;
    }
};