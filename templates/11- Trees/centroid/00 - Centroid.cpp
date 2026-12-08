// Basic centroid decomposition. O(n log n) time, O(n) memory.
#include <bits/stdc++.h>
using namespace std;
#define ll long long

const int N = 200005;
vector<int> g[N];
int sz[N];
// True after a vertex has been selected as a centroid and removed.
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


void decompose(int x){
    int size = get_size(x,-1);
    int cent = get_centroid(x,-1,size);
    // calc answer for this centroid
    // process paths through cent
    // clear temporary data structures
    // decompose for next centroid
    del[cent] = true;
    for(auto &it : g[cent]) if(!del[it]){
        decompose(it);
    }
}
