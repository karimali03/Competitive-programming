const int N = 200005;
// Build O(n) on a 0-based tree. dp1 is the sum to descendants, dp2 to the
// remaining vertices. Their sum is the answer. Signed edge weights are allowed.
int cnt[N];
long long dp1[N],dp2[N];
vector<pair<int,int>>adj[N];
int n;
void rec(int u,int p){
    cnt[u] = 1;
    dp1[u] = 0;
    for(auto [it,w] : adj[u]){
        if(it == p) continue;
        rec(it,u);
        dp1[u] += 1LL * w * cnt[it] + dp1[it];
        cnt[u]+=cnt[it];
    }
}

void rec2(int u, int p) {
    for (auto [v, w] : adj[u]) {
        if (v == p) continue;
        dp2[v] = dp2[u] + dp1[u] - (dp1[v] + 1LL * cnt[v] * w) + 1LL * (n - cnt[v]) * w;

        rec2(v, u);
    }
}
void build_subtree_distances(int root){
    rec(root,-1);
    dp2[root] = 0;
    rec2(root,-1);
}

void init(){
    for (int i = 0; i < n; i++) {
        adj[i].clear();
        dp1[i] = dp2[i] = 0;
        cnt[i] = 0;
    }
}
