// 0-1 BFS on 0-based vertices; each edge has weight 0 or 1.
// O(V+E) time and space including queued entries. Unreachable distance = -1.
vector<int> zero_one_bfs(const vector<vector<pair<int,int>>> &adj, int start) {
    vector<int> d(adj.size(), -1);
    deque<pair<int,int>> q;
    q.push_front({start,0});
    while (!q.empty()) {
        auto [cur,cost] = q.front(); q.pop_front();
        if(d[cur] != -1) continue;
        d[cur] = cost;
        for (auto [u,w] : adj[cur]) {
            assert(w == 0 || w == 1);
            if(w) q.push_back({u,cost+w});
            else q.push_front({u,cost});
        }
    }
    return d;
}
