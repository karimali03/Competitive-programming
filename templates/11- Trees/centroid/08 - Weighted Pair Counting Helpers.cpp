// EXTRA | Use with all-minus-subtree. Sorted distances, O(m log m) time.
#include <bits/stdc++.h>
using namespace std;
#define ll long long

// v must be sorted. Counts distinct unordered pairs, no /2 needed.
// Count distinct unordered index pairs in a sorted array with sum <= k.
// If v[l]+v[r]<=k, every index between l+1 and r pairs with l: add r-l.
// Otherwise decrease r. This handles duplicates and negative values.
// __int128 avoids overflow when adding two ll values.
// Time: O(t), extra space O(1), t=v.size(); caller must sort first.
ll countLE(const vector<ll>&v,ll k){
    int l = 0,r = (int)v.size()-1;
    ll ans = 0;
    while(l < r){
        if((__int128)v[l]+v[r] <= k){
            // All pairs (l,j) with l<j<=r satisfy the bound.
            ans += r-l;
            l++;
        }else r--;
    }
    return ans;
}
// Count distinct unordered index pairs with sum in inclusive range [l,r].
// Sort a copy, then subtract countLE(l-1) from countLE(r).
// LLONG_MIN is handled separately to avoid underflow in l-1.
// Time: O(t log(t+1)), extra space O(t) for the copied vector.
ll countPairs(vector<ll> v,ll l,ll r){
    if(l > r) return 0;
    sort(v.begin(),v.end());
    return countLE(v,r) - (l == LLONG_MIN ? 0 : countLE(v,l-1));
}
