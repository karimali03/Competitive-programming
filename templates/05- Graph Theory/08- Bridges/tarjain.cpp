// ============ SHORT 2ECC (+ articulation points) ============
// Same outputs & ids as struct TwoECC (if edges are added in the same order).
// 0-indexed, undirected, parallel edges + self-loops OK.
// Usage: init(n, m); add_edge(u, v, e) for e = 0..m-1; build(n);
// Output:
//   k              number of 2ECCs
//   comp_id[v]     2ECC of v, in [0, k)
//   members[c]     vertices of component c
//   bridges        bridge edge ids,  is_bridge[e]
//   tree[c]        bridge tree: {neighbor comp, bridge edge id}, both directions
//   is_arc[v]      articulation point (vertex connectivity, bonus)
const int N = 200005;   // max vertices
const int M = 200005;   // max edges
vector<pair<int,int>> adj[N];       // {to, edge id}
int tin[N], low[N], timer;
bool is_bridge[M], is_arc[N];
int comp_id[N], k;
vector<int> bridges, st, members[N];
vector<pair<int,int>> tree[N];

void init(int n, int m) {
    for (int i = 0; i < n; i++) {
        adj[i].clear(); members[i].clear(); tree[i].clear();
        tin[i] = comp_id[i] = -1; is_arc[i] = false;
    }
    for (int e = 0; e < m; e++) is_bridge[e] = false;
    bridges.clear(); st.clear();
    timer = k = 0;
}

void add_edge(int u, int v, int e) {
    adj[u].push_back({v, e});
    adj[v].push_back({u, e});
}

void dfs(int v, int pe) {               // pe = edge used to enter v (-1 at root)
    tin[v] = low[v] = timer++;
    st.push_back(v);
    int kids = 0;
    for (auto [u, e] : adj[v]) {
        if (e == pe) continue;          // skip parent EDGE, not vertex
        if (tin[u] != -1) { low[v] = min(low[v], tin[u]); continue; }
        dfs(u, e); kids++;
        low[v] = min(low[v], low[u]);
        if (low[u] > tin[v]) is_bridge[e] = true, bridges.push_back(e);
        if (pe != -1 && low[u] >= tin[v]) is_arc[v] = true;
    }
    if (pe == -1 && kids > 1) is_arc[v] = true;
    if (low[v] == tin[v]) {             // v is the top of a 2ECC
        while (true) {
            int u = st.back(); st.pop_back();
            comp_id[u] = k; members[k].push_back(u);
            if (u == v) break;
        }
        k++;
    }
}

void build(int n) {
    for (int i = 0; i < n; i++) if (tin[i] == -1) dfs(i, -1);
    for (int v = 0; v < n; v++)
        for (auto [u, e] : adj[v])
            if (comp_id[v] != comp_id[u]) tree[comp_id[v]].push_back({comp_id[u], e});
}
// ============================================================