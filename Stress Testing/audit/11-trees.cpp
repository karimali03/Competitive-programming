#include <bits/stdc++.h>
using namespace std;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#define main repo_entry_point
namespace gen {
#include "../lib/trees/gen.cpp"
}
namespace brute {
#include "../lib/trees/brute.cpp"
}
#undef main
#pragma GCC diagnostic pop

#define main contest_entry_point
#define solve contest_solve
#include "../../templates/01- Notes/main.cpp"
#undef solve
#undef main
#ifndef TREE_WIDE
#undef int
#endif

namespace binary_lca {
#include "LCA/LCA.cpp"
}
namespace rmq_lca {
#include "LCA/LCA O(1).cpp"
}
namespace edge_lca {
#include "LCA/LCA edge weight.cpp"
}
namespace global_lca {
#include "LCA/lca weight.cpp"
}
namespace path_hash {
#include "LCA/lca string.cpp"
}
namespace node_hld {
#include "HLD.cpp"
}
namespace edge_hld {
#include "hld edge.cpp"
}
namespace distance_dp {
#include "sum subtree.cpp"
}
namespace subtree_counts {
#include "dp reroot.cpp"
}
namespace subtree_knapsack {
#include "merge subtrees.cpp"
}
namespace color_sack {
#include "sack.cpp"
}
#include "Virtual Tree.cpp"

long long checks = 0;
int current_seed = 0;
void check(bool valid, const char *what){
    ++checks;
    if(!valid){
        cerr << "Trees check failed at seed " << current_seed << ": " << what << '\n';
        abort();
    }
}

vi unfold(const pair<vector<pair<int,int>>,vector<pair<int,int>>> &sides, const vi &at){
    vi path;
    for(auto [l,r] : sides.first) for(int i=r; i>=l; --i) path.push_back(at[i]);
    for(auto it=sides.second.rbegin(); it!=sides.second.rend(); ++it)
        for(int i=it->first; i<=it->second; ++i) path.push_back(at[i]);
    return path;
}

void check_colors(const vii &g, int root, const vector<signed> &par, const vi &colors){
    color_sack::build_sack(root);
    for(int u=0; u<(int)g.size(); ++u){
        map<int,int> freq;
        for(signed v : brute::subtreeNodes(par,u+1)) ++freq[colors[v-1]];
        long long answer=0;
        int best=0;
        for(auto [c,count] : freq){
            if(count>best) answer=0,best=count;
            if(count==best) answer+=c;
        }
        check(color_sack::ans[u]==answer,"sack tied-color sum");
    }
    check(color_sack::mx==0 && color_sack::sum[0]==0,"sack scratch cleanup");
}

void check_virtual(node_hld::HLD &hld, const vi &marked,
                   const vector<signed> &par, const vector<signed> &dep){
    vi out(hld.in.size());
    for(int u=0; u<(int)out.size(); ++u) out[u]=hld.in[u]+hld.sz[u];
    auto [vs,edges]=virtual_tree(marked,hld.in,out,[&](int u,int v){
        return hld.lca(u,v);
    });
    set<int> closure(all(marked));
    for(int u : marked) for(int v : marked) closure.insert(brute::naiveLCA(par,dep,u+1,v+1)-1);
    check(set<int>(all(vs))==closure && vs.size()==closure.size(),"virtual tree LCA closure");
    set<pair<int,int>> expected;
    for(int v : closure){
        signed p=par[v+1];
        while(p && !closure.count(p-1)) p=par[p];
        if(p) expected.insert({p-1,v});
    }
    check(set<pair<int,int>>(all(edges))==expected && edges.size()==expected.size(),"virtual tree nearest ancestor arcs");
}

void check_subset_dp(const vii &g, int root, const vector<long long> &values, long long mod, int k){
    int n=g.size();
    vector<long long> counts(n), best(min(n,k)+1,LLONG_MIN);
    best[0]=0;
    for(unsigned mask=1; mask<(1u<<n); ++mask){
        unsigned reach=0;
        vi st={__builtin_ctz(mask)};
        while(!st.empty()){
            int u=st.back();
            st.pop_back();
            if(reach>>u&1) continue;
            reach|=1u<<u;
            for(int v : g[u]) if(mask>>v&1) st.push_back(v);
        }
        if(reach!=mask) continue;
        long long total=0;
        for(int u=0; u<n; ++u) if(mask>>u&1){
            ++counts[u];
            total+=values[u];
        }
        int size=__builtin_popcount(mask);
        if((mask>>root&1) && size<(int)best.size()) best[size]=max(best[size],total);
    }
    for(long long &x : counts) x%=mod;
    check(counts==subtree_counts::connected_subtree_counts(g,mod,root),"reroot connected subsets");
    check(best==subtree_knapsack::tree_knapsack(g,values,k,root),"root-connected tree knapsack");
}

void run_small(int seed){
    gen::rng.seed(seed);
    int n=gen::rnd(1,11);
    auto edges=gen::randTree(n);
    switch(seed%5){
        case 0: edges=gen::relabel(gen::starTree(n)); break;
        case 1: edges=gen::relabel(gen::pathTree(n)); break;
        case 2: edges=gen::relabel(gen::caterpillar(n)); break;
        case 3: edges=gen::relabel(gen::binaryTree(n)); break;
    }
    int root=gen::rnd(0,n-1), root_second=gen::rnd(0,n-1);
    auto [par,dep]=brute::parentDepth(n,edges,root+1);
    auto [par_second,dep_second]=brute::parentDepth(n,edges,root_second+1);
    auto w=gen::randVec(n-1,-1000,1000);
    auto colors=gen::nodeValues(n,0,7);
    auto levels=gen::nodeValues(n,-20,20);
    vi col(n), labels(n);
    vector<long long> values(levels.begin()+1,levels.end());
    vii g(n);
    vector<vector<array<int,3>>> ge(n);
    vector<vector<long long>> edge_id(n,vector<long long>(n,-1));
    rmq_lca::LCA rmq(n), directed(n);
    edge_lca::LCA edge(n);
    global_lca::init(n);
    path_hash::init(n);
    distance_dp::n=n;
    distance_dp::init();
    for(int u=0; u<n; ++u){
        color_sack::g[u].clear();
        color_sack::color[u]=col[u]=colors[u+1];
        path_hash::ch[u]=labels[u]=1+gen::rnd(0,3);
        if(par[u+1]) directed.add_edge(par[u+1]-1,u);
    }
    for(int i=0; i<n-1; ++i){
        int u=edges[i].first-1,v=edges[i].second-1;
        g[u].push_back(v); g[v].push_back(u);
        ge[u].push_back({v,w[i],i}); ge[v].push_back({u,w[i],i});
        edge_id[u][v]=edge_id[v][u]=i;
        rmq.add_undirected(u,v);
        edge.add_edge(u+1,v+1,w[i]);
        global_lca::adj[u].push_back({v,w[i]}); global_lca::adj[v].push_back({u,w[i]});
        path_hash::adj[u].push_back(v); path_hash::adj[v].push_back(u);
        distance_dp::adj[u].push_back({v,w[i]}); distance_dp::adj[v].push_back({u,w[i]});
        color_sack::g[u].push_back(v); color_sack::g[v].push_back(u);
    }
    binary_lca::LCA binary(g,root);
    node_hld::HLD hn(n,g,root);
    edge_hld::HLD he(n,ge,root);
    rmq.build(root); directed.build(root);
    edge.build(root+1); global_lca::build(root); path_hash::build(root);
    distance_dp::build_subtree_distances(root);
    auto expected_dist=brute::sumDist(n,edges,w);
    auto pair_dist=brute::distAll(n,edges,w);
    auto expected_sub_sizes=brute::subtreeSizes(par);

    vi node_at(n),edge_at(n,-1);
    for(int u=0; u<n; ++u) node_at[hn.in[u]]=u;
    for(int i=0; i<n-1; ++i){
        check(he.val[he.mp[i]]==w[i],"edge ID stores the correct value");
        edge_at[he.mp[i]]=i;
    }

    for(int u=0; u<n; ++u){
        check(distance_dp::dp1[u]+distance_dp::dp2[u]==expected_dist[u+1],"total weighted distance");
        check(distance_dp::cnt[u]==expected_sub_sizes[u+1],"weighted subtree size");
        auto [l,r]=hn.subtree(u);
        vi subtree(node_at.begin()+l,node_at.begin()+r+1);
        sort(all(subtree));
        auto expected=brute::subtreeNodes(par,u+1);
        for(signed &v : expected) --v;
        check(vi(all(expected))==subtree,"flattened subtree interval");
        for(int k=0; k<=dep[u+1]+2; ++k){
            int a=brute::kthAncestor(par,u+1,min(k,(int)dep[u+1]));
            check(binary.get_kth(u,k)==a-1 && edge.get_kth_ancestor(u+1,k)==a &&
                  global_lca::get_kth(u,k)==a-1 && path_hash::get_kth(u,k)==a-1,"saturated ancestor");
        }
        for(int v=0; v<n; ++v){
            int a=brute::naiveLCA(par,dep,u+1,v+1)-1;
            check(binary.lca(u,v)==a && rmq.query(u,v)==a && directed.query(u,v)==a &&
                  edge.get_lca(u+1,v+1)==a+1 && global_lca::lca(u,v)==a &&
                  path_hash::lca(u,v)==a && hn.lca(u,v)==a,"LCA variants");
            int rerooted=brute::naiveLCA(par_second,dep_second,u+1,v+1)-1;
            check(binary.rerooted_lca(u,v,root_second)==rerooted,"rerooted LCA");
            auto native_path=brute::pathVertices(par,dep,u+1,v+1);
            vi expected_nodes;
            for(signed x : native_path) expected_nodes.push_back(x-1);
            check(binary.get_dist(u,v)==(int)expected_nodes.size()-1,"unweighted distance");
            vi expected_edges;
            long long weight=0, hash=0, power=1;
            for(int i=0; i<(int)expected_nodes.size(); ++i){
                int x=expected_nodes[i];
                check(binary.kth_on_path(u,v,i)==x && global_lca::find_node(u,v,i,a)==x &&
                     path_hash::find_node(u,v,i,a)==x,"path vertex witnesses");
                hash=(hash+labels[x]*power)%path_hash::M;
                power=power*path_hash::P%path_hash::M;
                if(i){
                    int id=edge_id[expected_nodes[i-1]][x];
                    expected_edges.push_back(id);
                    weight+=w[id];
                }
            }
            check(binary.kth_on_path(u,v,-1)==-1 && global_lca::find_node(u,v,expected_nodes.size(),a)==-1 &&
                  path_hash::find_node(u,v,expected_nodes.size(),a)==-1,"invalid path positions");
            int probe=gen::rnd(0,n-1);
            check(binary.on_path(u,v,probe)==(find(all(expected_nodes),probe)!=expected_nodes.end()),"path membership");
            check(global_lca::get_dist(u,v)==weight && edge.query(u+1,v+1)==weight,"static edge aggregate");
            check(path_hash::get(u,v)==hash,"ordered polynomial hash");
            vi path_labels;
            for(int x : expected_nodes) path_labels.push_back(labels[x]);
            check(path_hash::is_palindrome(u,v)==equal(path_labels.begin(),path_labels.begin()+path_labels.size()/2,
                    path_labels.rbegin()),"path palindrome");
            check(unfold(hn.query_directed(u,v),node_at)==expected_nodes,"ordered vertices on HLD path");
            check(unfold(he.query_directed(u,v),edge_at)==expected_edges,"ordered edge IDs on HLD path");
            vi vertex_bag,edge_bag;
            for(auto [a,b] : hn.query(u,v)) for(int i=a; i<=b; ++i) vertex_bag.push_back(node_at[i]);
            for(auto [a,b] : he.query(u,v)) for(int i=a; i<=b; ++i) edge_bag.push_back(edge_at[i]);
            sort(all(vertex_bag)); sort(all(expected_nodes));
            sort(all(edge_bag)); sort(all(expected_edges));
            check(vertex_bag==expected_nodes && edge_bag==expected_edges,"unordered HLD cover");
        }
    }

    rmq.build(root_second); binary.build(root_second);
    edge.build(root_second+1); global_lca::build(root_second); path_hash::build(root_second);
    distance_dp::build_subtree_distances(root_second);
    for(int u=0; u<n; ++u) for(int v=0; v<n; ++v){
        int a=brute::naiveLCA(par_second,dep_second,u+1,v+1)-1;
        check(rmq.query(u,v)==a && binary.lca(u,v)==a && edge.get_lca(u+1,v+1)==a+1 &&
              global_lca::lca(u,v)==a && path_hash::lca(u,v)==a,"same object rerooted rebuild");
        check(distance_dp::dp1[u]+distance_dp::dp2[u]==expected_dist[u+1],"weighted distances after rebuild");
        check(edge.query(u+1,v+1)==pair_dist[u+1][v+1] &&
              global_lca::get_dist(u,v)==pair_dist[u+1][v+1],"edge aggregates after rebuild");
        long long hash=0,power=1;
        for(signed x : brute::pathVertices(par_second,dep_second,u+1,v+1)){
            hash=(hash+labels[x-1]*power)%path_hash::M;
            power=power*path_hash::P%path_hash::M;
        }
        check(path_hash::get(u,v)==hash,"directional hash after rebuild");
    }

    check_colors(g,root,par,col);
    check_colors(g,root_second,par_second,col);
    vi marked;
    for(int i=gen::rnd(0,n+1); i>0; --i) marked.push_back(gen::rnd(0,n-1));
    check_virtual(hn,marked,par,dep);
    long long mods[]={1,2,6,998244353,LLONG_MAX};
    check_subset_dp(g,root,values,mods[seed%5],gen::rnd(0,n+2));
}

void boundary(){
    current_seed=-1;
    color_sack::color[0]=0; color_sack::color[1]=1;
    color_sack::upd(0,1); color_sack::upd(1,1); color_sack::upd(1,-1);
    check(color_sack::mx==1 && color_sack::colors_at_freq[1]==1,"zero-score ties survive removal");
    color_sack::upd(0,-1);

    for(int u=0; u<color_sack::N; ++u){
        color_sack::color[u]=1;
        color_sack::g[u].clear();
    }
    for(int u=1; u<color_sack::N; ++u){
        color_sack::g[0].push_back(u);
        color_sack::g[u].push_back(0);
    }
    color_sack::build_sack(0);
    check(color_sack::ans[0]==1 && color_sack::ans[color_sack::N-1]==1 && color_sack::mx==0,
          "maximum-capacity monochromatic sack");

    int n=global_lca::N;
    global_lca::init(n);
    for(int u=1; u<n; ++u){
        global_lca::adj[u-1].push_back({u,1000000000});
        global_lca::adj[u].push_back({u-1,1000000000});
    }
    global_lca::build();
    check(global_lca::lca(0,n-1)==0 && global_lca::get_kth(n-1,n-1)==0 &&
          global_lca::get_dist(0,n-1)==1000000000LL*(n-1),"maximum-capacity weighted LCA path");
    global_lca::build(n-1);
    check(global_lca::lca(0,n-1)==n-1 && global_lca::get_dist(0,n-1)==1000000000LL*(n-1),"reverse deep root");

    path_hash::init(path_hash::N);
    for(int u=0; u<path_hash::N; ++u) path_hash::ch[u]=1;
    for(int u=1; u<path_hash::N; ++u){
        path_hash::adj[u-1].push_back(u);
        path_hash::adj[u].push_back(u-1);
    }
    path_hash::build();
    long long sum=0;
    for(int i=0; i<path_hash::N; ++i) sum=(sum*path_hash::P+1)%path_hash::M;
    check(path_hash::get(0,path_hash::N-1)==sum && path_hash::get(path_hash::N-1,0)==sum,"maximum-capacity path hash");

    n=200000;
    vii g(n);
    for(int u=1; u<n; ++u){
        g[0].push_back(u);
        g[u].push_back(0);
    }
    node_hld::HLD h(n,g);
    check(h.subtree(0)==make_pair((int)0,n-1) && h.lca(n-2,n-1)==0,"200,000-node star HLD");
    auto counts=subtree_counts::connected_subtree_counts(g,LLONG_MAX);
    constexpr unsigned long long mod=LLONG_MAX;
    unsigned long long ways=1;
    for(int i=1; i<n; ++i){
        if(i==n-1) check(counts[i]==(long long)((ways+1)%mod),"large-mod leaf reroot");
        ways=(ways+ways)%mod;
    }
    check(counts[0]==(long long)ways && counts[1]==counts[n-1],"200,000-node large-mod star reroot");

    distance_dp::n=3;
    distance_dp::init();
    for(int u=1; u<3; ++u){
        distance_dp::adj[0].push_back({u,1500000000});
        distance_dp::adj[u].push_back({0,1500000000});
    }
    distance_dp::build_subtree_distances(0);
    check(distance_dp::dp1[0]==3000000000LL && distance_dp::dp2[1]==4500000000LL,"native-int wide subtree distance");
}

signed main(signed argc,char **argv){
    path_hash::INIT();
    int total=argc>1 ? atoll(argv[1]) : 4000;
    int start=argc>2 ? atoll(argv[2]) : 1;
    for(current_seed=start; current_seed<start+total; ++current_seed) run_small(current_seed);
    boundary();
    cout << "PASS Trees: " << total << " seeds, " << checks << " checks including capacity cases\n";
}
