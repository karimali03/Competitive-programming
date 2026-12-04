// Build/space O(n); path decomposition O(log n), segment-tree path operation O(log^2 n).
// Inclusive flattened intervals, 0-based. Consume uSide in order right-to-left,
// then vSide in reverse segment order left-to-right. Recursive DFS needs stack space.
struct HLD {
    
    vi big,sz,depth,head,in,par;
    vii g;
    void init(int x,int d){
        sz[x] = 1;
        big[x] = -1;
        depth[x] = d;
        for(auto &it : g[x]){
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
        for(auto &it : g[x]){
            if(par[x] == it || it == big[x]) continue;
            head[it] = it;
            flatten(it,timer);
        }
    }

    HLD(int n,vii &g,int root = 0):g(g){
        big = sz = depth = in = par = head = vi(n);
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
                ret.push_back({in[x],in[y]});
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
    pair<vector<pair<int,int>>, vector<pair<int,int>>> query_directed(int u, int v) {
        vector<pair<int,int>> uSide, vSide;
        
        // Climb up independently
        while (head[u] != head[v]) {
            if (depth[head[u]] > depth[head[v]]) {
                // u is deeper, append to uSide
                uSide.push_back({in[head[u]], in[u]});
                u = par[head[u]];
            } else {
                // v is deeper, append to vSide
                vSide.push_back({in[head[v]], in[v]});
                v = par[head[v]];
            }
        }
        
        // Handle the final segment at the LCA
        if (depth[u] > depth[v]) {
            uSide.push_back({in[v], in[u]});
        } else {
            vSide.push_back({in[u], in[v]});
        }
        
        return {uSide, vSide};
    }
    
    
    // O(1), inclusive vertex subtree interval.
    pair<int,int> subtree(int u) { return {in[u],in[u]+sz[u]-1}; }
    // O(log n), no separate lifting table needed.
    int lca(int u,int v) {
        while(head[u]!=head[v]) {
            if(depth[head[u]] < depth[head[v]]) swap(u,v);
            u=par[head[u]];
        }
        return depth[u]<depth[v] ? u:v;
    }
};
