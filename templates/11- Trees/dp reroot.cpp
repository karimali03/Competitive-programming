// Counts nonempty connected vertex subsets containing each vertex, modulo mod.
// 0-based tree, n > 0 and mod > 0. O(n) time/space including DFS stack.
// down[u] includes u and chooses independently from each child side. Prefix and
// suffix products exclude a child without division, even for composite moduli.
vector<long long> connected_subtree_counts(const vii &g,long long mod,int root = 0){
    assert(!g.empty() && mod > 0);
    long long one = 1 % mod;
    auto mul = [&](long long a,long long b) -> long long {
        return (__int128)a * b % mod;
    };

    vector<long long> down(g.size(),one), ans(g.size());
    function<void(int,int)> rec = [&](int u,int p){
        for(int v : g[u]) if(v != p){
            rec(v,u);
            down[u] = mul(down[u],1 + down[v]);
        }
    };
    rec(root,-1);

    function<void(int,int,long long)> reroot = [&](int u,int p,long long parent_ways){
        int sz = g[u].size();
        vector<long long> pre(sz+1,one);
        pre[0] = parent_ways;
        for(int i = 0; i < sz; i++){
            int v = g[u][i];
            pre[i+1] = mul(pre[i],v == p ? one : 1 + down[v]);
        }
        ans[u] = pre.back();

        long long suf = one;
        for(int i = sz-1; i >= 0; i--){
            int v = g[u][i];
            if(v == p) continue;
            reroot(v,u,(1 + mul(pre[i],suf)) % mod);
            suf = mul(suf,1 + down[v]);
        }
    };
    reroot(root,-1,one);
    return ans;
}

// Example input: n mod, then n-1 edges as 1-based pairs.
void solve(int /*test_case*/){
    int n;
    long long mod;
    cin >> n >> mod;
    vii g(n);
    for(int i = 1; i < n; i++){
        int x,y; cin >> x >> y; --x; --y;
        g[x].push_back(y); g[y].push_back(x);
    }
    for(long long ans : connected_subtree_counts(g,mod)) cout << ans << '\n';
}
