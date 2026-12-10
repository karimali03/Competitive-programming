// O(VE + (A+1)*(V+E)log(V+E)) time and O(V+E) memory, A = augmentations.
// Successive shortest paths: no negative-cost residual cycles initially (including disconnected ones).
// Throws on a reachable negative cycle; not a general cycle-canceling circulation solver.
// All intermediate costs and products must fit ll and shortest distances fit (-4e18,4e18).
//
// Usage:
//   MCMF M(n);                                   // vertices 0..n-1
//   int id = M.add_edge(u, v, cap, cost);        // keep id for edge_flow(u, id)
//   auto [flow, cost] = M.min_cost_flow(s, t);       // max flow, min cost
//   auto [flow, cost] = M.min_cost_flow(s, t, K);    // up to K units; flow < K => impossible
//   auto [flow, cost] = M.min_cost_profitable_flow(s, t); // only negative-cost units
//   M.edge_flow(u, id); M.get_flow_paths(s, t);
// Calls are INCREMENTAL: a second call continues from the current flow and
// returns only the EXTRA {flow, cost}.
/*
Min-Cost Max-Flow

Edge:
    capacity + cost

Residual reverse edge:
    cap = 0
    cost = -cost

Goal:
    min_cost_flow(s,t)
        -> maximum flow with minimum cost

    min_cost_flow(s,t,K)
        -> send exactly K with minimum cost
        -> impossible if flow < K

Dijkstra uses reduced cost:
    cost + pot[u] - pot[v]

Negative original costs:
    initialize potentials with Bellman-Ford

Maximize profit:
    cost = -profit

Useful for:
    - weighted assignment
    - K assignments with minimum cost
    - transportation with costs
    - capacities + costs
    - maximize profit under flow constraints

edge_flow(u,id):
    original capacity - residual capacity
*/
#ifndef ll
using ll = long long;
#endif
struct MCMF {
    struct Edge {
        int to, rev;
        ll cap, cost, org;
    };

    int n;
    bool has_neg = false;   // unused (kept for compatibility)
    vector<vector<Edge>> g;

    // Graph with vertices 0..n-1.
    MCMF(int n) : n(n), g(n) {}

    // Directed edge u -> v, capacity cap (>= 0), cost per unit (negative allowed,
    // but no negative-cost cycle reachable from s). Returns id = index in g[u];
    // save it for edge_flow(u, id). Self-loops OK if cost >= 0.
    int add_edge(int u, int v, ll cap, ll cost) {
        assert(cap >= 0 && cost != LLONG_MIN);
        int id = g[u].size();

        g[u].push_back({v, (int)g[v].size() + (u==v), cap, cost, cap});
        g[v].push_back({u, id, 0, -cost, 0});

        if (cost < 0) has_neg = true;

        return id;
    }

    // Flow on the edge returned by add_edge(u, ...) as id (= original cap - residual cap).
    ll edge_flow(int u, int id) {
        return g[u][id].org - g[u][id].cap;
    }

    // Sends up to need units s -> t (default: as much as possible), cheapest first.
    // Returns {flow sent, total cost}. If flow < need, exactly need is impossible.
    // only_profitable = true: stop when the next unit costs >= 0 (use the wrapper below).
    // Throws domain_error if a negative-cost cycle is reachable from s.
    // INCREMENTAL: returns only the EXTRA flow/cost added by this call.
    pair<ll,ll> min_cost_flow(int s, int t, ll need = LLONG_MAX, bool only_profitable = false) {
        assert(s != t && need >= 0);
        const ll INF = 4e18;

        vector<ll> pot(n), dist(n);
        vector<int> pv(n), pe(n);

        // Initial potentials if original negative edges exist
        bool residual_neg = false;
        for(auto &es:g) for(auto &e:es) if(e.cap && e.cost<0) residual_neg=true;
        if (residual_neg) {
            fill(pot.begin(), pot.end(), INF);
            pot[s] = 0;

            for (int it = 0; it < n; it++) {
                bool changed = false;

                for (int u = 0; u < n; u++) {
                    if (pot[u] == INF) continue;

                    for (auto &e : g[u]) {
                        if (e.cap && pot[e.to] > pot[u] + e.cost) {
                            pot[e.to] = pot[u] + e.cost;
                            changed = true;
                        }
                    }
                }

                if (!changed) break;
                if(it==n-1) throw domain_error("reachable negative-cost cycle");
            }

            for (auto &x : pot)
                if (x == INF) x = 0;
        }

        ll flow = 0, cost = 0;

        while (flow < need) {
            fill(dist.begin(), dist.end(), INF);
            dist[s] = 0;

            priority_queue<
                pair<ll,int>,
                vector<pair<ll,int>>,
                greater<pair<ll,int>>
            > pq;

            pq.push({0, s});

            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();

                if (d != dist[u]) continue;

                for (int i = 0; i < (int)g[u].size(); i++) {
                    auto &e = g[u][i];

                    if (!e.cap) continue;

                    ll nd = d + e.cost + pot[u] - pot[e.to];

                    if (nd < dist[e.to]) {
                        dist[e.to] = nd;
                        pv[e.to] = u;
                        pe[e.to] = i;
                        pq.push({nd, e.to});
                    }
                }
            }

            if (dist[t] == INF) break;

            for (int v = 0; v < n; v++)
                if (dist[v] < INF)
                    pot[v] += dist[v];

            // Path's original marginal cost after updating potentials.
            if(only_profitable && pot[t]-pot[s]>=0) break;
            ll f = need - flow;

            for (int v = t; v != s; v = pv[v])
                f = min(f, g[pv[v]][pe[v]].cap);

            for (int v = t; v != s; v = pv[v]) {
                Edge &e = g[pv[v]][pe[v]];

                cost += f * e.cost;

                e.cap -= f;
                g[e.to][e.rev].cap += f;
            }

            flow += f;
        }

        return {flow, cost};
    }
    // Optional flow: send only units with strictly negative marginal cost
    // = cheapest total cost over ALL flow amounts (0..limit).
    // For max profit: add edges with cost = -profit, answer = -cost.
    // Returns {flow, cost}.
    pair<ll,ll> min_cost_profitable_flow(int s,int t,ll limit=LLONG_MAX) {
        return min_cost_flow(s,t,limit,true);
    }

// After min_cost_flow: splits the current flow into s->t paths {vertices in order, amount}.
// Amounts sum to total flow sent. Doesn't modify the graph; flow on cycles is skipped.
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