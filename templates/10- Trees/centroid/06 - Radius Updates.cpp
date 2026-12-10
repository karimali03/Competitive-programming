// Gym 100633D | Build O(n log n), update O(log n) amortized, query O(log n log(q+1)). Space O((n+q) log n). Nonnegative weights.
#include <bits/stdc++.h>
using namespace std;
#define ll long long

const int N = 200005;
vector<pair<int,ll>> g[N];
int sz[N];
bool del[N];


int get_size(int u,int p){
    sz[u] = 1;
    for(auto &[it,w] : g[u]) if(it != p && !del[it]){
        sz[u] += get_size(it,u);
    }
    return sz[u];
}

int get_centroid(int u,int p,int tot){
    for(auto &[it,w] : g[u]) if(it != p && !del[it]){
        if(sz[it] * 2 > tot) return get_centroid(it,u,tot);
    }
    return u;
}

// path[x] contains (centroid ancestor, weighted distance from x).
vector<pair<int,ll>> path[N];

// Save weighted original-tree distances to centroid cen for this branch.
// Time: O(b) for b branch nodes; O(b) appended records at this level.
void add(int x,int p,int cen,ll d){
    path[x].push_back({cen,d});
    for(auto &[it,w] : g[x]) if(it != p && !del[it]){
        add(it,x,cen,d+w);
    }
}
vector<array<ll,3>> res[N]; // remaining distance, color, timestamp
// Monotonically increasing update timestamp; 0 means no update.
int qn = 0;

// Precompute all centroid ancestors and weighted distances before updates.
// Time: O(n log n), space O(n log n) for saved paths.
void decompose(int x){
    int size = get_size(x,-1);
    int cent = get_centroid(x,-1,size);
    // calc answer for this centroid
    path[cent].push_back({cent,0});
    for(auto &[it,w] : g[cent]) if(!del[it]){
        add(it,cent,cent,w);
    }
    // decompose for next centroid
    del[cent] = true;
    for(auto &[it,w] : g[cent]) if(!del[it]){
        decompose(it);
    }
}

// Insert a timestamped paint at centroid x with remaining radius dis.
// A newer update with >= the old radius covers every node the old one covered;
// pop those dominated updates. Radii remain strictly decreasing, times increasing.
// Time: O(1) amortized per insertion (each entry is popped at most once);
// worst case O(s+1) for a stack containing s previous entries.
void add(int x,ll dis,int color){
    // Newer and at least as wide means the old paint can never win again.
    while(!res[x].empty() && res[x].back()[0] <= dis) res[x].pop_back();
    res[x].push_back({dis,color,qn});
}
// Find the newest stored paint whose remaining radius is >= dis.
// Binary search the rightmost feasible entry in the decreasing-radius stack.
// Return (color,timestamp), or (0,0) if no paint reaches this distance.
// Time: O(log(s+1)+1) for a stack of s entries.
pair<int,int> check(int cen,ll dis){
    int l = 0,r = (int)res[cen].size()-1;
    int ans = 0, idx = 0;
    while(l <= r){
        int m = l + (r-l)/2;
        if(res[cen][m][0] < dis){
            r = m-1;
        }else{
            l = m+1;
            ans = res[cen][m][1]; idx = res[cen][m][2];
        }
    }
    return {ans,idx};
}
// Paint every vertex within weighted distance d of v using color c.
// At ancestor a, the remaining radius is d-dist(v,a); skip negative radii.
// Nonnegative weights guarantee no false hits via detours, and each truly
// covered node has an exact split at a common separating centroid.
// Time: O(log n) amortized across updates, not worst-case per update.
void update(int v,ll d,int c){
    qn++;
    for(auto &[a,b] : path[v]){
        // The update cannot reach this ancestor via v.
        if(b > d) continue;
        add(a,d-b,c);
    }
}
// Return the most recent color reaching v, or initial color 0.
// Check each centroid ancestor, then compare timestamps (not colors or radii).
// Time: O(log n * log(q+1)) for q>=1 updates; O(log n) if there are none.
// Total storage: O((n+q) log n) for paths and retained update entries.
int query(int v){
    int ans = 0, idx = 0;
    for(auto &[a,b] : path[v]){
        auto ret = check(a,b);
        // Compare update times across different centroid ancestors.
        if(ret.second > idx){
            idx = ret.second; ans = ret.first;
        }
    }
    return ans;
}
