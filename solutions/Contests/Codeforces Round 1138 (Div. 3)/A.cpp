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


void calc2(){
    cout<<"2 1 2"<<endl;
    int q; cin>>q;
    while(q--){
        int m; cin>>m;
        vi v(m); cin>>v;
        cout<<v<<endl;
    }
}

void calc3(){
    cout<<"2 1 1 2"<<endl;
    int q; cin>>q;
    while(q--){
        int m; cin>>m;
        vi v(m); cin>>v;
        int k = 0;
        vi res(m);
        while(v[k] != 2) k++;
        res[k] = 3;
        for(int i = k-1 ; i >= 0 ; i--){
            if(res[i+1] == 3) res[i] = 2;
            else if(res[i+1] == 2) res[i] = 1;
            else res[i] = 2;
        }
        for(int i = k+1 ; i < m ; i++){
            if(res[i-1] == 3) res[i] = 2;
            else if(res[i-1] == 1) res[i] = 2;
            else if(v[i] == 2) res[i] = 3;
            else res[i] = 1;
        }
        cout<<res<<endl;
    }
}


void calc4(){
    cout<<"2 1 1 2 2"<<endl;
    int q; cin>>q;
    while(q--){
        int m; cin>>m;
        vi v(m); cin>>v;
        int k = 0;
        vi res(m);
        while(v[k] == v[k+1]) k++;
        res[k] = (v[k] == 1 ? 2 : 3);
        res[k+1] = (v[k+1] == 1 ? 2 : 3);
        for(int i = k-1 ; i >= 0 ; i--){
            if(res[i+1] == 2) res[i] = 1;
            else if(res[i+1] == 3) res[i] = 4;
            else if(res[i+1] == 1) res[i] = 2;
            else res[i] = 3;
        }
        for(int i = k+2 ; i < m ; i++){
            if(res[i-1] == 1) res[i] = 2;
            else if(res[i-1] == 4) res[i] = 3;
            else if(res[i-1] == 2 && v[i] == 1) res[i] = 1;
            else if(res[i-1] == 2 && v[i] == 2) res[i] = 3;
            else if(res[i-1] == 3 && v[i] == 2) res[i] = 4;
            else res[i] = 2;
        }
        cout<<res<<endl;
    }
}

void solve(int test_case) {
    int n; cin>>n;
    if(n == 2){
        calc2(); return;
    }else if(n == 3){
        calc3(); return;
    }else if(n == 4){
        calc4();return;
    }
    vi v(n);
    cout<<3<<" ";
    for(int i = 0; i < n ; i++){
        v[i] = i%3 + 1;
        cout<<v[i]<<" ";
    }
    cout<<endl;
    int q; cin>>q;
    set<pair<int,int>>l,r;
    r.insert({1,2}); r.insert({2,3}); r.insert({3,1});
    l.insert({2,1}); l.insert({3,2}); l.insert({1,3});
    while(q--){
        int m; cin>>m;
        vi cur(m);
        for(int i = 0;i < m; i++) cin>>cur[i];
        int pos = 0;
        int mn = 0,mx = 0;
        for(int i = 1 ; i < m ; i++){
            auto pr = make_pair(cur[i-1],cur[i]);
            if(l.count(pr)) pos--;
            else pos++;
            mn = min(mn , pos);
            mx = max(mx , pos);
        }
        pos = -mn + 1;
        cout<<pos<<" ";
        for(int i = 1 ; i < m ; i++){
            auto pr = make_pair(cur[i-1],cur[i]);
            if(l.count(pr)) pos--;
            else pos++;
            cout<<pos<<" ";
        }
        cout<<endl;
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