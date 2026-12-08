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

#define Hash pair<int,int>
const int M1 = 1e9+7,M2 = 1e9+9;
const int B1 = 257, B2 = 313;
vector<string> read(){
    int n; cin>>n;
    vector<string> s(n);
    for(int i=0;i<n;i++) cin>>s[i];
    return s;
}
string BASE;
void solve(int test_case) {
    for(int i=0;i<26;i++) BASE.push_back('a'+i);
    for(int i=0;i<26;i++) BASE.push_back('A'+i);

    auto s = read();
    int n = s.size();
    vector<Hash>hs;
    auto add = [](char c,Hash &h){
        int x = c+1;
        h.first = (h.first * B1 + x) % M1;
        h.second = (h.second * B2 + x) % M2;
    };
    int idx = 0;
    map<char,int>mp;
    auto add_token = [&](string tk,Hash &h){
        if((int)tk.size() == 1 && isalpha((char)tk[0])){
            // variable
            if(!mp.count(tk[0])) mp[tk[0]] = idx++;
            add(BASE[mp[tk[0]]],h);
        }else{
            for(auto &it : tk) add(it,h);
        }
        add(' ',h);
    };
    for(int l = 0 ; l < n ; l++){
        Hash cur = {0,0};
        mp.clear(); idx = 0;
        for(int r = l ; r < n ; r++){
            add_token(s[r],cur);
            hs.push_back(cur);
        }
    }
    sort(all(hs));
    hs.erase(unique(all(hs)),hs.end());
    int q; cin>>q;
    while(q--){
        auto x = read();
        Hash xh = {0,0};
        mp.clear(); idx = 0;
        for(auto &it : x) add_token(it,xh);
        if(binary_search(all(hs),xh)) cout<<"yes\n";
        else cout<<"no\n";
    }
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