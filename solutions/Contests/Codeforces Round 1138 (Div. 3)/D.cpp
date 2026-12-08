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
const int M = 15;
int F[M][M][M];
vector<int> to[M][M][M];
void solve(int test_case) {
    int n,m; cin>>n>>m;
    for(int i = 0;i < m ; i++){
        for(int j = 0;j  < m ; j++){
            for(int k = 0;k < m ; k++){
                cin>>F[i][j][k]; F[i][j][k]--;
                to[i][j][F[i][j][k]].push_back(k);
            }
        }
    }

    vi s(n); 
    for(int i = 0;i < n ; i++){
        cin>>s[i]; s[i]--;
    }
    viii dp(n,vii(m,vi(m,-1)));
    function<int(int,int,int,int,int)> rec = [&](int i,int x,int y,int a,int b) -> int{
        if(i == n){
            return (x == a) && (y == b);
        }
        int &ret = dp[i][x][y];
        if(~ret) return ret;
        ret = 0;
        for(auto &it : to[x][y][s[i]]){
            ret |= rec(i+1,y,it,a,b);
        }
        return ret;
    };
    int ans = 0;
    for(int i = 0;i < m ; i++){
        for(int j = 0;j < m ; j++){
            dp.assign(n,vii(m,vi(m,-1)));
            ans |= rec(0,i,j,i,j);
        }
    }
    if(ans) cout<<"yes\n";
    else cout<<"no\n";
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t = 1;
   
    for (int i = 1; i <= t; i++) {
        solve(i);
    }

    return 0;
}