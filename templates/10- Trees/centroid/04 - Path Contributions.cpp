// CF 914E | Remove, query, restore + propagate. O(20*n log n) time, O(n+2^20) memory. Letters a..t.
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

string s;
// Frequency table of centroid-exclusive masks for available endpoints.
int cnt[1<<20];
// res: temporary endpoint/subtree contributions; ans: final counts per vertex.
ll res[N], ans[N];

// Insert/remove masks for all endpoints in one branch (delta=+1/-1).
// msk is the XOR of letter bits on the path so far, excluding the centroid.
// Each bit records whether the corresponding letter appears an odd number of times.
// Time: O(b) for b branch nodes; recursive stack O(b) worst case.
void add(int x,int p,int msk,int delta){
    msk = msk ^ (1 << (s[x]-'a'));
    cnt[msk] += delta;
    for(auto &it : g[x]) if(it != p && !del[it]){
        add(it,x,msk,delta);
    }
}
// Find the number of compatible endpoints for every node x in this branch.
// cent is the centroid LETTER BIT, not its vertex ID; msk excludes that bit.
// For an outside endpoint with mask q, the full path mask is tag XOR q.
// A palindrome permutation requires zero or one set bit. Query tag and its
// 20 single-bit flips. c counts valid paths ending at the centroid itself.
// Call only after removing the entire current branch from cnt[].
// Time: O(B*b), B=20, for a branch of b nodes.
void calc(int x,int p,int cent,int msk,ll &c){
    msk = msk ^ (1 << (s[x]-'a'));
    int tag = msk ^ cent;
    res[x] = cnt[tag];
    if(__builtin_popcount(tag) <= 1) c++;
    for(int i = 0;i < 20;i++) res[x] += cnt[tag ^ (1 << i)];
    for(auto &it : g[x]) if(it != p && !del[it]){
        calc(it,x,cent,msk,c);
    }
}
// Postorder DFS: convert endpoint counts res[] to counts of paths through nodes.
// Every path from a descendant towards the centroid passes through u, so add
// child contributions to res[u], then add that subtotal to the global ans[u].
// Stop at the branch root; the centroid is accounted for separately.
// Time: O(b) for b branch nodes; stack O(b) worst case.
ll prop(int u,int p){
    for(auto &it : g[u]) if(it != p && !del[it]){
        res[u] += prop(it,u);
    }
    ans[u] += res[u];
    return res[u];
}

// Count palindrome-permutable paths through every vertex (letters a..t).
// Insert all masks; remove/query/propagate/restore each branch independently.
// Cross-branch paths contribute twice to tot, centroid-endpoint paths once.
// Add c (direct paths) before dividing by two; +1 counts the singleton centroid.
// Clear all inserted masks before recursing. res[] is overwritten by calc().
// Time: O(B*m) local work, O(B*n log n) overall; O(n+2^B) space, B=20.
void decompose(int x){
    int size = get_size(x,-1);
    int cent = get_centroid(x,-1,size);
    // calc answer for this centroid
    // Empty half-path represents the centroid endpoint.
    cnt[0] = 1;
    int msk = (1 << (s[cent]-'a'));
    for(auto &it : g[cent]) if(!del[it]){
        add(it,cent,0,1);
    }
    ll tot = 0, c = 0;
    for(auto &it : g[cent]) if(!del[it]){
        // Exclude partners from the current branch.
        add(it,cent,0,-1);
        calc(it,cent,msk,0,c);
        tot += prop(it,cent);
        add(it,cent,0,1);
    }
    // tot=2*cross+direct; c=direct. Add the singleton path.
    ans[cent] += (tot + c) / 2 + 1;
    // clear datastructure for next centroid
    for(auto &it : g[cent]) if(!del[it]){
        // Exclude partners from the current branch.
        add(it,cent,0,-1);
    }
    // Remove the centroid seed; do not clear all 2^20 slots at every level.
    cnt[0] = 0;
    // decompose for next centroid
    del[cent] = true;
    for(auto &it : g[cent]) if(!del[it]){
        decompose(it);
    }
}
