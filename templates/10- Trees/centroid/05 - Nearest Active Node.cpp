// SPOJ QTREE5 | Build O(n log n), toggle O(log^2 n), query O(log n). Space O(n log n).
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

// path[x] contains (centroid ancestor, distance from x), including (x,0).
vector<pair<int,int>> path[N];

// Store (centroid ancestor, distance in edges) for each node in this branch.
// Called once per branch per decomposition level; distances use the original tree.
// Time: O(b) for b branch nodes; O(b) appended records at this level.
void add(int x,int p,int cen,int d){
    path[x].push_back({cen,d});
    for(auto &it : g[x]) if(it != p && !del[it]){
        add(it,x,cen,d+1);
    }
}
bool color[N];
// st[c] stores distances from c to active nodes with c in their ancestor list.
multiset<int> st[N];

// Build every node's list of centroid ancestors and original-tree distances.
// Add the centroid itself with distance zero; recurse after saving all records.
// After this build all del[] entries are true; online operations use path[] only.
// Time: O(n log n), space O(n log n) for saved paths and DFS stack.
void decompose(int x){
    int size = get_size(x,-1);
    int cent = get_centroid(x,-1,size);
    // calc answer for this centroid
    path[cent].push_back({cent,0});
    for(auto &it : g[cent]) if(!del[it]){
        add(it,cent,cent,1);
    }
    // decompose for next centroid
    del[cent] = true;
    for(auto &it : g[cent]) if(!del[it]){
        decompose(it);
    }
}

// Flip node x between inactive and active (all nodes initially inactive).
// For each ancestor a, insert/remove exactly one copy of dist(x,a) in st[a].
// Erase by iterator: erase(value) would remove every equal distance.
// Time: O(log^2 n), one multiset operation per O(log n) ancestors.
void toggle(int x){
    if(color[x]){
        for(auto &[a,b] : path[x]){
            st[a].erase(st[a].find(b));
        }
    }else{
        for(auto &[a,b] : path[x]){
            st[a].insert(b);
        }
    }
    color[x] ^= 1;
}
// Return minimum distance from x to an active node, or -1 if none exist.
// For ancestor a, try dist(x,a)+minimum active distance stored at a.
// Every such detour is an upper bound; at the separating centroid it is exact.
// Thus taking the minimum works without excluding x's branch.
// Time: O(log n); multiset begin() is constant time.
int query(int x){
    int res = INT_MAX;
    for(auto &[a,b] : path[x]){
        if(!st[a].empty()) res = min(res,b + *st[a].begin());
    }
    return res == INT_MAX ? -1 : res;
}
