#include <bits/stdc++.h>
using namespace std;

#define main graph_generator_main
#include "../lib/graph/gen.cpp"
#undef main
#define main graph_brute_main
#include "../lib/graph/brute.cpp"
#undef main

// The templates are independent paste-in units; isolate reused names.
#ifdef WIDE_GRAPH_TEST
#define int long long
#endif
#define ll long long
#define vec vector
#define vi vector<int>
#define vii vector<vi>
#define all(x) (x).begin(), (x).end()
#define ln "\n"
#define f(i, a, b) for(int i = a; i < b; i++)
namespace unweighted {
#include "../../templates/06- Graph Theory/BFS/BFS.cpp"
#include "../../templates/06- Graph Theory/BFS/01 bfs.cpp"
#include "../../templates/06- Graph Theory/BFS/BFS Ideas.cpp"
#include "../../templates/06- Graph Theory/Topological Sort/topo bfs.cpp"
#include "../../templates/06- Graph Theory/Topological Sort/dp_dag.cpp"
}
namespace euler {
#include "../../templates/06- Graph Theory/DFS/Euler.cpp"
}
namespace bridge {
#include "../../templates/06- Graph Theory/Bridges , Arc Points/tarjain.cpp"
}
namespace bcc {
#include "../../templates/06- Graph Theory/Bridges , Arc Points/BCC edges.cpp"
#include "../../templates/06- Graph Theory/Bridges , Arc Points/BCC.cpp"
}
namespace edgecc {
#include "../../templates/06- Graph Theory/Bridges , Arc Points/2ECC edges.cpp"
}
namespace vertexcc {
#include "../../templates/06- Graph Theory/Bridges , Arc Points/2ECC.cpp"
}
namespace online {
#include "../../templates/06- Graph Theory/Bridges , Arc Points/online_bridge.cpp"
}
namespace scc {
#include "../../templates/06- Graph Theory/Bridges , Arc Points/scc.cpp"
}
namespace sat {
#include "../../templates/06- Graph Theory/Bridges , Arc Points/2SAT.cpp"
}
namespace dijkstra {
#include "../../templates/06- Graph Theory/SP/Dijkstra.cpp"
}
namespace bellman {
#include "../../templates/06- Graph Theory/SP/Bellman.cpp"
}
namespace floyd_warshall {
#include "../../templates/06- Graph Theory/SP/flyod.cpp"
}
namespace range_graph {
#include "../../templates/06- Graph Theory/SegTree Graph.cpp"
}
namespace prim {
#include "../../templates/06- Graph Theory/MST/prim.cpp"
}
namespace kruskal {
#include "../../templates/06- Graph Theory/MST/kruskal.cpp"
#include "../../templates/06- Graph Theory/MST/kruskal tree.cpp"
}
namespace cycles {
#define main count_cycles_main
#include "../../templates/06- Graph Theory/Cycles/3,4 Cycles.cpp"
#undef main
}
namespace degree_seq {
#define main degree_seq_main
#include "../../templates/06- Graph Theory/simple graph.cpp"
#undef main
}
namespace rollback {
#include "../../templates/06- Graph Theory/DSU/DSU rollback.cpp"
#include "../../templates/06- Graph Theory/DSU/Parity Rollback.cpp"
}
namespace ordinary {
#include "../../templates/06- Graph Theory/DSU/DSU.cpp"
#include "../../templates/06- Graph Theory/DSU/Lazy DSU.cpp"
}
namespace parity_dsu {
#include "../../templates/06- Graph Theory/DSU/DSU Parity.cpp"
}
namespace weighted {
#include "../../templates/06- Graph Theory/DSU/Weighted DSU.cpp"
}
namespace weighted_rollback {
#include "../../templates/06- Graph Theory/DSU/Weighted rollback DSU.cpp"
}
namespace dynamic_connectivity {
#include "../../templates/06- Graph Theory/DSU/Dynamic Connectivity offline.cpp"
}
namespace hao {
#define main directed_cut_main
#include "../../templates/06- Graph Theory/Flow/hao_orlin.cpp"
#undef main
}

long long seed, checks;

void require(bool ok, const char *test) {
    ++checks;
    if (!ok) {
        cerr << "FAIL seed=" << seed << " check=" << test << '\n';
        exit(1);
    }
}

vector<pii> multigraph(int n, int m, bool loops = true) {
    vector<pii> edges;
    while (m--) {
        int u = rnd(1, n), v = rnd(1, n);
        if (!loops && u == v) continue;
        edges.push_back({u,v});
    }
    return edges;
}

vector<pair<int,int>> zero_based(const vector<pii> &edges) {
    vector<pair<int,int>> out;
    for (auto [u,v] : edges) out.push_back({u-1,v-1});
    return out;
}

void test_paths(int n) {
    auto e = multigraph(n, rnd(0,n*n));
    auto edges = zero_based(e);
    auto w = randVec(e.size(),0,1);
    vii g(n);
    vector<vector<dijkstra::edge>> weighted(n);
    vector<vector<pair<int,int>>> binary(n);
    vector<bellman::Edge> signed_edges;
    floyd_warshall::Floyd fw(n);
    for (int i = 0; i < (int)e.size(); ++i) {
        auto [u,v] = edges[i];
        g[u].push_back(v);
        binary[u].push_back({v,w[i]});
        weighted[u].push_back({v,w[i]});
        signed_edges.push_back({u,v,w[i]});
        fw.add_directed(u,v,w[i]);
    }
    fw.run();
    auto ref = floyd(n,e,w);
    auto unit = floyd(n,e,vector<pii::first_type>(e.size(),1));
    int src = rnd(0,n-1);
    vi parent;
    auto hops = unweighted::bfs(g,src,parent);
    auto bdist = unweighted::zero_one_bfs(binary,src);
    auto heap = dijkstra::Dijkstra(weighted,n,src);
    auto bf = bellman::bellman(n,signed_edges,src);
    for (int v=0; v<n; ++v) {
        auto d = ref[src+1][v+1];
        require(heap[v] == (d == INF ? dijkstra::INF : d), "Dijkstra");
        require(bf[v] == (d == INF ? bellman::INF : d), "Bellman-Ford");
        require(bdist[v] == (d == INF ? -1 : d), "0-1 BFS");
        require(hops[v] == (unit[src+1][v+1] == INF ? -1 : unit[src+1][v+1]), "BFS");
        auto p = unweighted::bfs_path(parent,src,v);
        require(p.empty() == (hops[v] == -1), "BFS witness existence");
        if (!p.empty()) {
            require(p.front()==src && p.back()==v && p.size()==size_t(hops[v]+1), "BFS endpoints");
            for(size_t i=1;i<p.size();++i)
                require(find(all(g[p[i-1]]),p[i])!=g[p[i-1]].end(), "BFS witness edges");
        }
        require(fw.dist[src][v] == (d == INF ? floyd_warshall::INF : d), "Floyd distance");
        auto fp = fw.get_path(src,v);
        require(fp.empty() == (d == INF), "Floyd witness existence");
        if (!fp.empty()) {
            require(fp.front() == src && fp.back() == v, "Floyd path endpoints");
            ll sum = 0;
            for (size_t i=1; i<fp.size(); ++i) {
                int cost = 2;
                for (auto [x,y] : binary[fp[i-1]]) if (x==fp[i]) cost=min(cost,y);
                require(cost!=2, "Floyd path edges");
                sum += cost;
            }
            require(sum==d, "Floyd path cost");
        }
    }

    // Independently enumerate directed simple paths in a random DAG.
    auto dag = randDAG(n, rnd(0,n*(n-1)/2));
    vii a(n);
    for(auto [u,v] : zero_based(dag)) a[u].push_back(v);
    auto topo = unweighted::topo_sort(a);
    vector<pii::first_type> topo1;
    for(int u : topo) topo1.push_back(u+1);
    require(isTopoOrder(n,dag,topo1), "Kahn witness");
    auto from = unweighted::longest_dag_paths(a,topo,src);
    auto to = unweighted::longest_dag_paths(a,topo,src,true);
    for(int start=0; start<n; ++start) {
        vi longest(n,-1);
        function<void(int,int)> walk = [&](int u,int len) {
            longest[u]=max(longest[u],len);
            for(int v : a[u]) walk(v,len+1);
        };
        walk(start,0);
        require(to[start]==longest[src], "longest DAG path to endpoint");
        if(start==src) require(from==longest, "longest DAG paths from endpoint");
    }
}

void test_structure(int n) {
    auto e = multigraph(n,rnd(0,10),false);
    auto edges = zero_based(e);
    auto br = bridges(n,e);
    auto art = artPoints(n,e);
    bridge::init(n,edges.size());
    vii g(n);
    for (int i=0; i<(int)edges.size(); ++i) {
        auto [u,v] = edges[i];
        bridge::adj[u].push_back({v,i});
        bridge::adj[v].push_back({u,i});
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for(int v=0;v<n;++v) if(bridge::tin[v]<0) bridge::tarjain(v,-1);
    for(int v=0;v<n;++v) if(bridge::id[v]<0) bridge::bridge_tree(v,-1,v);
    bcc::Biconnected blocks(n,edges);
    bcc::ArticPoints vertex_blocks(n,g);
    edgecc::TwoECC ecc(n,edges);
    vertexcc::TwoECC vertex_ecc(g);
    vii tree = blocks.tree;
    auto map_ids = blocks.id;
    blocks.build_tree();
    require(blocks.tree == tree && blocks.id == map_ids, "block tree repeated build");
    online::init(n);
    vector<pii> prefix;
    vector<int> seen(edges.size());
    for(auto &block : blocks.BCC) for(int id : block) ++seen[id];
    for(int i=0;i<(int)e.size();++i) {
        bool expected = binary_search(all(br), i);
        require(bridge::is_bridge[i] == expected && ecc.is_bridge[i] == expected, "bridge removal");
        require(seen[i] == 1, "edge belongs to exactly one vertex block");
        auto [u,v] = edges[i];
        require((bridge::id[u]!=bridge::id[v]) == expected, "bridge representative endpoints");
        require((ecc.comp_id[u]!=ecc.comp_id[v]) == expected, "2ECC endpoints");
        require((vertex_ecc.org[u]!=vertex_ecc.org[v]) == expected, "vertex 2ECC endpoints");
        online::add_edge(u,v);
        prefix.push_back(e[i]);
        require(online::bridges == (int)bridges(n,prefix).size(), "incremental bridges");
    }
    for(int v=0;v<n;++v) {
        bool expected = binary_search(all(art),v+1);
        require(bridge::is_arc[v] == expected && blocks.is_cutpoint[v] == expected
            && vertex_blocks.is_cutpoint[v] == expected, "articulation removal");
        require(vertex_blocks.id[v] >= 0 && blocks.id[v] >= 0, "isolated block mapping");
    }

    auto directed = multigraph(n,rnd(0,10));
    auto dir0 = zero_based(directed);
    for (bool oriented : {false,true}) {
        auto [p,ids] = euler::euler_trail(n,dir0,oriented);
        require(!p.empty() == hasEuler(n,directed,false,oriented), "Euler feasibility");
        if(p.empty()) continue;
        require(p.size()==directed.size()+1 && ids.size()==directed.size(), "Euler lengths");
        vector<bool> used(ids.size());
        for(size_t i=0;i<ids.size();++i) {
            require(0<=ids[i] && ids[i]<(int)ids.size() && !used[ids[i]], "Euler edge uniqueness");
            used[ids[i]]=true;
            auto [u,v]=dir0[ids[i]];
            require((u==p[i] && v==p[i+1]) || (!oriented && v==p[i] && u==p[i+1]), "Euler step");
        }
    }
    scc::init(n);
    for(auto [u,v] : dir0) scc::adj[u].push_back(v);
    for(int v=0;v<n;++v) if(scc::tin[v]<0) scc::dfs(v);
    auto labels=sccMinNode(n,directed);
    for(int u=0;u<n;++u) for(int v=0;v<n;++v)
        require((scc::comp[u]==scc::comp[v])==(labels[u+1]==labels[v+1]), "SCC partition");
    auto condensed=scc::condensation(n);
    set<pair<int,int>> expected_arcs, actual_arcs;
    for(auto [u,v] : dir0) if(scc::comp[u]!=scc::comp[v])
        expected_arcs.insert({scc::comp[u],scc::comp[v]});
    for(int c=0;c<scc::comp_cnt;++c) for(int d:condensed[c])
        require(c>d && actual_arcs.insert({c,d}).second, "SCC condensation order and uniqueness");
    require(actual_arcs==expected_arcs, "SCC condensation arcs");
}

void test_optimization(int n) {
    auto e = connectedGraph(n,rnd(n-1,min<int>(10,n*(n-1)/2)));
    auto w = randVec(e.size(),-12,12);
    vector<vector<prim::edge>> g(n);
    vector<kruskal::edge> sorted, chosen;
    vector<kruskal::KruskalTree::Edge> reconstruction;
    for(int i=0;i<(int)e.size();++i) {
        auto [u,v]=e[i];
        --u; --v;
        g[u].push_back({v,w[i]}); g[v].push_back({u,w[i]});
        sorted.push_back({u,v,w[i]}); reconstruction.push_back({u,v,w[i]});
    }
    ll expected=mstWeight(n,e,w);
    require(prim::MST(g,n)==expected, "Prim weight");
    require(kruskal::MST_Kruskal(sorted,n,chosen)==expected, "Kruskal weight");
    vector<pii> cert;
    ll weight=0;
    for(auto [u,v,wt] : chosen) {
        weight += wt; cert.push_back({u+1,v+1});
        require(find(all(e),pii{u+1,v+1}) != e.end(), "Kruskal witness input edge");
    }
    require(cert.size()==size_t(n-1) && countComps(n,cert)==1 && weight==expected, "Kruskal witness");
    kruskal::KruskalTree krt(n);
    int root=krt.build(reconstruction);
    require(krt.roots()==vi{root} && krt.total_nodes==2*n-1, "reconstruction root");
    auto children=krt.adj;
    require(krt.build(reconstruction)==root && krt.adj==children, "reconstruction repeated build");

    auto clauses = n > 1 ? rand2SAT(n,rnd(0,15)) : multigraph(1,0);
    if (n == 1) for (int i = rnd(0,4); i > 0; --i)
        clauses.push_back({randBool() ? 1 : -1, randBool() ? 1 : -1});
    sat::TwoSat solver(n);
    for(auto [a,b] : clauses) solver.OR(abs(a)-1,a<0,abs(b)-1,b<0);
    bool possible=sat2(n,clauses);
    for(int round=0;round<2;++round) {
        require(solver.solve()==possible, "2-SAT feasibility");
        if (possible) {
            auto val=[&](int i){return solver.assignment[abs(i)-1] == (i>0);};
            for(auto [a,b] : clauses) require(val(a)||val(b), "2-SAT witness");
        }
    }
}

void test_ranges(int n) {
    range_graph::SegTreeGraph graph(n);
    vector<pii> expanded;
    vector<pii::first_type> weights;
    auto add = [&](int l,int r,int a,int b,int w) {
        for(int u=l;u<=r;++u) for(int v=a;v<=b;++v) {
            expanded.push_back({u,v}); weights.push_back(w);
        }
    };
    for(int i=0;i<25;++i) {
        int l=rnd(1,n), r=rnd(l,n), a=rnd(1,n), b=rnd(a,n), w=rnd(0,20);
        if(i%4==0) {
            graph.NodeToRange(l,a,b,w); add(l,l,a,b,w);
        } else if(i%4==1) {
            graph.RangeToNode(a,l,r,w); add(l,r,a,a,w);
        } else {
            graph.RangeToRange(l,r,a,b,w); add(l,r,a,b,w);
        }
    }
    auto ref=floyd(n,expanded,weights);
    for(int u=1;u<=n;++u) {
        auto d=graph.Dikstra(u);
        for(int v=1;v<=n;++v)
            require(d[v]==(ref[u][v]==INF?range_graph::INF:ref[u][v]), "compressed range arcs");
    }
}

void test_cycles(int n) {
    auto edges = randGraph(n,rnd(0,n*(n-1)/2));
    vector<vector<bool>> adj(n+1,vector<bool>(n+1));
    for(int u=1;u<=n;++u) cycles::g[u].clear();
    for(auto [u,v] : edges) {
        adj[u][v]=adj[v][u]=true;
        cycles::g[u].push_back(v); cycles::g[v].push_back(u);
    }
    for(int u=1;u<=n;++u) cycles::deg[u]=cycles::g[u].size();
    int tri=0, quad=0;
    for(int a=1;a<=n;++a) for(int b=a+1;b<=n;++b)
    for(int c=b+1;c<=n;++c) {
        tri += adj[a][b] && adj[a][c] && adj[b][c];
        for(int d=c+1;d<=n;++d) {
            quad += adj[a][b] && adj[b][c] && adj[c][d] && adj[d][a];
            quad += adj[a][b] && adj[b][d] && adj[d][c] && adj[c][a];
            quad += adj[a][c] && adj[c][b] && adj[b][d] && adj[d][a];
        }
    }
    require(cycles::cycle3(n)==tri && cycles::cycle4(n)==quad, "short cycle counts");
    for (int type=0;type<2;++type) {
        vi degree;
        for(int u=1;u<=n;++u)
            degree.push_back(type ? rnd(0,n) : cycles::deg[u]);
        auto remainder=degree;
        bool feasible=true;
        // Havel-Hakimi independently checks the same degree sequence.
        while(!remainder.empty()) {
            sort(remainder.rbegin(),remainder.rend());
            int d=remainder.front();
            remainder.erase(remainder.begin());
            if(d<0 || d>(int)remainder.size()) { feasible=false; break; }
            for(int i=0;i<d;++i) --remainder[i];
        }
        require(degree_seq::is_valid_simple_graph(degree)==feasible, "simple graph degrees");
    }
}

void test_disjoint_sets(int n) {
    ordinary::dsu forest(n);
    ordinary::LazyDsu additive(n);
    rollback::dsu forest_undo(n);
    rollback::RollbackDSU parity_undo(n);
    parity_dsu::DSU parity(n);
    weighted::DSU weights(n);
    weighted_rollback::DSU weights_undo(n);
    vi component(n), values(n), hidden(n);
    iota(all(component),0);
    for(int &value : hidden) value=rnd(-30,30);
    for(int step=0;step<20;++step) {
        int u=rnd(0,n-1), v=rnd(0,n-1), x=rnd(-20,20);
        bool joined=component[u]!=component[v];
        int save=forest_undo.snapshot(), weight_save=weights_undo.state();
        int parity_save=parity_undo.snapshot();
        int w=hidden[u]-hidden[v], bit=w&1;
        require(forest_undo.merge(u,v)==joined, "rollback merge");
        require(weights_undo.merge(u,v,w), "weighted rollback consistent");
        require(parity_undo.merge(u,v,bit), "parity rollback consistent");

        if(randBool()) {
            forest_undo.rollback_to(save);
            weights_undo.rollback(weight_save);
            parity_undo.rollback(parity_save);
        } else {
            require(forest.merge(u,v)==joined && additive.merge(u,v)==joined, "ordinary merge");
            require(weights.merge(u,v,w) && parity.merge(u,v,bit), "weighted merges");
            int before=component[v];
            for(int &c : component) if(c==before) c=component[u];
        }
        additive.add(u,x);
        for(int i=0;i<n;++i) {
            if(component[i]==component[u]) values[i]+=x;
            require(additive.getVal(i)==values[i], "lazy DSU vertex value");
            bool same=component[i]==component[u];
            require(forest.same(i,u)==same &&
                    (forest_undo.get(i)==forest_undo.get(u))==same, "DSU connectivity");
            require(parity_undo.relation(i,u)==(same ? ((hidden[i]-hidden[u])&1) : -1),
                    "rollback parity relation");
            auto [ri,di]=weights_undo.get(i);
            auto [ru,du]=weights_undo.get(u);
            require((ri==ru)==same, "weighted rollback connectivity");
            if(same) {
                require(di-du==hidden[i]-hidden[u], "weighted rollback relation");
                require(!weights.merge(i,u,hidden[i]-hidden[u]+1), "weighted contradiction");
                require(!parity.merge(i,u,((hidden[i]-hidden[u])&1)^1), "parity contradiction");
            }
        }
        if(component[u]==component[v]) {
            int snapshot=parity_undo.snapshot();
            require(!parity_undo.merge(u,v,bit^1) && !parity_undo.consistent(), "rollback parity contradiction");
            parity_undo.rollback(snapshot);
            require(parity_undo.consistent(), "undo contradiction");
        }
    }
}

void test_signed_paths(int n) {
    auto endpoints = multigraph(n, rnd(0, 12));
    auto weights = randVec(endpoints.size(), -9, 9);
    vector<bellman::Edge> edges;
    vii outgoing(n);
    for (int i = 0; i < (int)endpoints.size(); ++i) {
        auto [u, v] = endpoints[i];
        edges.push_back({u - 1, v - 1, weights[i]});
        outgoing[u - 1].push_back(i);
    }

    const auto ref = floyd(n, endpoints, weights);
    int source = rnd(0, n - 1);
    bool any_negative = false, reachable_negative = false;
    vector<long long> classified(n, bellman::INF);
    for (int v = 1; v <= n; ++v) {
        if (ref[v][v] < 0) {
            any_negative = true;
            reachable_negative |= ref[source + 1][v] != INF;
        }
        if (ref[source + 1][v] == INF) continue;
        classified[v - 1] = ref[source + 1][v];
        for (int k = 1; k <= n; ++k) {
            if (ref[k][k] < 0 && ref[source + 1][k] != INF && ref[k][v] != INF)
                classified[v - 1] = -bellman::INF;
        }
    }
    require(bellman::bellman_neg_inf(n, edges, source) == classified, "signed distance classification");

    auto witness_weight = [&](const vi &path) {
        long long sum = 0;
        for (int u : path) require(0 <= u && u < n, "signed witness vertex");
        for (size_t i = 1; i < path.size(); ++i) {
            long long cost = INF;
            for (int id : outgoing[path[i - 1]]) {
                if (edges[id].v == path[i]) cost = min(cost, edges[id].w);
            }
            require(cost != INF, "signed witness edge");
            sum += cost;
        }
        return sum;
    };
    auto cycle = bellman::any_neg_cycle(n, edges);
    require(cycle.empty() != any_negative, "negative cycle existence");
    if (!cycle.empty())
        require(cycle.size() > 1 && cycle.front() == cycle.back() && witness_weight(cycle) < 0,
                "negative cycle witness");
    auto reachable = bellman::neg_cycle_from_src(n, edges, source);
    require(reachable.empty() != reachable_negative, "reachable negative cycle existence");
    if (!reachable.empty()) {
        require(reachable.size() > 1 && reachable.front() == reachable.back() && witness_weight(reachable) < 0,
                "reachable cycle witness");
        require(ref[source + 1][reachable.front() + 1] != INF, "cycle is reachable");
    } else {
        auto [dist, parent] = bellman::bellman_with_parent(n, edges, source);
        require(dist == classified, "signed finite shortest distances");
        for (int v = 0; v < n; ++v) {
            auto path = bellman::restore_path(source, v, parent);
            require(path.empty() == (dist[v] == bellman::INF), "signed path existence");
            if (!path.empty())
                require(path.front() == source && path.back() == v && witness_weight(path) == dist[v],
                        "signed shortest path witness");
        }
    }

    int depth = rnd(0, 4);
    vector<long long> bounded(n, bellman::INF);
    auto enumerate = [&](auto &&walk, int u, int left, long long cost) -> void {
        bounded[u] = min(bounded[u], cost);
        if (left == 0) return;
        for (int id : outgoing[u]) walk(walk, edges[id].v, left - 1, cost + edges[id].w);
    };
    enumerate(enumerate, source, depth, 0);
    require(bellman::bellman_k_edges(n, edges, source, depth) == bounded, "bounded signed walks");
}

void test_dynamic_connectivity(int n) {
    int q = rnd(0, 40);
    set<pii> active;
    ostringstream input;
    input << n << ' ' << q << '\n';
    ostringstream expected;
    for (int i = 0; i < q; ++i) {
        if (rnd(0, 2) == 0) {
            input << "?\n";
            expected << countComps(n, vector<pii>(all(active))) << '\n';
        } else {
            pii edge = {(pii::first_type)rnd(1, n), (pii::first_type)rnd(1, n)};
            if (edge.first > edge.second) swap(edge.first, edge.second);
            bool remove = active.erase(edge);
            if (!remove) active.insert(edge);
            if (randBool()) swap(edge.first, edge.second);
            input << (remove ? '-' : '+') << ' ' << edge.first << ' ' << edge.second << '\n';
        }
    }

    istringstream in(input.str());
    ostringstream out;
    auto *old_in = cin.rdbuf(in.rdbuf());
    auto *old_out = cout.rdbuf(out.rdbuf());
    dynamic_connectivity::solve();
    cin.rdbuf(old_in);
    cout.rdbuf(old_out);
    require(out.str() == expected.str(), "offline dynamic connectivity");
}

void boundaries() {
    require(bellman::any_neg_cycle(0,{}).empty(), "empty Bellman graph");
    vii g={{},{2},{}};
    require(unweighted::longest_dag_paths(g,{0,1,2},0) == vi({0,-1,-1}), "isolated DAG source");
    require(euler::euler_trail(4,{{0,1},{0,1},{2,3},{2,3}},false).first.empty(), "disjoint Euler circuits");
    require(euler::euler_trail(1,{{0,0}},true).second==vi{0}, "Euler loop");
    require(unweighted::zero_one_bfs({{{1,1},{2,0}},{},{{1,0}}},0)==vi({0,0,0}), "zero-cost shortcut");
    int high=numeric_limits<int>::max();
    vector<vector<prim::edge>> g_hi = {{{1,high}},{{0,high}}};
    require(prim::MST(g_hi,2)==high, "Prim full-weight domain");
    hao::HaoOrlin cut(2);
    cut.addEdge(0,1,LLONG_MAX);
    cut.addEdge(1,0,LLONG_MAX);
    auto [value,side]=cut.minCut();
    require(value==LLONG_MAX && side.size()==1, "directed cut witness at LLONG_MAX");
    require(!degree_seq::is_valid_simple_graph({high,high}), "impossible giant degrees");

    const int n=200000;
    vector<pair<int,int>> chain(n-1);
    vector<kruskal::KruskalTree::Edge> edges;
    for(int i=0;i<n-1;++i) { chain[i]={i,i+1}; edges.push_back({i,i+1,i}); }
    auto [path,ids]=euler::euler_trail(n,chain,true);
    require(path.size()==size_t(n) && path.front()==0 && path.back()==n-1, "large Euler chain");
    kruskal::KruskalTree krt(n);
    require(krt.build(edges)==2*n-2 && krt.find(0)==2*n-2, "large reconstruction chain");
}

signed main(signed argc, char **argv){
    int count=argc>1 ? stoi(argv[1]) : 5000;
    long long first=argc>2 ? stoll(argv[2]) : 1;
    boundaries();
    for(seed=first;seed<first+count;++seed) {
        rng.seed(seed);
        int n=rnd(1,7);
        test_paths(n);
        test_structure(n);
        test_optimization(n);
        test_ranges(n);
        test_cycles(n);
        test_disjoint_sets(n);
        test_signed_paths(n);
        test_dynamic_connectivity(n);
    }
    cout<<"PASS "<<count<<" seeds, "<<checks<<" checks\n";
}
