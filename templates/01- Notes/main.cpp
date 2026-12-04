#include <bits/stdc++.h>
using namespace std;

#define ln "\n"
#define ll long long
#define ld long double
#define ull unsigned long long
#define vec vector
#define vi vector<int>
#define vii vector<vector<int>>
#define viii vector<vector<vector<int>>>
#define f(i, a, b) for(int i = a; i < b; i++)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define co(x) __builtin_popcountll(x)
// Interpret values as 64-bit unsigned words. Both counts are 64 for zero.
constexpr int trailing_zeros64(ull x) { return x ? __builtin_ctzll(x) : 64; }
constexpr int leading_zeros64(ull x) { return x ? __builtin_clzll(x) : 64; }
#define ctz(x) trailing_zeros64(x)
#define clz(x) leading_zeros64(x)
#define PI acos(-1)
#define int long long


void solve() {
    
}

// Main
signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    if (!(cin >> t) || t < 0) return 0;
    while (t-- > 0) solve();

    return 0;
}
