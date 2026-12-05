// Edmonds' blossom: maximum cardinality matching in a general undirected graph.
// O(n^3) time for simple graphs, O(n^2) space; 0-based. Not weighted matching.
struct Blossom {
    int n;
    vector<vector<int>> g;
    vector<int> match, par, base;
    vector<bool> used, flower;
    Blossom(int n): n(n),g(n),match(n,-1),par(n),base(n),used(n),flower(n) {}
    void add_edge(int u,int v) {
        if(u==v) return;
        g[u].push_back(v); g[v].push_back(u);
    }
    // LCA of two even vertices in the alternating forest, after contraction.
    int lca(int a,int b) {
        vector<bool> seen(n);
        while(true) {
            a=base[a]; seen[a]=true;
            if(match[a]==-1) break;
            a=par[match[a]];
        }
        while(true) {
            b=base[b];
            if(seen[b]) return b;
            b=par[match[b]];
        }
    }
    void mark_path(int v,int b,int child) {
        while(base[v]!=b) {
            flower[base[v]]=flower[base[match[v]]]=true;
            par[v]=child; child=match[v]; v=par[match[v]];
        }
    }
    int find_path(int root) {
        fill(used.begin(),used.end(),false);
        fill(par.begin(),par.end(),-1);
        iota(base.begin(),base.end(),0);
        queue<int> q; q.push(root); used[root]=true;
        while(!q.empty()) {
            int u=q.front(); q.pop();
            for(int v:g[u]) {
                if(base[u]==base[v] || match[u]==v) continue;
                if(v==root || (match[v]!=-1 && par[match[v]]!=-1)) {
                    int b=lca(u,v);
                    fill(flower.begin(),flower.end(),false);
                    mark_path(u,b,v); mark_path(v,b,u);
                    for(int i=0;i<n;i++) if(flower[base[i]]) {
                        base[i]=b;
                        if(!used[i]) used[i]=true,q.push(i);
                    }
                } else if(par[v]==-1) {
                    par[v]=u;
                    if(match[v]==-1) return v;
                    v=match[v]; used[v]=true; q.push(v);
                }
            }
        }
        return -1;
    }
    int max_matching() {
        fill(match.begin(),match.end(),-1);
        int ans=0;
        for(int u=0;u<n;u++) if(match[u]==-1) {
            int v=find_path(u);
            if(v==-1) continue;
            ++ans;
            while(v!=-1) {
                int p=par[v], next=match[p];
                match[v]=p; match[p]=v; v=next;
            }
        }
        return ans;
    }
    vector<pair<int,int>> matching_edges() const {
        vector<pair<int,int>> edges;
        for(int u=0;u<n;u++) if(match[u]>u) edges.push_back({u,match[u]});
        return edges;
    }
};
