// Build/space O(n); path decomposition O(log n); segment-tree path operation O(log^2 n).
// Edge value at deeper endpoint; exclude LCA. Edge IDs in [0,n). Inclusive intervals.
struct HLD {
    
    vi big,sz,depth,head,in,par;
    vector<vector<array<int,3>>> g;
    vi val , mp;
    void init(int x,int d){
        sz[x] = 1;
        big[x] = -1;
        depth[x] = d;
        for(const auto &entry : g[x]){
            int it = entry[0];
            if(it == par[x]) continue;
            par[it] = x;
            init(it,d+1);
            sz[x] += sz[it];
            if(big[x] == -1 || sz[it] > sz[big[x]]) big[x] = it;
        }
    };
    
    void flatten(int x,int &timer){
        in[x] = ++timer;
        if(~big[x]){
            head[big[x]] = head[x];
            flatten(big[x],timer);
        } 
        for(auto &[it,v,id] : g[x]){
            if(par[x] == it) continue;
            if(it != big[x]){
                head[it] = it;
                flatten(it,timer);
            }
            val[in[it]] = v;
            mp[id] = in[it];
        }
    }
    HLD(int n,vector<vector<array<int,3>>> &g,int root = 0):g(g){
        big = sz = depth = in = par = head = vi(n);
        val = mp = vi(n);
        par[root] = root;
        init(root,0);
        head[root] = root;
        int timer = -1;
        flatten(root,timer);
    };
    
    
    vector<pair<int,int>> query(int x,int y){
        vector<pair<int,int>> ret;
        while(true){
            if(depth[x] > depth[y]) swap(x,y);
            if(head[x] == head[y]){
                if(in[x]+1 <= in[y]) ret.push_back({in[x]+1,in[y]});
                return ret;
            }
            if(depth[head[x]] < depth[head[y]]) swap(x,y);
            // x will not exceed lca
            // y may exceed lca
            ret.push_back({in[head[x]] , in[x]});
            x = par[head[x]];
        }
        return ret;
    }
    
    
    // uSide: consume right-to-left; vSide: reverse segments, consume left-to-right.
    pair<vector<pair<int,int>>,vector<pair<int,int>>> query_directed(int u,int v) {
        vector<pair<int,int>> a,b;
        while(head[u]!=head[v]) {
            if(depth[head[u]]>depth[head[v]]) {
                a.push_back({in[head[u]],in[u]}); u=par[head[u]];
            } else {
                b.push_back({in[head[v]],in[v]}); v=par[head[v]];
            }
        }
        if(depth[u]>depth[v]) a.push_back({in[v]+1,in[u]});
        else if(depth[v]>depth[u]) b.push_back({in[u]+1,in[v]});
        return {a,b};
    }
};
