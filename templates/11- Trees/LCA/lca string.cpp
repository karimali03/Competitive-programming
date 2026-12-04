// 0-based tree with labels ch[u] in [0,M). Call INIT() once, then build(root).
// Path hash is ch[u] + P*ch[next] + ... modulo M, including both endpoints.
// Collisions are possible. Build O(n log N), query O(log N).
const int P = 41;
const int M = 1e9 + 9;
const int MAXN = 1e6 + 5;
int p_pow[MAXN], inv_p_pow[MAXN];

// Fast modular exponentiation
long long mod_pow(long long base, long long exp, long long mod) {
    long long res = 1;
    while (exp) {
        if (exp & 1) res = res * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return res;
}

// Precompute powers and inverses
void INIT() {
    p_pow[0] = inv_p_pow[0] = 1;
    long long inverse = mod_pow(P, M - 2, M);
    for (int i = 1; i < MAXN; i++) {
        p_pow[i] = 1LL * p_pow[i - 1] * P % M;
        inv_p_pow[i] = inv_p_pow[i - 1] * inverse % M;
    }
}


const int N = 100005;
const int LOG = 17;
vector<int> adj[N];
int up[N][LOG];
int h1[N][LOG],h2[N][LOG];
int lvl[N];
int ch[N];

void init(int n){
    for (int i = 0; i < n; ++i) {
        adj[i].clear();
        lvl[i] = 0;
        for (int j = 0; j < LOG; ++j) {
            up[i][j] = 0;
            h1[i][j] = 0;
            h2[i][j] = 0;
        }
    }
}

void dfs(int v,int p){
    vector<pair<int,int>> st = {{v,p}};
    while (!st.empty()) {
        auto [u,par] = st.back();
        st.pop_back();
        for (int to : adj[u]) {
            if (to == par) continue;
            lvl[to] = lvl[u] + 1;
            up[to][0] = u;
            h1[to][0] = h2[to][0] = ch[to];
            for (int j = 1; j < LOG; j++) {
                int mid = up[to][j - 1], power = p_pow[1 << (j - 1)];
                up[to][j] = up[mid][j - 1];
                h1[to][j] = (h1[to][j - 1] + 1LL * h1[mid][j - 1] * power) % M;
                h2[to][j] = (1LL * h2[to][j - 1] * power + h2[mid][j - 1]) % M;
            }
            st.push_back({to,u});
        }
    }
}

void build(int root = 0){
    lvl[root] = 0;
    up[root][0] = root;
    h1[root][0] = h2[root][0] = 0;
    for (int j = 1; j < LOG; ++j) {
            up[root][j] = root;
            h1[root][j] = h2[root][j] = 0;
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

int get(int u,int v){
    int lc = lca(u,v);
    int dif1 = lvl[u] - lvl[lc];
    int dif2 = lvl[v] - lvl[lc];
 
    pair<int,int> res = make_pair(0,0);
    int c1 = 0;
    for(int j = LOG-1 ; j >= 0 ; j--){
        if ((dif1 >> j) & 1) {
                res.first = (res.first +  1LL * h1[u][j] * p_pow[c1])%M;
                u = up[u][j]; c1+=(1<<j);
            }
        if ((dif2 >> j) & 1) {
                res.second = (1LL * res.second * p_pow[(1<<j)] + h2[v][j])%M;
                v = up[v][j];
        }
    }
  
    return (res.first + 1LL * ch[lc] * p_pow[dif1] + 1LL * res.second * p_pow[dif1+1] )%M;
}

int find_node(int u,int v,int idx,int lc){
    int uc = lvl[u] - lvl[lc];
    int vc = lvl[v] - lvl[lc];
    if(idx < 0 || idx > uc + vc) return -1;
    if(idx <= uc) return get_kth(u,idx);
    return get_kth(v,vc-(idx-uc));
}

// Probabilistic palindrome test on the inclusive u -> v vertex sequence.
bool is_palindrome(int u,int v){ return get(u,v) == get(v,u); }
