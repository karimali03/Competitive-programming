// Nonnegative weights. O((V+E) log(V+E)) time, O(V+E) extra space.
// Distances must be < INF. Return type vector<long long>; use auto at call sites.
const long long INF = (1LL << 62);

struct edge {
    int to;
    long long w;

    edge(int to = 0, long long w = 0) : to(to), w(w) {}

    bool operator <(const edge &e) const {
        return w > e.w;
    }
};

// O(E logV)
vector<long long> Dijkstra(const vector<vector<edge>> &g, int n, int src) {
    vector<long long> dist(n, INF);
  
    priority_queue<edge> q; 
    
    q.push(edge(src, 0));
    dist[src] = 0;
    
    while (!q.empty()) {
        edge cur = q.top();  q.pop();
        if (cur.w > dist[cur.to]) continue;

    
        for (auto &it : g[cur.to]) {
          
            assert(it.w >= 0);
            if (it.w < INF - cur.w && dist[it.to] > cur.w + it.w) {
                dist[it.to] = cur.w + it.w;
                q.push(edge(it.to, dist[it.to]));
            }
        }
    }

    return dist;
}
