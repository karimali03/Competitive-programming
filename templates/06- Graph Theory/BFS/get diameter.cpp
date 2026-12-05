// Requires vector<vector<pair<int,int>>> adj for a connected undirected unweighted tree.
// O(V) time and space. Returns the diameter in edges (0 for an empty tree).
pair<int, int> bfs(int start,int n) {
    vector<int> dist(n, -1);
    queue<int> q;
    q.push(start);
    dist[start] = 0;
    int mx = 0;
    int node = start;
    while(!q.empty()){
        auto cur = q.front(); q.pop();
        for(auto [x, ignored_weight] : adj[cur]){
            if(dist[x] == -1){
                dist[x] = dist[cur] + 1;
                if(dist[x] > mx){
                    mx = dist[x];
                    node = x;
                }
                q.push(x);
            }
        }
    }
    return {node,mx};
}

int getDiameter(int n) {
    if (n == 0) return 0;
    auto [u, _] = bfs(0,n);
    auto [v, diameter] = bfs(u,n);
    return diameter;
}
