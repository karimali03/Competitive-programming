/*
   sack on tree N log N * u, where u is the time taken to update the global data structure.
   used to answer queries on subtrees of a tree.
*/
const int N = 200005;
int sz[N] , big[N];
vector<int>g[N];
int color[N];
// Global data structure (e.g., frequency array, max variables)
int freq[N]{}, colors_at_freq[N + 1]{};
ll sum[N + 1]{};
int mx = 0;
// answer
ll ans[N];
// preprocess the tree to compute sizes and identify big children 
void pre(int x,int p){
    sz[x] = 1;
    big[x] = -1;
    for(auto &y : g[x]) if(y != p){
        pre(y,x);
        sz[x] += sz[y];
        if( big[x] == -1 || sz[y] > sz[big[x]]) big[x] = y;
    }
}

void upd(int x,int d){
    int cl = color[x];
    int old = freq[cl], now = old + d;
    if (old > 0) {
        --colors_at_freq[old];
        sum[old] -= cl;
    }
    freq[cl] = now;
    if (now > 0) {
        ++colors_at_freq[now];
        sum[now] += cl;
    }
    if (now > mx) mx = now;
    else if (mx > 0 && colors_at_freq[mx] == 0) --mx;
}

// add or remove the contribution of a subtree rooted at 'x' to the global data structure
void add(int x,int p,int d){
    upd(x,d);
    for(auto &it : g[x]) if(it != p){
        add(it,x,d);
    }
}

void sack(int x,int p,int keep){
    // add and remove light nodes
    for(auto &it : g[x]) if(it != p && big[x] != it) sack(it,x,0);
    // add big child
    if(~big[x]) sack(big[x],x,1);
    // add myself
    upd(x,1);
    // add light nodes
    for(auto &it : g[x]) if(it != p && big[x] != it) add(it,x,1);
    // answer queries
    ans[x] = sum[mx];
    // remove if required
    if(!keep) add(x,p,-1);
}

// Color IDs are their scores, in [0,N). Initially the frequency state is empty.
// Computes ans for this root and leaves the frequency state empty for a rebuild.
void build_sack(int root){
    pre(root,-1);
    sack(root,-1,0);
}
