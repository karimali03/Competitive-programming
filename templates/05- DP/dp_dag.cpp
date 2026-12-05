vi topo;
void dfs(int x,vii &adj,vi &vis) {
    vis[x] = 1;
    for (int y : adj[x]) if (!vis[y]) dfs(y, adj, vis);
    topo.push_back(x);
}

// O(V+E) time, O(V) extra space. Vertices and edges are zero-based.
// Returns one longest path in traversal order, or {} for an empty or cyclic graph.
vector<int> DAG(int n,vii& g) {
    topo.clear();
    vi indeg(n), prev(n, -1), dp(n, 1);
    for (auto& adj : g)
        for (int v : adj) ++indeg[v];
    for (int u = 0; u < n; ++u)
        if (indeg[u] == 0) topo.push_back(u);
    for (int i = 0; i < (int)topo.size(); ++i) {
        int u = topo[i];
        for (int v : g[u]) {
            if (dp[v] < dp[u] + 1) {
                dp[v] = dp[u] + 1;
                prev[v] = u;
            }
            if (--indeg[v] == 0) topo.push_back(v);
        }
    }
    if ((int)topo.size() != n || n == 0) {
        topo.clear();
        return {};
    }
    vi path;
    for (int u = max_element(all(dp)) - dp.begin(); u != -1; u = prev[u])
        path.push_back(u);
    reverse(all(path));
    return path;
}
