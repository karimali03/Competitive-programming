// 0-based graph. O(V+E) time and O(V) extra space per run.
// Returns -1 for unreachable vertices; parent is reset on each run.
vector<int> bfs(const vii &g, int s, vi &parent){
    queue<int> q;
    q.push(s);
    vi dist(g.size(),-1);
    parent.assign(g.size(), -1);
    dist[s] = 0;
    while(!q.empty()){
        int x = q.front(); q.pop();
        for(int v : g[x]){
            if(dist[v] != -1) continue;
            dist[v] = dist[x]+1;
            parent[v] = x;
            q.push(v);
        }
    }
    return dist;
}

vector<int> bfs(vii &g, int s){
    vi parent;
    return bfs(g, s, parent);
}

// Returns the shortest path s -> u from the parent array of bfs(g, s, parent).
// Empty if unreachable. O(path length) time and space.
vector<int> bfs_path(const vi &parent, int s, int u){
    if(s != u && parent[u] == -1) return {};
    vi res;
    for(int v = u; v != -1; v = parent[v]) res.push_back(v);
    reverse(all(res));
    return res;
}

// Legacy parent-chain helper. Use bfs_path to distinguish unreachable vertices.
vector<int> path(vii &, vi &parent, int u){
    vi res;
    for(int v = u; v != -1; v = parent[v]) res.push_back(v);
    reverse(all(res));
    return res;
}
