// General O(V^2 (E+1)) time and O(V+E) space.
// Unit networks (e.g. bipartite matching): O((V+E) sqrt(V)).
// With unit capacities and E > 0: O((V+E) min(sqrt(E), V^(2/3))).
// These bounds include clearing vertex arrays even when vertices are isolated.
// Nonnegative capacities; total flow must fit ll.
//
// Usage:
//   Dinic D(n);
//   int e = D.add_edge(u, v, cap);   // keep e if you need edge_flow(u, e)
//   ll f = D.max_flow(s, t);
//   ll x = D.edge_flow(u, e);
//   auto cut = D.min_cut_edges(s);
// Min-cut functions are only meaningful after a COMPLETE max_flow
// (not one cut short by limit).

#ifndef ll
using ll = long long;
#endif

struct Dinic {
    struct Edge {
        int to, rev;   // rev = index of reverse edge inside g[to]
        ll cap, org;   // cap = residual capacity, org = original (0 for reverse edges)
    };

    int n;
    vector<vector<Edge>> g;
    vector<int> lvl, ptr;

    // Graph with vertices 0..n-1.
    Dinic(int n) : n(n), g(n), lvl(n), ptr(n) {}

    // Directed edge u -> v with capacity cap (>= 0).
    // Returns id = index inside g[u]; save it to query edge_flow(u, id) later.
    // Self-loops are allowed (they never carry flow).
    int add_edge(int u, int v, ll cap) {
        assert(cap >= 0);
        int id = g[u].size();

        g[u].push_back({v, (int)g[v].size() + (u == v), cap, cap});
        g[v].push_back({u, id, 0, 0});

        return id;
    }

    // Undirected edge: u -> v and v -> u, each with capacity cap.
    // Returns nothing; if you need per-direction flow, call add_edge twice yourself.
    void add_undirected(int u, int v, ll cap) {
        add_edge(u, v, cap);
        add_edge(v, u, cap);
    }

    // INTERNAL: builds level graph from s; true if t is still reachable.
    bool bfs(int s, int t) {
        fill(lvl.begin(), lvl.end(), -1);

        queue<int> q;
        lvl[s] = 0;
        q.push(s);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (auto &e : g[u]) {
                if (e.cap && lvl[e.to] == -1) {
                    lvl[e.to] = lvl[u] + 1;
                    q.push(e.to);
                }
            }
        }

        return lvl[t] != -1;
    }

    // INTERNAL: pushes one augmenting path (<= pushed) in the level graph.
    // ptr[u] remembers which edges of u are already exhausted this phase.
    ll dfs(int u, int t, ll pushed) {
        if (!pushed || u == t) return pushed;

        for (int &i = ptr[u]; i < (int)g[u].size(); i++) {
            Edge &e = g[u][i];

            if (!e.cap || lvl[e.to] != lvl[u] + 1)
                continue;

            ll f = dfs(e.to, t, min(pushed, e.cap));

            if (!f) continue;

            e.cap -= f;
            g[e.to][e.rev].cap += f;

            return f;
        }

        return 0;
    }

    // Pushes flow s -> t (s != t) and returns the amount pushed.
    // Stops at limit: max_flow(s, t, k) == k  <=>  flow >= k exists.
    // INCREMENTAL: calling again (e.g. after adding edges) returns only the EXTRA flow.
    ll max_flow(int s, int t, ll limit = LLONG_MAX) {
        assert(s != t && limit >= 0);
        ll flow = 0;

        while (flow < limit && bfs(s, t)) {
            fill(ptr.begin(), ptr.end(), 0);

            while (flow < limit) {
                ll f = dfs(s, t, limit-flow);
                if (!f) break;
                flow += f;
            }
        }

        return flow;
    }

    // Flow through the edge returned by add_edge(u, ...) as id.
    // = original capacity - residual capacity.
    ll edge_flow(int u, int id) {
        return g[u][id].org - g[u][id].cap;
    }

    // After max_flow: vis[v] = true if v is reachable from s in the residual graph.
    // This is the SOURCE side of the min cut closest to s.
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

    // After max_flow: vis[v] = true if v can reach t in the residual graph.
    // These vertices are on the sink side in EVERY min cut.
    // Min cut is unique  <=>  every vertex is in min_cut_side(s) or min_cut_sink_side(t).
    vector<bool> min_cut_sink_side(int t) {
        vector<bool> vis(n); queue<int> q; q.push(t); vis[t]=true;
        while(!q.empty()) {
            int v=q.front(); q.pop();
            for(auto &e:g[v]) if(!vis[e.to] && g[e.to][e.rev].cap>0) {
                vis[e.to]=true; q.push(e.to);
            }
        }
        return vis;
    }

    // After max_flow: original edges (u, v) crossing from source side to sink side.
    // Sum of their capacities == max flow.
    vector<pair<int,int>> min_cut_edges(int s) {
        auto vis = min_cut_side(s);
        vector<pair<int,int>> ans;

        for (int u = 0; u < n; u++) {
            if (!vis[u]) continue;

            for (auto &e : g[u]) {
                if (e.org && !vis[e.to])
                    ans.push_back({u, e.to});
            }
        }

        return ans;
    }


    // After max_flow: splits the flow into s -> t paths as {vertices on path, amount}.
    // Works on a copy, doesn't modify the flow graph. Flow on pure cycles is skipped.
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

                if (par[t] == -1) break;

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
};