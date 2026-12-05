// Longest unweighted DAG path between an endpoint and every vertex.
// g uses 0-based outgoing edges and topo is a complete topological ordering.
// Set toward_endpoint=true for paths ending at endpoint. Returns -1 if unreachable.
// O(V+E) time and O(V) extra space. Call with a fresh endpoint on each run.
vector<int> longest_dag_paths(const vector<vector<int>> &g, const vector<int> &topo,
                              int endpoint, bool toward_endpoint = false) {
    vector<int> dp(g.size(), -1);
    dp[endpoint] = 0;
    if (toward_endpoint) {
        for (auto it = topo.rbegin(); it != topo.rend(); ++it) {
            int u = *it;
            for (int v : g[u]) {
                if (dp[v] != -1) dp[u] = max(dp[u], dp[v] + 1);
            }
        }
    } else {
        for (int u : topo) {
            if (dp[u] == -1) continue;
            for (int v : g[u]) dp[v] = max(dp[v], dp[u] + 1);
        }
    }
    return dp;
}
