// CSES 2080 | Query before add. O(n log n) time, O(n) memory.
#include <bits/stdc++.h>
using namespace std;
#define ll long long

const int N = 200005;
vector<int> g[N];
int sz[N];
bool del[N];


int get_size(int u,int p){
    sz[u] = 1;
    for(auto &it : g[u]) if(it != p && !del[it]){
        sz[u] += get_size(it,u);
    }
    return sz[u];
}

int get_centroid(int u,int p,int tot){
    for(auto &it : g[u]) if(it != p && !del[it]){
        if(sz[it] * 2 > tot) return get_centroid(it,u,tot);
    }
    return u;
}

// Depth histogram of the centroid and already processed branches.
int cnt[N];
ll ans = 0;
int k;

// Insert (delta=1) or remove (delta=-1) the depths in one branch.
// d is the distance from the current centroid. cnt[d] counts inserted nodes.
// Prune d>k because deeper nodes cannot form a path of exactly k edges.
// Time: O(b) worst case for a branch with b nodes; O(1) work per visited node.
void add(int u,int p,int d,int delta){
    if(d > k) return;
    cnt[d] += delta;
    for(auto &it : g[u]) if(it != p && !del[it]){
        add(it,u,d+1,delta);
    }
}
// Count pairs from this branch to already inserted branches or the centroid.
// A node at depth d needs a partner at depth k-d. Do not insert this branch yet.
// Time: O(b) worst case for a branch with b nodes.
void calc(int u,int p,int d){
    if(d > k) return;
    // Depth of a node never exceeds N-1.
    if(k-d < N) ans += cnt[k-d];
    for(auto &it : g[u]) if(it != p && !del[it]){
        calc(it,u,d+1);
    }
}

// Count unordered distinct-node paths of exactly k edges (k>=0).
// Seed depth zero for the centroid. Query an entire branch before inserting it.
// This excludes same-branch pairs and counts every cross-branch pair once.
// Time: O(m) local work, O(n log n) total; O(n) space.
void decompose(int x){
    int size = get_size(x,-1);
    int cent = get_centroid(x,-1,size);
    // calc answer for this centroid
    // Include paths whose other endpoint is the centroid.
    cnt[0] = 1;
    for(auto &it : g[cent]) if(!del[it]){
        // Query the whole branch before adding even one of its nodes.
        calc(it,cent,1);
        add(it,cent,1,1);
    }
    // clear datastructure for next centroid
    // Depths are <= size-1; clearing only this range keeps O(m) local work.
    memset(cnt,0,sizeof(int) * size);
    // decompose for next centroid
    del[cent] = true;
    for(auto &it : g[cent]) if(!del[it]){
        decompose(it);
    }
}
