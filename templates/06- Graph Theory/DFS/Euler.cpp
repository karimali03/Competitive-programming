/*
 Hierholzer’s Algorithm Template
 Works for both Directed and Undirected Graphs
 A Eulerian path is a path in a graph that passes through all of its edges exactly once. A Eulerian cycle is a Eulerian path that is a cycle.
  -------------------------------
 Requirements:
     For Undirected Euler Circuit:
         - All vertices have even degree
     For Undirected Euler Path:
         - Exactly 2 vertices have odd degree
     For Directed Euler Circuit:
         - For every vertex: in-degree == out-degree
     For Directed Euler Path:
         - Exactly one vertex with out-in = 1 (start)
         - Exactly one vertex with in-out = 1 (end)
     - Path length must be m + 1 where m is the number of edges.
     - All non-isolated vertices must belong to one connected component
       in the underlying undirected graph.
*/

vi vis;
vec<vec<pair<int,int>>>adj;
vi path; // reverse the path after DFS; reset path, vis and adj before reuse
void dfs(int u){
    while(!adj[u].empty()){
        auto [v,id] = adj[u].back();
        adj[u].pop_back();
        if(vis[id]) continue;
        
        vis[id] = 1;
        dfs(v);
    }
    path.push_back(u);
}


// 0-based edge list. Returns {vertices, edge IDs} in traversal order, or
// {{}, {}} if no trail exists. A nonempty edgeless graph gives {{0}, {}}.
// O(V+E) time/space. Handles loops and parallel edges by unique ID.
pair<vector<int>, vector<int>> euler_trail(int n, const vector<pair<int,int>> &edges,
                                         bool directed) {
    if (n == 0) return {};
    vector<vector<pair<int,int>>> g(n);
    vector<int> balance(n, 0);
    for (int id = 0; id < (int)edges.size(); ++id) {
        auto [u,v] = edges[id];
        g[u].push_back({v,id});
        ++balance[u];
        if (directed) --balance[v];
        else {
            g[v].push_back({u,id});
            ++balance[v];
        }
    }

    int start = -1, positive = 0, negative = 0;
    for (int u = 0; u < n; ++u) {
        if (start == -1 && !g[u].empty()) start = u;
        int d = directed ? balance[u] : balance[u] % 2;
        if (d == 1) {
            if (!positive) start = u;
            ++positive;
        } else if (d == -1) ++negative;
        else if (d != 0) return {};
    }
    if (directed ? (positive != negative || positive > 1)
                 : (positive != 0 && positive != 2)) return {};
    if (start == -1) start = 0;

    vector<char> used(edges.size());
    vector<pair<int,int>> st = {{start,-1}};
    vector<int> order, ids;
    while (!st.empty()) {
        auto [u,incoming] = st.back();
        if (g[u].empty()) {
            order.push_back(u);
            if (incoming != -1) ids.push_back(incoming);
            st.pop_back();
        } else {
            auto [v,id] = g[u].back();
            g[u].pop_back();
            if (!used[id]) {
                used[id] = true;
                st.push_back({v,id});
            }
        }
    }
    if (ids.size() != edges.size()) return {};
    reverse(all(order));
    reverse(all(ids));
    return {order,ids};
}
