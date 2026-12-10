// CF 293E | All minus each subtree, 2D dominance. O(n log^2 n) time, O(n) memory. Nonnegative weights.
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

int l;
ll W, ans = 0;

// Collect (edge count, total edge weight) from the centroid into cur.
// A path is valid only when both sums are within l and W.
// Prune if either limit is exceeded; this requires nonnegative edge weights.
// Time: O(b) worst case for a branch of b nodes; O(b) collected values/stack.
void add(int u,int p,int d,ll we,vector<pair<int,ll>>&cur){
    if(d > l || we > W) return;
    cur.push_back({d,we});
    for(auto &[it,w] : g[u]) if(it != p && !del[it]){
        add(it,u,d+1,we+w,cur);
    }
}

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

template <typename T>
using ordered_set = tree<T, null_type, less<T>,
    rb_tree_tag, tree_order_statistics_node_update>;

// Count unordered pairs of distinct indices with a1+a2<=x and b1+b2<=y.
// Transform each point (a,b) into the dominance query (x-a,y-b).
// Sort by first coordinate; sweep, inserting points whose first coordinate fits.
// The ordered set counts inserted second coordinates <= B; unique IDs keep duplicates.
// Remove valid self-pairs, then divide by two because queries count both orientations.
// Time: O(t log(t+1)), auxiliary space O(t), t = p.size().
ll countPairs(vector<pair<int,ll>> p,ll x,ll y){
    int n = p.size();
    vector<pair<ll,ll>> queries;
    for(auto [a,b] : p)
        queries.push_back({x-a,y-b});

    sort(p.begin(),p.end());
    sort(queries.begin(),queries.end());

    // Store (weight, unique point index) to support duplicate weights.
    ordered_set<pair<ll,int>> os;
    ll ans = 0;
    int j = 0;
    for(auto [A,B] : queries){
        while(j < n && p[j].first <= A){
            os.insert({p[j].second,j});
            j++;
        }
        // INT_MAX tie-break includes all points with weight exactly B.
        ans += os.order_of_key({B,INT_MAX});
    }
    // Remove self-pairs
    for(auto [a,b] : p){
        if(a <= x-a && b <= y-b) ans--;
    }
    return ans/2;
}

// Count paths with at most l edges and total weight at most W.
// Use all-minus-branch with the 2D dominance helper; seed centroid as (0,0).
// Time: O(m log(m+1)) local work, O(n log^2 n) overall; O(n) peak space.
// Assumes nonnegative edge weights and that sums fit in ll.
void decompose(int x){
    int size = get_size(x,-1);
    int cent = get_centroid(x,-1,size);
    // calc answer for this centroid
    vector<pair<int,ll>> d = {{0,0}};
    for(auto &[it,w] : g[cent]) if(!del[it]){
        vector<pair<int,ll>> cur;
        add(it,cent,1,w,cur);
        // Cancel pairs whose actual path need not pass through cent.
        ans -= countPairs(cur,l,W);
        for(auto &it : cur) d.push_back(it);
    }
    ans += countPairs(d,l,W);
    // decompose for next centroid
    del[cent] = true;
    for(auto &[it,w] : g[cent]) if(!del[it]){
        decompose(it);
    }
}
