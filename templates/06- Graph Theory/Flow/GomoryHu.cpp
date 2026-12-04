// Gomory-Hu tree for all-pairs minimum cuts in an undirected graph.
// Requires Dinic.cpp. Build: n-1 maxflows, O(n^2) extra work, O(n+m) space.
// The minimum edge weight on the tree path u-v equals mincut(u,v).
// Use binary lifting with minimum aggregation for O(log n) queries.
// Parallel edges allowed; nonnegative capacities. Disconnected cuts may be zero.
struct GomoryHu {
#ifndef ll
    using ll = long long;
#endif
    int n;
    vector<tuple<int,int,ll>> edges;
    vector<int> par;
    vector<ll> cut;
    vector<vector<pair<int,ll>>> tree;
    GomoryHu(int n):n(n),par(n),cut(n),tree(n) { assert(n>=1); }
    void add_edge(int u,int v,ll c) {
        assert(c>=0);
        if(u!=v) edges.push_back({u,v,c});
    }
    void build() {
        fill(par.begin(),par.end(),0);
        fill(cut.begin(),cut.end(),0);
        tree.assign(n,{});
        for(int s=1;s<n;s++) {
            int t=par[s];
            Dinic d(n);
            for(auto [u,v,c]:edges) d.add_undirected(u,v,c);
            ll f=d.max_flow(s,t);
            auto side=d.min_cut_side(s);
            for(int v=s+1;v<n;v++) if(par[v]==t && side[v]) par[v]=s;
            if(side[par[t]]) {
                par[s]=par[t]; par[t]=s;
                cut[s]=cut[t]; cut[t]=f;
            } else cut[s]=f;
        }
        for(int u=1;u<n;u++) {
            tree[u].push_back({par[u],cut[u]});
            tree[par[u]].push_back({u,cut[u]});
        }
    }
    // Simple O(n) query; u != v. For many queries, preprocess binary lifting.
    ll query(int u,int v) const {
        assert(u!=v);
        vector<bool> vis(n); vector<ll> val(n);
        queue<int> q; q.push(u); vis[u]=true; val[u]=LLONG_MAX;
        while(!q.empty()) {
            int x=q.front(); q.pop();
            if(x==v) return val[x];
            for(auto [y,c]:tree[x]) if(!vis[y]) {
                vis[y]=true; val[y]=min(val[x],c); q.push(y);
            }
        }
        return -1;
    }
};
