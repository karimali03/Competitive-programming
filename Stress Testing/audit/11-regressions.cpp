#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vi vector<int>
#define vii vector<vi>
#define f(i,a,b) for(int i=a;i<b;++i)

namespace weighted {
#include "LCA/lca weight.cpp"
}
namespace hash_path {
#include "LCA/lca string.cpp"
}
namespace sums {
#include "sum subtree.cpp"
}
namespace colors {
#include "sack.cpp"
}
namespace counts {
#include "dp reroot.cpp"
}

signed main(signed argc,char **argv){
    if(argc!=2) return 2;
    string test=argv[1];
    if(test=="lifting"){
        constexpr int n=(1<<17)+2;
        for(int u=1; u<n; ++u){
            weighted::adj[u-1].push_back({u,0});
            weighted::adj[u].push_back({u-1,0});
        }
        weighted::build();
        int got=weighted::get_kth(n-1,1<<17);
        cout << "expected ancestor 1, got " << got << '\n';
        return got!=1;
    }
    if(test=="lca_sum"){
        for(int u=1; u<3; ++u){
            weighted::adj[u-1].push_back({u,1500000000});
            weighted::adj[u].push_back({u-1,1500000000});
        }
        weighted::build();
        long long got=weighted::get_dist(0,2);
        cout << "expected path sum 3000000000, got " << got << '\n';
        return got!=3000000000LL;
    }
    if(test=="hash"){
        hash_path::INIT();
        long long expected=1;
        for(int i=0; i<=7; ++i){
            if(hash_path::p_pow[i]!=expected){
                cout << "power " << i << " expected " << expected << ", got " << hash_path::p_pow[i] << '\n';
                return 1;
            }
            expected=expected*hash_path::P%hash_path::M;
        }
        return 0;
    }
    if(test=="sums"){
        sums::n=3;
        for(int u=1; u<3; ++u){
            sums::adj[0].push_back({u,1500000000});
            sums::adj[u].push_back({0,1500000000});
        }
        sums::rec(0,-1);
        long long got=sums::dp1[0];
        cout << "expected subtree sum 3000000000, got " << got << '\n';
        return got!=3000000000LL;
    }
    if(test=="color_zero"){
        colors::color[0]=0; colors::color[1]=1;
        colors::upd(0,1); colors::upd(1,1); colors::upd(1,-1);
        cout << "expected max frequency 1, got " << colors::mx << '\n';
        return colors::mx!=1;
    }
    if(test=="sack_capacity"){
        for(int u=0; u<colors::N; ++u) colors::color[u]=1;
        for(int u=1; u<colors::N; ++u){
            colors::g[0].push_back(u);
            colors::g[u].push_back(0);
        }
        colors::pre(0,-1);
        colors::sack(0,-1,0);
        cout << "expected monochromatic answer 1, got " << colors::ans[0] << '\n';
        return colors::ans[0]!=1;
    }
    if(test=="reroot_output"){
        istringstream input("1 1\n");
        ostringstream output;
        auto *saved_input=cin.rdbuf(input.rdbuf());
        auto *saved_output=cout.rdbuf(output.rdbuf());
        counts::solve(1);
        cin.rdbuf(saved_input); cout.rdbuf(saved_output);
        cout << "expected output 0, got " << quoted(output.str()) << '\n';
        return output.str()!="0\n";
    }
    return 2;
}
