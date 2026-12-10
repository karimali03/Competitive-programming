// CSES 2081 | All minus each subtree, dense depths + prefix sum. O(n log n) time, O(n) memory.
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

int k1,k2;
ll ans = 0;

// Collect depths of nodes in a single branch, excluding the centroid.
// Ignore depths > k2: they cannot pair with a nonnegative depth to reach the range.
// Time: O(b) worst case for a branch of b nodes; O(b) collected values/stack.
void add(int u,int p,int d,vector<int>&cur){
    if(d > k2) return;
    cur.push_back(d);
    for(auto &it : g[u]) if(it != p && !del[it]){
        add(it,u,d+1,cur);
    }
}
// Given depths v, count unordered distinct-index pairs with sum in [k1,k2].
// Build a histogram and prefix sums. For depth i, partners lie in [k1-i,k2-i].
// Clamp the range, subtract self-pairs, then divide the ordered count by two.
// Time: O(|v| + max(v)), space O(max(v)+1); empty input costs O(1).
// For these collected unweighted depths max(v) <= |v| (all depths are represented).
ll calc(vector<int>&v){
    if(v.empty()) return 0;
    int mx = *max_element(v.begin(),v.end());
    vector<int> frq(mx+1);
    for(auto &it : v) frq[it]++;
    vector<ll> pre(mx+1);
    for(int i = 0;i <= mx;i++){
        pre[i] = frq[i];
        if(i) pre[i] += pre[i-1];
    }
    ll ret = 0;
    for(int i = 0;i <= mx;i++){
        int l = max(0,k1-i), r = min(mx,k2-i);
        // Count partners with the required complementary depth.
        if(l <= r){
            ret += frq[i] * (pre[r] - (l ? pre[l-1] : 0));
            // Remove one self-pair per node at this depth, not all equal-depth pairs.
            if(i >= l && i <= r) ret -= frq[i];
        }
    }
    return ret/2;
}

// Count paths whose lengths are in [k1,k2], assuming 0<=k1<=k2.
// Count all pairs of centroid-relative depths, then subtract pairs in each branch.
// Same-branch sums may not be actual distances, but the identical artificial
// pairs cancel. Cross-branch sums equal actual distances.
// Time: O(m) local work, O(n log n) overall; O(n) peak auxiliary space.
void decompose(int x){
    int size = get_size(x,-1);
    int cent = get_centroid(x,-1,size);
    // calc answer for this centroid
    vector<int> d = {0};
    for(auto &it : g[cent]) if(!del[it]){
        vector<int> cur;
        add(it,cent,1,cur);
        // Remove artificial pairs entirely inside this branch.
        ans -= calc(cur);
        for(auto &it : cur) d.push_back(it);
    }
    // Include all branches and the centroid; same-branch terms cancel.
    ans += calc(d);
    // decompose for next centroid
    del[cent] = true;
    for(auto &it : g[cent]) if(!del[it]){
        decompose(it);
    }
}
