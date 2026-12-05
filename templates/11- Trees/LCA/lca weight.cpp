// 0-based connected tree. Build O(n log N), query O(log N).
// Global tables O(N log N). Edges use int and path sums use long long.
const int N = 200005;
vector<pair<int,int>>adj[N];
const int LOG = 18;
static_assert((1LL << LOG) >= N);
int up[N][LOG];
long long val[N][LOG];
int lvl[N];


void init(int n){
    for (int i = 0; i < n; ++i) {
        adj[i].clear();
        lvl[i] = 0;
        for (int j = 0; j < LOG; ++j) {
            up[i][j] = 0;
            val[i][j] = 0;
        }
    }
}

long long merge(long long a,long long b){
    return a+b;
}

void dfs(int v,int p){
    vector<pair<int,int>> st = {{v,p}};
    while (!st.empty()) {
        auto [u,par] = st.back();
        st.pop_back();
        for(auto [to,w] : adj[u]){
            if(to == par) continue;
            lvl[to] = lvl[u] + 1;
            up[to][0] = u;
            val[to][0] = w;
            for(int j = 1; j < LOG; j++){
                up[to][j] = up[up[to][j-1]][j-1];
                val[to][j] = merge(val[to][j-1],val[up[to][j-1]][j-1]);
            }
            st.push_back({to,u});
        }
    }
}

void build(int root = 0){
    lvl[root] = 0;
    up[root][0] = root;
    val[root][0] = 0;
    for (int j = 1; j < LOG; ++j) {
            up[root][j] = root;
            val[root][j] = val[root][j-1];
    }
    dfs(root,-1);
}

int lca(int u,int v){
    if (lvl[u] < lvl[v]) swap(u, v);
    int diff = lvl[u] - lvl[v];
    for (int j = LOG - 1; j >= 0; --j)
            if ((diff >> j) & 1)  u = up[u][j];
    if (u == v) return u;
    for (int j = LOG - 1; j >= 0; --j)
        if (up[u][j] != up[v][j]) {
            u = up[u][j];
            v = up[v][j];
        }
    return up[u][0];   
}

int get_kth(int u,int k){
     assert(k >= 0);
     k = min(k,lvl[u]);
     for (int j = LOG - 1; j >= 0; --j)
            if ((k >> j) & 1)  u = up[u][j];
    return u;
}

long long get_dist(int u,int v){
    int lc = lca(u,v);
    int dif1 = lvl[u] - lvl[lc];
    int dif2 = lvl[v] - lvl[lc];
 
    long long res = 0;
    for(int j = LOG-1 ; j >= 0 ; j--){
        if ((dif1 >> j) & 1) {
                res += val[u][j];
                u = up[u][j]; 
            }
        if ((dif2 >> j) & 1) {
                res += val[v][j];
                v = up[v][j];
        }
    }
    return res;
}

int find_node(int u,int v,int idx,int lc){
    int uc = lvl[u] - lvl[lc];
    int vc = lvl[v] - lvl[lc];
    if(idx < 0 || idx > uc + vc) return -1;
    if(idx <= uc) return get_kth(u,idx);
    return get_kth(v,vc-(idx-uc));
}

