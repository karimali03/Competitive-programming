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
#define int long long
#define YES cout<<"YES\n"
#define NO cout<<"NO\n"
#define NA cout<<"-1\n"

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
    int n; cin>>n;
    vii g(n); cin>>g;
    for(int i = 1 ;i < n ; i++){
        int x,y; cin>>x>>y; x--,y--;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    vi dp(n),sz(n);
    function<void(int,int)> dfs = [&](int x,int p){
        sz[x] = 1;
        int c1 = -1,c2 = -1,c3 = -1;
        for(auto &it : g[x]) if(it != p){
            dfs(it,x);
            if(c1 == -1 || sz[it] > sz[c1])  c3 = c2, c2 = c1, c1 = it;
            else if(c2 == -1 || sz[it] > sz[c2])  c3 = c2, c2 = it;
            else if(c3 == -1 || sz[it] > sz[c3])  c3 = it;
            sz[x] += sz[it];
        }
        if(x == 0){
            if(c1 != -1) dp[x] = dp[c1];
            if(c2 != -1) dp[x] = max(dp[x] , dp[c2]);
            if(c3 != -1) dp[x] = max(dp[x] , sz[c3]);
        }else{
            if(c1 != -1) dp[x] = dp[c1];
            if(c2 != -1) dp[x] = max(dp[x] , sz[c2]);
        }
    };
    dfs(0,-1);
    cout<<n-dp[0]<<ln;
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