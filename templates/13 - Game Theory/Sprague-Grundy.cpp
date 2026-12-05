// Normal play on a directed graph. Edges must use valid 0-based vertex IDs.
// O(V+E) time, O(V) extra space.
// Returns false on a cycle. On success, writes one Grundy value per vertex.
bool dag_grundy(const vector<vector<int>>& adj, vector<int>& grundy) {
    int n = adj.size();
    vector<int> indegree(n), order, g(n);
    for (const auto& edges : adj)
        for (int v : edges) ++indegree[v];
    for (int u = 0; u < n; ++u)
        if (!indegree[u]) order.push_back(u);
    for (size_t i = 0; i < order.size(); ++i)
        for (int v : adj[order[i]])
            if (--indegree[v] == 0) order.push_back(v);
    if (order.size() != adj.size()) return false;

    vector<int> seen(adj.size() + 1, -1);
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        int u = *it;
        // Stamp the reachable values with u so the scratch array needs no reset.
        for (int v : adj[u]) seen[g[v]] = u;
        while (seen[g[u]] == u) ++g[u];
    }
    grundy = std::move(g);
    return true;
}

// Independent tokens on the same DAG, with g filled by dag_grundy.
// Writes {token index, destination vertex}, or returns false on a losing position.
// O(number of tokens + outdegree of the chosen token's vertex), O(1) space.
bool dag_grundy_move(const vector<vector<int>>& adj, const vector<int>& g,
        const vector<int>& tokens, pair<int,int>& move) {
    int total = 0;
    for (int u : tokens) total ^= g[u];
    if (!total) return false;

    for (int i = 0; i < (int)tokens.size(); ++i) {
        int u = tokens[i], target = total ^ g[u];
        if (target >= g[u]) continue;
        for (int v : adj[u]) {
            if (g[v] == target) {
                move = {i, v};
                return true;
            }
        }
    }
    return false;
}

// Remove any allowed positive amount from a heap. Returns g[0..n].
// O((n+1)*(takes.size()+1)) time and O(n+takes.size()+1) space.
vector<int> subtraction_grundy(int n, const vector<int>& takes) {
    assert(n >= 0);
    for (int t : takes) assert(t > 0);
    vector<int> g((size_t)n + 1);
    vector<size_t> seen(takes.size() + 1);
    for (size_t s = 1; s < g.size(); ++s) {
        for (int t : takes)
            if ((size_t)t <= s) seen[g[s - t]] = s;
        while (seen[g[s]] == s) ++g[s];
    }
    return g;
}
