// ==================== HAVEL–HAKIMI (construct) ====================
// Builds a SIMPLE undirected graph with exactly the given degrees.
// Returns false if impossible (agrees with Erdős–Gallai).
// edges gets m = sum(deg)/2 pairs {u, v}, 0-indexed.
// O((n + m) log n). Note m can be ~n^2/2: only use when the output fits.
// Idea: take the vertex v with the largest remaining degree d,
//       connect it to the d vertices with the next-largest degrees.
bool havel_hakimi(const vector<int>& deg, vector<pair<int,int>>& edges) {
    int n = deg.size();
    edges.clear();
    long long sum = 0;
    set<pair<int,int>> st;                       // {remaining degree, vertex}
    for (int v = 0; v < n; v++) {
        if (deg[v] < 0 || deg[v] > n - 1) return false;
        sum += deg[v];
        if (deg[v] > 0) st.insert({deg[v], v});
    }
    if (sum % 2) return false;
    while (!st.empty()) {
        auto [d, v] = *st.rbegin(); st.erase(prev(st.end()));
        if ((int)st.size() < d) return false;    // not enough partners
        vector<pair<int,int>> take;
        for (int i = 0; i < d; i++) {
            take.push_back(*st.rbegin());
            st.erase(prev(st.end()));
        }
        for (auto [du, u] : take) {
            edges.push_back({v, u});
            if (du > 1) st.insert({du - 1, u});
        }
    }
    return true;
}
// ==================================================================