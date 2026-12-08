// EXTRA | Active nodes within radius / sum of distances. Build O(n log^2 n), toggle and radius count O(log^2 n), sum O(log n). Space O(n log n). Nonnegative weights.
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

// path[x]: centroid, distance, globally unique branch (-1 for centroid itself).
vector<array<ll,3>> path[N];
// Sorted compressed coordinates for whole components and individual branches.
vector<ll> vals[N], subvals[N];
// Fenwick trees store active-node frequencies at compressed distances.
vector<int> bit[N], subbit[N];
// Sum of centroid-relative distances of active nodes, whole/branch.
ll sum[N], subsum[N];
// Active-node counts and next unused global branch ID.
int cnt[N], subcnt[N], branches = 0;
bool color[N];

// Save (centroid, weighted distance, branch ID) for each node in this branch.
// Also collect all distances that may later be inserted into the Fenwick trees.
// Time: O(b) for b branch nodes; O(b) appended records at this level.
void add(int x,int p,int cen,ll d,int b){
    path[x].push_back({cen,d,b});
    vals[cen].push_back(d);
    subvals[b].push_back(d);
    for(auto &[it,w] : g[x]) if(it != p && !del[it]){
        add(it,x,cen,d+w,b);
    }
}

// Build centroid ancestor records and assign globally unique IDs to branches.
// The centroid itself has branch=-1; each other node has its own branch at this level.
// There are n-1 branch IDs across the whole decomposition (one per centroid-tree edge).
// Time: O(n log n), space O(n log n), before coordinate compression.
void decompose(int x){
    int size = get_size(x,-1);
    int cent = get_centroid(x,-1,size);
    // calc answer for this centroid
    path[cent].push_back({cent,0,-1});
    vals[cent].push_back(0);
    for(auto &[it,w] : g[cent]) if(!del[it]){
        add(it,cent,cent,w,branches++);
    }
    // decompose for next centroid
    del[cent] = true;
    for(auto &[it,w] : g[cent]) if(!del[it]){
        decompose(it);
    }
}

// Sort/deduplicate possible distances and allocate an initially empty Fenwick tree.
// Coordinate compression preserves distance ordering, even for large weights.
// Time: O(t log(t+1)) for t input distances; O(t) space.
void init_bit(vector<ll>&v,vector<int>&b){
    sort(v.begin(),v.end());
    v.erase(unique(v.begin(),v.end()),v.end());
    b.assign(v.size()+1,0);
}
// Build once after loading a 0-based weighted tree; all nodes start inactive.
// Compress both whole-component and individual-branch distance coordinates.
// Time: O(n log^2 n), space O(n log n). Use this instead of decompose() directly.
void init(int n,int root = 0){
    decompose(root);
    for(int i = 0;i < n;i++) init_bit(vals[i],bit[i]);
    for(int i = 0;i < branches;i++) init_bit(subvals[i],subbit[i]);
}
// Add delta to a zero-based compressed index i; internally use 1-based BIT indices.
// Time: O(log(t+1)) for t compressed coordinates; O(1) extra space.
void bit_add(vector<int>&b,int i,int delta){
    for(i++;i < (int)b.size();i += i&-i) b[i] += delta;
}
// Return the sum of the first i compressed positions (indices [0,i)).
// Passing upper_bound()-begin() counts all distances <= a threshold.
// Time: O(log(t+1)), O(1) extra space.
int bit_query(vector<int>&b,int i){
    int res = 0;
    for(;i > 0;i -= i&-i) res += b[i];
    return res;
}
// Activate/deactivate x and update each centroid's count and distance sum.
// Update its branch data as well, so future queries can subtract same-branch nodes.
// Time: O(log^2 n) from binary searches and Fenwick updates at O(log n) ancestors.
void toggle(int x){
    int delta = color[x] ? -1 : 1;
    for(auto [c,d,b] : path[x]){
        bit_add(bit[c],lower_bound(vals[c].begin(),vals[c].end(),d)-vals[c].begin(),delta);
        cnt[c] += delta; sum[c] += d*delta;
        // The centroid itself belongs to no branch; no subtraction needed.
        if(b == -1) continue;
        bit_add(subbit[b],lower_bound(subvals[b].begin(),subvals[b].end(),d)-subvals[b].begin(),delta);
        subcnt[b] += delta; subsum[b] += d*delta;
    }
    color[x] ^= 1;
}
// Count active vertices y with dist(x,y)<=k, including x if active and k>=0.
// For every ancestor, query distances <= k-d in the whole component, then
// subtract the same query in x's branch (if any). Every active vertex is counted
// only at its separating centroid. Nonnegative weights justify skipping d>k.
// Time: O(log^2 n); O(1) extra space.
int query(int x,ll k){
    int res = 0;
    for(auto [c,d,b] : path[x]){
        if(d > k) continue;
        res += bit_query(bit[c],upper_bound(vals[c].begin(),vals[c].end(),k-d)-vals[c].begin());
        // The centroid itself belongs to no branch; no subtraction needed.
        if(b == -1) continue;
        res -= bit_query(subbit[b],upper_bound(subvals[b].begin(),subvals[b].end(),k-d)-subvals[b].begin());
    }
    return res;
}
// Return the sum of actual distances from x to all active vertices.
// For each ancestor use sum[c]+d*cnt[c], subtract the same expression for x's
// branch; this removes detour terms and counts each active vertex exactly once.
// Time: O(log n); O(1) extra space. All distance sums must fit in ll.
ll query_sum(int x){
    ll res = 0;
    for(auto [c,d,b] : path[x]){
        res += sum[c] + d*cnt[c];
        if(b != -1) res -= subsum[b] + d*subcnt[b];
    }
    return res;
}
