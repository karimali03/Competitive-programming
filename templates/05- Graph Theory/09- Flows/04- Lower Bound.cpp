// Requires Dinic.cpp from this folder (with limited max_flow).
// Feasibility: one max flow; min/max nonnegative s-t flow: two max-flow runs.
// One-shot object; create a fresh instance for each alternative query.
// Each balance update, total positive balance and final flow must fit ll.
//
// Usage (pick ONE query per object):
//   LowerBoundFlow F(n);                    // vertices 0..n-1
//   int i = F.add_edge(u, v, L, R);         // L <= flow(u,v) <= R, keep i
//   auto [ok, f] = F.max_flow(s, t);        // or min_flow / exact_flow / feasible_circulation
//   if (ok) { F.edge_flow(i); F.getMinCut(s); F.get_flow_paths(s, t); }
// Internally SS = n, TT = n+1 are extra Dinic vertices.
/*
======================= LOWER BOUND FLOW =======================

Edge:
    L <= flow(u,v) <= R

Transform:
    add capacity (R-L)
    bal[u] -= L
    bal[v] += L

Actual flow:
    low + extra_flow

Feasible circulation:
    bal[v] > 0 -> SS -> v
    bal[v] < 0 -> v -> TT

    feasible iff all flow from SS is saturated.

S -> T flow with lower bounds:
    add T -> S (INF)
    check circulation feasibility
    flow on T -> S = initial feasible S->T flow
    remove auxiliary edges
    run normal maxflow(S,T)

Flow paths:
    use ACTUAL flow = low + extra flow
    decomposition returns S->T paths; cycles are ignored.

Min cut after max S->T flow:
    reachable from S in final residual graph = S side

For lower bounds, cut value is:

    sum upper(u->v), u in S-side, v in T-side
  - sum lower(u->v), u in T-side, v in S-side
===============================================================
*/

struct LowerBoundFlow {
#ifndef ll
    using ll = long long;
#endif
    static constexpr ll INF = LLONG_MAX;

    // One original lower-bound edge (index in edges[] = what add_edge returns).
    struct Edge {
        int u, v;
        int id;          // edge id inside mf.g[u]
        ll low, high;
    };

    // Result of getMinCut: side[v] = true if v on S side, edge index lists, cut value.
    struct MinCut {
        vector<bool> side;

        // indices in edges[]
        vector<int> forward;   // S-side -> T-side
        vector<int> backward;  // T-side -> S-side

        ll value;
    };

    int n, SS, TT;
    Dinic mf;

    vector<ll> bal;
    vector<Edge> edges;

    vector<pair<int,int>> aux_edges;

    bool prepared = false;
    bool st_ready = false;

    ll base_flow = 0;

    // Graph with vertices 0..n-1.
    LowerBoundFlow(int n)
        : n(n), SS(n), TT(n + 1),
          mf(n + 2), bal(n) {}

    // ---------------------------------------------------------
    // Add directed edge u -> v with L <= flow(u,v) <= R  (0 <= L <= R).
    // Returns idx inside edges[]; keep it for edge_flow(idx).
    // Must be called before any query.
    // ---------------------------------------------------------

    int add_edge(int u, int v, ll L, ll R) {
        assert(0 <= L && L <= R);
        assert(!prepared);

        int id = mf.add_edge(u, v, R - L);

        bal[u] -= L;
        bal[v] += L;

        edges.push_back({u, v, id, L, R});

        return (int)edges.size() - 1;
    }

    // ---------------------------------------------------------
    // After a successful query: actual flow on edge idx (= L + extra), L <= result <= R.
    // ---------------------------------------------------------

    ll edge_flow(int idx) {
        auto &e = edges[idx];

        return e.low + mf.edge_flow(e.u, e.id);
    }

private:

    // INTERNAL: completely remove an auxiliary edge from residual graph
    void disable_edge(int u, int id) {
        auto &e = mf.g[u][id];
        auto &rev = mf.g[e.to][e.rev];

        e.cap = 0;
        rev.cap = 0;
    }

    // INTERNAL: adds SS -> v (bal > 0) and v -> TT (bal < 0); returns total needed from SS.
    ll add_balance_edges() {
        ll need = 0;

        for (int v = 0; v < n; v++) {
            if (bal[v] > 0) {
                int id = mf.add_edge(SS, v, bal[v]);
                aux_edges.push_back({SS, id});

                need += bal[v];
            }
            else if (bal[v] < 0) {
                int id = mf.add_edge(v, TT, -bal[v]);
                aux_edges.push_back({v, id});
            }
        }

        return need;
    }

    // INTERNAL: disables all SS / TT edges.
    void remove_auxiliary_edges() {
        for (auto [u, id] : aux_edges)
            disable_edge(u, id);

        aux_edges.clear();
    }

public:

    // =========================================================
    // 1) FEASIBLE CIRCULATION
    // =========================================================

    // True if flows exist with every L <= flow <= R and every vertex balanced
    // (net outflow = 0, or = supply if add_supply was used).
    // If true, edge_flow(i) gives one valid flow. No min-cut queries after this.

    bool feasible_circulation() {
        assert(!prepared);
        prepared = true;

        if(accumulate(bal.begin(),bal.end(),0LL)!=0) return false;
        ll need = add_balance_edges();

        return mf.max_flow(SS, TT) == need;
    }

    // =========================================================
    // 2) MAXIMUM S -> T FLOW WITH LOWER BOUNDS
    // =========================================================

    // Returns {feasible, maximum s->t flow}. Every vertex except s, t is balanced.
    // {false, 0} if no flow satisfies all bounds.
    // After true: edge_flow, get_flow_paths, min_cut_side, getMinCut all work.

    pair<bool,ll> max_flow(int s, int t) {
        assert(!prepared && s!=t);
        prepared = true;

        // close S->T flow into a circulation
        int back_id = mf.add_edge(t, s, INF);

        ll need = add_balance_edges();

        if (mf.max_flow(SS, TT) != need)
            return {false, 0};

        // flow through T -> S represents initial feasible S->T flow
        base_flow = mf.edge_flow(t, back_id);

        // remove SS, TT edges
        remove_auxiliary_edges();

        // remove special T -> S edge and its residual reverse
        disable_edge(t, back_id);

        st_ready = true;

        ll extra = mf.max_flow(s, t);

        return {true, base_flow + extra};
    }

    // Returns {feasible, minimum NONNEGATIVE s->t flow}. {false, 0} if infeasible.
    // After true: edge_flow and get_flow_paths work. No min-cut query after this.
    pair<bool,ll> min_flow(int s,int t) {
        assert(!prepared && s!=t); prepared=true;
        int id=mf.add_edge(t,s,INF);
        ll need=add_balance_edges();
        if(mf.max_flow(SS,TT)!=need) return {false,0};
        ll base=mf.edge_flow(t,id);
        remove_auxiliary_edges(); disable_edge(t,id);
        return {true,base-mf.max_flow(t,s,base)};
    }

    // True if an s->t flow of EXACTLY k units satisfies all bounds.
    // (Fixed k-unit edge t->s represented by balances.) After true: edge_flow works.
    bool exact_flow(int s,int t,ll k) {
        assert(!prepared && s!=t && k>=0);
        bal[t]-=k; bal[s]+=k;
        return feasible_circulation();
    }

    // Required net outflow of v (supply > 0, demand < 0). Call before feasible_circulation;
    // use with feasible_circulation ONLY. Total supply must be zero (else it returns false).
    void add_supply(int v,ll supply) { assert(!prepared); bal[v]+=supply; }

    // =========================================================
    // 3) FLOW PATH DECOMPOSITION
    // =========================================================

    // After a successful s->t query: splits ACTUAL flow (L + extra) into s->t paths
    // {vertices in order, amount}. Amounts sum to the flow value; cycles ignored.

    vector<pair<vector<int>,ll>>
    get_flow_paths(int s, int t) {
        assert(s!=t);
        vector<vector<pair<int,ll>>> g2(n);

        // only ORIGINAL edges
        for (int i = 0; i < (int)edges.size(); i++) {
            auto &e = edges[i];

            ll f = edge_flow(i);

            if (f > 0)
                g2[e.u].push_back({i, f});
        }

        vector<ll> used(edges.size());

        for (int i = 0; i < (int)edges.size(); i++)
            used[i] = edge_flow(i);

        vector<pair<vector<int>,ll>> paths;

        __int128 net_flow=0;
        for(int i=0;i<(int)edges.size();i++) {
            if(edges[i].u==s) net_flow+=used[i];
            if(edges[i].v==s) net_flow-=used[i];
        }
        assert(0<=net_flow && net_flow<=LLONG_MAX);
        ll remaining=net_flow;
        while (remaining>0) {
            vector<int> par(n, -1);
            vector<int> pe(n, -1);

            queue<int> q;
            q.push(s);
            par[s] = s;

            while (!q.empty() && par[t] == -1) {
                int u = q.front();
                q.pop();

                for (auto [id, _] : g2[u]) {
                    if (!used[id]) continue;

                    int v = edges[id].v;

                    if (par[v] == -1) {
                        par[v] = u;
                        pe[v] = id;
                        q.push(v);
                    }
                }
            }

            if (par[t] == -1)
                break;

            ll f = remaining;

            for (int v = t; v != s; v = par[v])
                f = min(f, used[pe[v]]);

            vector<int> path;

            for (int v = t;; v = par[v]) {
                path.push_back(v);

                if (v == s)
                    break;
            }

            reverse(path.begin(), path.end());

            for (int v = t; v != s; v = par[v])
                used[pe[v]] -= f;

            paths.push_back({path, f});
            remaining-=f;
        }

        return paths;
    }

    // =========================================================
    // 4) MIN CUT SIDE
    // =========================================================

    // ONLY after successful max_flow(s, t): side[v] = true if v on S side (size n).

    vector<bool> min_cut_side(int s) {
        assert(st_ready);

        auto side=mf.min_cut_side(s); side.resize(n); return side;
    }

    // =========================================================
    // 5) MIN CUT WITH LOWER BOUNDS
    // =========================================================

    // ONLY after successful max_flow(s, t): min cut with lower bounds.
    // forward = edges S->T side (count R), backward = edges T->S side (subtract L).
    // value == max flow.

    MinCut getMinCut(int s) {
        assert(st_ready);

        auto side = mf.min_cut_side(s);

        MinCut cut;
        side.resize(n);
        cut.side = side;
        __int128 value = 0;

        for (int i = 0; i < (int)edges.size(); i++) {
            auto &e = edges[i];

            // S-side -> T-side:
            // contributes UPPER bound
            if (side[e.u] && !side[e.v]) {
                cut.forward.push_back(i);
                value += e.high;
            }

            // T-side -> S-side:
            // subtract LOWER bound
            else if (!side[e.u] && side[e.v]) {
                cut.backward.push_back(i);
                value -= e.low;
            }
        }

        cut.value = value;
        return cut;
    }
};