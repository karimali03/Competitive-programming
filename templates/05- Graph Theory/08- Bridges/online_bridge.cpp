// ============================================================================
//  Online bridges / 2-edge-connected components (incremental, edges only added)
//  Amortized O(log n) per add_edge, all finds iterative (no stack overflow).
//
//  OnlineBridges g(n);                // vertices 0..n-1
//  int id = g.add_edge(u, v);         // returns edge id (0,1,2,...)
//  g.same_2ecc(u, v)                  // two edge-disjoint paths between u, v?
//  g.connected(u, v)                  // same connected component?
//  g.is_bridge(id)                    // is edge #id currently a bridge?
//  g.bridges                          // current number of bridges
//  g.comps                            // current number of connected components
//  g.num_2ecc()                       // current number of 2-edge-connected comps
//  g.get_bridges()                    // O(n): ids of all current bridges
//  g.find_2ecc(v) / g.find_cc(v)      // representatives
//  Multi-edges and self-loops are handled correctly.
// ============================================================================
#include <bits/stdc++.h>
using namespace std;

struct OnlineBridges {
    int n = 0, bridges = 0, comps = 0, it = 0;
    vector<int> par;               // parent of a 2ECC rep in its tree (may be stale -> wrap in find_2ecc)
    vector<int> pe;                // id of the tree edge v -> par[v]
    vector<int> d2, dcc, sz, last; // 2ECC dsu, CC dsu, CC size, LCA visit stamps
    vector<pair<int,int>> edges;   // all added edges
    vector<int> pa, pb;            // reusable buffers for merge_path

    OnlineBridges(int n_ = 0) { init(n_); }

    void init(int n_) {
        n = n_; bridges = 0; comps = n; it = 0;
        par.assign(n, -1); pe.assign(n, -1);
        d2.resize(n); dcc.resize(n);
        iota(d2.begin(), d2.end(), 0);
        iota(dcc.begin(), dcc.end(), 0);
        sz.assign(n, 1); last.assign(n, 0);
        edges.clear();
    }

    int find_2ecc(int v) {
        if (v < 0) return -1;
        int r = v;
        while (d2[r] != r) r = d2[r];
        while (d2[v] != r) { int nx = d2[v]; d2[v] = r; v = nx; }
        return r;
    }

    int find_cc(int v) {
        v = find_2ecc(v);
        int r = v;
        while (dcc[r] != r) r = find_2ecc(dcc[r]);
        while (v != r) { int nx = find_2ecc(dcc[v]); dcc[v] = r; v = nx; }
        return r;
    }

    bool same_2ecc(int u, int v) { return find_2ecc(u) == find_2ecc(v); }
    bool connected(int u, int v) { return find_cc(u) == find_cc(v); }
    int  num_2ecc() const { return comps + bridges; } // forest: nodes = edges + trees

    bool is_bridge(int id) {
        auto [u, v] = edges[id];
        return find_2ecc(u) != find_2ecc(v);
    }

    vector<int> get_bridges() {
        vector<int> res;
        for (int v = 0; v < n; ++v)
            if (find_2ecc(v) == v && par[v] != -1) res.push_back(pe[v]);
        return res;
    }

private:
    void make_root(int v) {
        int root = v, child = -1, ce = -1;
        while (v != -1) {
            int p = find_2ecc(par[v]);
            int e = pe[v];
            par[v] = child; pe[v] = ce;  // reverse pointer, the edge moves with it
            dcc[v] = root;
            ce = e; child = v; v = p;
        }
        sz[root] = sz[child];
    }

    void merge_path(int a, int b) {
        ++it;
        pa.clear(); pb.clear();
        int lca = -1;
        while (lca == -1) {
            if (a != -1) {
                a = find_2ecc(a); pa.push_back(a);
                if (last[a] == it) { lca = a; break; }
                last[a] = it; a = par[a];
            }
            if (b != -1) {
                b = find_2ecc(b); pb.push_back(b);
                if (last[b] == it) { lca = b; break; }
                last[b] = it; b = par[b];
            }
        }
        for (auto* path : {&pa, &pb})
            for (int v : *path) {
                if (v == lca) break;
                d2[v] = lca;
                --bridges;
            }
    }

public:
    int add_edge(int u, int v) {
        int id = (int)edges.size();
        edges.push_back({u, v});
        int a = find_2ecc(u), b = find_2ecc(v);
        if (a == b) return id;               // self-loop or inside a 2ECC
        int ca = find_cc(a), cb = find_cc(b);
        if (ca != cb) {                      // joins two trees -> new bridge
            ++bridges; --comps;
            if (sz[ca] > sz[cb]) { swap(a, b); swap(ca, cb); }
            make_root(a);                    // re-root the smaller tree
            par[a] = dcc[a] = b;
            pe[a] = id;
            sz[cb] += sz[a];
        } else {
            merge_path(a, b);                // closes a cycle -> path becomes one 2ECC
        }
        return id;
    }
};

// ---------------------------------------------------------------------------
// Example: "1 u v" add edge, "2 u v" are u and v in the same 2ECC?
// ---------------------------------------------------------------------------
#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n, q; cin >> n >> q;
    OnlineBridges g(n);
    string out;
    while (q--) {
        int t, u, v; cin >> t >> u >> v; --u; --v;
        if (t == 1) g.add_edge(u, v);
        else out += g.same_2ecc(u, v) ? "YES\n" : "NO\n";
    }
    cout << out;
}
#endif