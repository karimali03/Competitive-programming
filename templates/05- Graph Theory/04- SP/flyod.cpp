/*
FLOYD–WARSHALL  —  all-pairs shortest paths, O(n^3) time, O(n^2) memory

USE WHEN:
   - You need ALL-PAIRS shortest paths
   - n is small (n <= ~500 with ll, ~800 with int)
   - Dense graph (m ~ n^2)
   - Negative weights allowed; negative cycles are DETECTED (dist[i][i] < 0)
 DON'T USE WHEN:
   - Sparse graph (m << n^2): Dijkstra from every vertex
   - Sparse + negative weights: Johnson (Bellman-Ford reweight + n x Dijkstra)

 KEY INSIGHT  — the order of k does NOT matter:
   After relaxing through a set S of vertices, dist[i][j] = shortest path that
   uses only vertices of S as intermediates. Consequences:
     * Deleting vertices one by one -> reverse it, ADD vertices with
       relax_through(k) and answer after each step   (CF 295B "Greg and Graph")
     * "Only intermediates with value <= x" -> sort vertices by value,
       relax_through in that order, answer queries offline

 OTHER SEMIRINGS (change the + and the min in relax_through):
   minimax  (smallest max edge) : d[i][j] = min(d[i][j], max(d[i][k], d[k][j]))
   maximin  (widest path)       : d[i][j] = max(d[i][j], min(d[i][k], d[k][j]))
   reliability (max product)    : d[i][j] = max(d[i][j], d[i][k] * d[k][j])

 SPEED (if close to TL): use int + INF=1e9 when weights allow, static arrays,
   keep the k -> i -> j order, cache row pointers (done below).

 RECONSTRUCT GRAPH FROM A DISTANCE MATRIX: run Floyd once — if anything got
   smaller the matrix is invalid. Edge (i,j) is required iff there is NO
   k != i,j with d[i][k] + d[k][j] == d[i][j].
================================================================================
*/
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = (ll)4e18;   // -INF + -INF = -8e18 still fits in ll

struct Floyd {
    int n;
    vector<vector<ll>> dist;   // current shortest distances
    vector<vector<ll>> w;      // original cheapest direct edge (for cycles)
    vector<vector<int>> nxt;   // first vertex after i on the path i -> j

    Floyd(int n) : n(n) {
        dist.assign(n, vector<ll>(n, INF));
        w.assign(n, vector<ll>(n, INF));
        nxt.assign(n, vector<int>(n, -1));
        for (int i = 0; i < n; i++) {
            dist[i][i] = 0;
            nxt[i][i] = i;
        }
    }

    // ---------------------------------------------------------------- edges
    // Use BEFORE run(). Keeps the cheapest of multiple edges.
    void add_directed(int u, int v, ll wt) {
        w[u][v] = min(w[u][v], wt);
        if (wt < dist[u][v]) {          // u == v with wt < 0 -> negative self-loop
            dist[u][v] = wt;
            nxt[u][v] = v;
        }
    }
    void add_undirected(int u, int v, ll wt) {
        add_directed(u, v, wt);
        add_directed(v, u, wt);
    }

    // ----------------------------------------------------------------- core
    // Allow k as an intermediate vertex. O(n^2).
    void relax_through(int k) {
        const ll *dk = dist[k].data();
        for (int i = 0; i < n; i++) {
            ll dik = dist[i][k];
            if (dik == INF) continue;
            ll *di = dist[i].data();
            int *ni = nxt[i].data();
            int nik = nxt[i][k];
            for (int j = 0; j < n; j++) {
                if (dk[j] == INF) continue;
                ll nd = dik + dk[j];
                if (nd < -INF) nd = -INF;            // clamp: no overflow on neg cycles
                if (nd < di[j]) { di[j] = nd; ni[j] = nik; }
            }
        }
    }

    void run() {                                      // O(n^3)
        for (int k = 0; k < n; k++) relax_through(k);
    }

    // Add / decrease an edge AFTER run() in O(n^2) (directed u -> v).
    // For an undirected edge call it for (u,v) and (v,u).
    void add_edge_after(int u, int v, ll wt) {
        w[u][v] = min(w[u][v], wt);
        for (int i = 0; i < n; i++) {
            if (dist[i][u] == INF) continue;
            for (int j = 0; j < n; j++) {
                if (dist[v][j] == INF) continue;
                ll nd = dist[i][u] + wt + dist[v][j];
                if (nd < -INF) nd = -INF;
                if (nd < dist[i][j]) {
                    dist[i][j] = nd;
                    nxt[i][j] = (i == u) ? v : nxt[i][u];
                }
            }
        }
    }

    // -------------------------------------------------------------- queries
    bool reachable(int u, int v) const { return dist[u][v] != INF; }

    bool has_neg_cycle() const {
        for (int i = 0; i < n; i++)
            if (dist[i][i] < 0) return true;
        return false;
    }

    // Can a negative cycle make u -> v arbitrarily small?
    bool neg_cycle_between(int u, int v) const {
        for (int k = 0; k < n; k++)
            if (dist[u][k] != INF && dist[k][k] < 0 && dist[k][v] != INF)
                return true;
        return false;
    }

    // Path u -> v as a vertex list; {} if unreachable or affected by a neg cycle.
    vector<int> get_path(int u, int v) const {
        if (nxt[u][v] == -1 || neg_cycle_between(u, v)) return {};
        vector<int> path = {u};
        while (u != v) {
            u = nxt[u][v];
            if (u == -1 || (int)path.size() > n) return {};   // safety guard
            path.push_back(u);
        }
        return path;
    }

    // Is edge (a -> b, weight wt) on SOME shortest s -> t path?
    bool edge_on_shortest(int s, int t, int a, int b, ll wt) const {
        if (dist[s][a] == INF || dist[b][t] == INF || dist[s][t] == INF) return false;
        return dist[s][a] + wt + dist[b][t] == dist[s][t];
    }

    // Is vertex k on SOME shortest s -> t path?
    bool vertex_on_shortest(int s, int t, int k) const {
        if (dist[s][k] == INF || dist[k][t] == INF || dist[s][t] == INF) return false;
        return dist[s][k] + dist[k][t] == dist[s][t];
    }

    // ------------------------------------------------- min-weight cycle
    // DIRECTED: call after run() (no negative cycles). INF if acyclic.
    ll min_cycle_directed() const {
        ll ans = INF;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)       // path i -> j, then edge j -> i
                if (dist[i][j] != INF && w[j][i] != INF)
                    ans = min(ans, dist[i][j] + w[j][i]);
        return ans;
    }

    // UNDIRECTED, non-negative weights, cycle length >= 3. INF if none.
    // Runs its own Floyd on the ORIGINAL edges (no run() needed, dist untouched).
    ll min_cycle_undirected() const {
        vector<vector<ll>> d = w;
        for (int i = 0; i < n; i++) d[i][i] = 0;
        ll ans = INF;
        for (int k = 0; k < n; k++) {
            // d[i][j] currently uses only intermediates < k
            for (int i = 0; i < k; i++) {
                if (w[k][i] == INF) continue;
                for (int j = i + 1; j < k; j++)
                    if (d[i][j] != INF && w[j][k] != INF)
                        ans = min(ans, d[i][j] + w[j][k] + w[k][i]);
            }
            for (int i = 0; i < n; i++) {
                if (d[i][k] == INF) continue;
                for (int j = 0; j < n; j++)
                    if (d[k][j] != INF && d[i][k] + d[k][j] < d[i][j])
                        d[i][j] = d[i][k] + d[k][j];
            }
        }
        return ans;
    }

    // ------------------------------------------- center / diameter
    // Eccentricity of i = max dist[i][j]; INF if some vertex is unreachable.
    ll eccentricity(int i) const {
        ll e = 0;
        for (int j = 0; j < n; j++) e = max(e, dist[i][j]);
        return e;
    }
    ll diameter() const {
        ll d = 0;
        for (int i = 0; i < n; i++) d = max(d, eccentricity(i));
        return d;
    }
    int center() const {
        int c = 0;
        for (int i = 1; i < n; i++)
            if (eccentricity(i) < eccentricity(c)) c = i;
        return c;
    }

    /*
        Mark all pairs affected by negative cycles as -INF.
          dist == INF   -> unreachable
          dist == -INF  -> arbitrarily small (negative cycle)
          otherwise     -> finite shortest distance
        Call AFTER run(), and AFTER you're done with nxt / get_path.
    */
    void mark_neg_inf() {
        vector<int> neg;
        for (int k = 0; k < n; k++)
            if (dist[k][k] < 0) neg.push_back(k);
        for (int k : neg)
            for (int i = 0; i < n; i++) {
                if (dist[i][k] == INF) continue;
                for (int j = 0; j < n; j++)
                    if (dist[k][j] != INF) dist[i][j] = -INF;
            }
    }
};

/*
================================================================================
 TRANSITIVE CLOSURE with bitset — O(n^3 / 64), fine for n ~ 2000+
 reach[i][j] = 1  <=>  j reachable from i
================================================================================
*/
const int MAXN = 2048;
struct Closure {
    int n;
    vector<bitset<MAXN>> reach;
    Closure(int n) : n(n), reach(n) {
        for (int i = 0; i < n; i++) reach[i][i] = 1;
    }
    void add_edge(int u, int v) { reach[u][v] = 1; }
    void run() {
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                if (reach[i][k]) reach[i] |= reach[k];
    }
};

/*
================================================================================
 SHORTEST PATH WITH EXACTLY K EDGES — min-plus matrix power, O(n^3 log K)
 (for "at most K edges": set A[i][i] = 0 before powering)
================================================================================
*/
using Mat = vector<vector<ll>>;
Mat min_plus(const Mat &A, const Mat &B) {
    int n = A.size();
    Mat C(n, vector<ll>(n, INF));
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++) {
            if (A[i][k] == INF) continue;
            for (int j = 0; j < n; j++)
                if (B[k][j] != INF)
                    C[i][j] = min(C[i][j], A[i][k] + B[k][j]);
        }
    return C;
}
Mat min_plus_pow(Mat A, long long K) {      // K >= 1, A = adjacency (INF = no edge)
    Mat R = A; K--;
    while (K > 0) {
        if (K & 1) R = min_plus(R, A);
        A = min_plus(A, A);
        K >>= 1;
    }
    return R;
}