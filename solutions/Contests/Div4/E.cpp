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
#define ctz(x) __builtin_ctzll(x)
#define clz(x) __builtin_clzll(x)
#define PI acos(-1)
#define YES cout<<"YES\n"
#define NO cout<<"NO\n"
#define NA cout<<"-1\n"
#define int ll

template<typename T = int>
istream &operator>>(istream &in, vector<T> &v) {
    for (auto &x : v) in >> x;
    return in;
}

template<typename T = int>
ostream &operator<<(ostream &out, const vector<T> &v) {
    for (const T &x : v) out << x << ' ';
    return out;
}

void solve(int test_case) {
    int n,k; cin>>n>>k;
    vi v(n); cin>>v;
    vi dp(n);
    dp[0] = 1;
    vi pre(n);
    pre[0] = 1;
    auto calc = [&](int idx){
        int ret = pre[idx-1];
        if(idx > k) ret -= pre[idx-k-1];
        return ret;
    };
    for(int i = 1 ;i  < n; i++){
        dp[i] = (1 + calc(i))&1;
        pre[i] = ( pre[i-1] + dp[i] ) &1;
    }
    int res = 0;
    for(int i = 0;i < n ; i++){
        res += ((dp[i] * v[i])&1);
        res &= 1;
    }
    if(res) cout<<"Alice\n";
    else cout<<"Bob\n";
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int t = 1;
    cin >> t;
    for (int i = 1; i <= t; i++) {
        solve(i);
    }

    return 0;
}