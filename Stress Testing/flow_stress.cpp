// Run from repository root:
// g++ -std=c++17 -O2 "Stress Testing/flow_stress.cpp" -o /tmp/flow_stress
// /tmp/flow_stress 1000 1
// First argument: seed count. Second: initial seed. Third: optional "hao" to test experimental Hao-Orlin.
#include <bits/stdc++.h>
using namespace std;
using ll=long long;
using vi=vector<int>;
using vii=vector<vi>;
#define main generator_main
#include "lib/graph/gen.cpp"
#undef main
#define main brute_main
#include "lib/graph/brute.cpp"
#undef main
#include "../templates/06- Graph Theory/Flow/Dinic.cpp"
#include "../templates/06- Graph Theory/Flow/PushRelabel.cpp"
#include "../templates/06- Graph Theory/Flow/MCMF.cpp"
#include "../templates/06- Graph Theory/Flow/Lower Bound.cpp"
#include "../templates/06- Graph Theory/Flow/HopcroftKarp.cpp"
#include "../templates/06- Graph Theory/Flow/Hungarian.cpp"
#include "../templates/06- Graph Theory/Flow/global min cut.cpp"
#include "../templates/06- Graph Theory/Flow/Blossom.cpp"
#include "../templates/06- Graph Theory/Flow/GomoryHu.cpp"
#define main hao_orlin_main
#include "../templates/06- Graph Theory/Flow/hao_orlin.cpp"
#undef main

long long seed, checks;
void check(bool ok,const string& test){
    ++checks;
    if(!ok){cerr<<"FAIL seed="<<seed<<" test="<<test<<"\n"; exit(1);}
}
// Enumerate each original edge flow. Tiny capacities only.
// Map nonnegative net s->t flow to minimum cost, including feasible circulation at k=0.
struct Arc {int u,v,lo,hi,c;};
map<int,ll> enumerate(int n,const vector<Arc>& a,int s,int t){
    map<int,ll> best;
    vi bal(n);
    function<void(int,ll)> go=[&](int i,ll cost){
        if(i==(int)a.size()){
            for(int v=0;v<n;v++) if(v!=s && v!=t && bal[v]) return;
            if(bal[s]<0 || bal[s]!=-bal[t]) return;
            int k=bal[s];
            if(!best.count(k) || cost<best[k]) best[k]=cost;
            return;
        }
        auto e=a[i];
        for(int f=e.lo;f<=e.hi;f++){
            bal[e.u]+=f; bal[e.v]-=f;
            go(i+1,cost+1LL*f*e.c);
            bal[e.u]-=f; bal[e.v]+=f;
        }
    };
    go(0,0); return best;
}
template<class F>
void validate_flow(F& mf,int n,const vector<pii>& e,const vi& w,const vi& ids,int s,int t,ll value){
    vector<ll> bal(n);
    for(int i=0;i<(int)e.size();i++){
        auto [u,v]=e[i]; --u; --v;
        ll f=mf.edge_flow(u,ids[i]);
        check(0<=f && f<=w[i],"capacity");
        bal[u]+=f; bal[v]-=f;
    }
    for(int u=0;u<n;u++) check(bal[u]==(u==s?value:u==t?-value:0),"conservation");
    auto side=mf.min_cut_side(s);
    check(side[s] && !side[t],"cut endpoints");
    ll cut=0;
    for(int i=0;i<(int)e.size();i++) if(side[e[i].first-1] && !side[e[i].second-1]) cut+=w[i];
    check(cut==value,"cut value");
    for(int u=0;u<n;u++) for(int i=0;i<(int)mf.g[u].size();i++){
        auto a=mf.g[u][i]; auto b=mf.g[a.to][a.rev];
        check(b.to==u && b.rev==i,"reverse edge");
    }
}
void run(bool hao){
    int n=rnd(2,8), s=rnd(0,n-1), t=(s+rnd(1,n-1))%n;
    auto e=randDirected(n,rnd(0,n*(n-1)));
    for(int i=0;i<4;i++) e.push_back({(int)rnd(1,n),(int)rnd(1,n)});
    auto w=randVec(e.size(),0,8);
    ll expected=maxFlow(n,e,w,s+1,t+1);
    Dinic d(n); PushRelabel p(n); vi di,pi;
    for(int i=0;i<(int)e.size();i++){
        auto [u,v]=e[i];
        di.push_back(d.add_edge(u-1,v-1,w[i]));
        pi.push_back(p.add_edge(u-1,v-1,w[i]));
    }
    ll limit=rnd(0,10), part=d.max_flow(s,t,limit);
    check(part==min(limit,expected),"limited maxflow");
    check(part+d.max_flow(s,t)==expected,"Dinic");
    check(p.max_flow(s,t)==expected,"PushRelabel");
    validate_flow(d,n,e,w,di,s,t,expected);
    validate_flow(p,n,e,w,pi,s,t,expected);
    auto left=d.min_cut_side(s),right=d.min_cut_sink_side(t);
    for(int u=0;u<n;u++){
        check(!(left[u] && right[u]),"forced sides disjoint");
        bool allL=true,allR=true;
        for(int mask=0;mask<(1<<n);mask++) if((mask>>s&1) && !(mask>>t&1)){
            ll cap=0;
            for(int i=0;i<(int)e.size();i++) if((mask>>(e[i].first-1)&1) && !(mask>>(e[i].second-1)&1)) cap+=w[i];
            if(cap==expected){allL &= bool(mask>>u&1); allR &= !(mask>>u&1);}
        }
        check(left[u]==allL && right[u]==allR,"all min cuts");
    }
    auto ue=randGraph(n,rnd(0,n*(n-1)/2));
    vector<vector<long long>> mat(n,vector<long long>(n)); vector<pii> de; vi dw;
    for(auto [u,v]:ue){int c=rnd(0,20); mat[u-1][v-1]=mat[v-1][u-1]=c; de.push_back({u,v});de.push_back({v,u});dw.push_back(c);dw.push_back(c);}
    ll global=LLONG_MAX;
    for(int v=2;v<=n;v++) global=min(global,maxFlow(n,de,dw,1,v));
    auto [value,side]=globalMinCut(mat);
    check(value==global && !side.empty() && side.size()<(size_t)n,"Stoer Wagner");
    vi in(n);
    for(int v:side) in[v]=1;
    ll cut=0;
    for(int u=0;u<n;u++) for(int v=0;v<n;v++) if(in[u]&&!in[v]) cut+=mat[u][v];
    check(cut==value,"Stoer Wagner witness");
    GomoryHu gh(n);
    for(auto [u,v]:ue) gh.add_edge(u-1,v-1,mat[u-1][v-1]);
    gh.build();
    for(int u=0;u<n;u++) for(int v=u+1;v<n;v++)
        check(gh.query(u,v)==maxFlow(n,de,dw,u+1,v+1),"Gomory-Hu all pairs");
    Blossom bl(n);
    for(auto [u,v]:ue) bl.add_edge(u-1,v-1);
    check(bl.max_matching()==maxMatching(n,ue),"Blossom");
    vi seen(n);
    for(auto [u,v]:bl.matching_edges()){
        check(!seen[u]&&!seen[v],"Blossom disjoint");
        seen[u]=seen[v]=1;
        check(find(ue.begin(),ue.end(),make_pair(u+1,v+1))!=ue.end() ||
              find(ue.begin(),ue.end(),make_pair(v+1,u+1))!=ue.end(),"Blossom edge");
    }
    if(hao){
        HaoOrlin h(n); for(int i=0;i<(int)e.size();i++) h.addEdge(e[i].first-1,e[i].second-1,w[i]);
        ll ans=LLONG_MAX;
        for(int v=2;v<=n;v++) ans=min({ans,maxFlow(n,e,w,1,v),maxFlow(n,e,w,v,1)});
        auto [got,a]=h.minCut();
        check(got==ans && !a.empty() && a.size()<(size_t)n,"Hao-Orlin");
        fill(in.begin(),in.end(),0);for(int u:a) in[u]=1;
        ll cap=0;for(int i=0;i<(int)e.size();i++) if(in[e[i].first-1]&&!in[e[i].second-1]) cap+=w[i];
        check(cap==got,"Hao-Orlin witness");
    }
    int l=rnd(1,5),r=rnd(1,5);
    auto be=randBipartite(l,r,rnd(0,l*r)); HopcroftKarp hk(l,r);
    for(auto [u,v]:be) hk.add_edge(u-1,v-l-1);
    int match=maxMatching(l+r,be);
    check(hk.max_matching()==match && hk.max_matching()==match,"matching/repeated call");
    auto [a,b]=hk.min_vertex_cover(); check(a.size()+b.size()==(size_t)match,"vertex cover size");
    for(auto [u,v]:be) check(count(a.begin(),a.end(),u-1)||count(b.begin(),b.end(),v-l-1),"vertex cover witness");
    auto [ia,ib]=hk.max_independent_set(); check(ia.size()+ib.size()==(size_t)(l+r-match),"independent set");
    check(hk.matching_stats()[0]==match,"matching stats");
    for(int u=0;u<l;u++){
        vector<pii> f; for(auto x:be) if(x.first!=u+1) f.push_back(x);
        check(hk.left_swappable()[u]==(maxMatching(l+r,f)==match),"left swappable");
    }
    for(int v=0;v<r;v++){
        vector<pii> f; for(auto x:be) if(x.second!=l+v+1) f.push_back(x);
        check(hk.right_swappable()[v]==(maxMatching(l+r,f)==match),"right swappable");
    }
    l=rnd(1,4); r=rnd(l,6); vector<vector<ll>> cost(l,vector<ll>(r));
    for(auto &row:cost) for(auto &c:row) c=rnd(-10,10);
    vi perm(r); iota(perm.begin(),perm.end(),0); ll opt=LLONG_MAX;
    do{ll z=0;for(int i=0;i<l;i++)z+=cost[i][perm[i]];opt=min(opt,z);}while(next_permutation(perm.begin(),perm.end()));
    auto [hc,hm]=hungarian(cost); check(hc==opt && assignment_feasible(cost,hm,100),"Hungarian");
    n=rnd(2,5);s=0;t=n-1;
    vector<Arc> arcs;
    auto dag=randDAG(n,rnd(0,min(7,n*(n-1)/2)));
    for(auto [u,v]:dag) arcs.push_back({u-1,v-1,0,(int)rnd(0,2),(int)rnd(-4,4)});
    auto oracle=enumerate(n,arcs,s,t);
    int k=rnd(0,5);
    MCMF m(n),prof(n);
    for(auto x:arcs){m.add_edge(x.u,x.v,x.hi,x.c);prof.add_edge(x.u,x.v,x.hi,x.c);}
    auto it=prev(oracle.upper_bound(k));
    check(m.min_cost_flow(s,t,k)==make_pair((ll)it->first,it->second),"MCMF exact/partial");
    ll best=0;for(auto [f,c]:oracle) best=min(best,c);
    auto [pf,pc]=prof.min_cost_profitable_flow(s,t);
    check(pc==best && oracle.count(pf) && oracle[pf]==pc,"MCMF optional");
    arcs.clear();
    for(int i=0;i<7;i++){int lo=rnd(0,1);arcs.push_back({(int)rnd(0,n-1),(int)rnd(0,n-1),lo,(int)rnd(lo,2),0});}
    oracle=enumerate(n,arcs,s,t);
    auto make=[&](){LowerBoundFlow b(n);for(auto x:arcs)b.add_edge(x.u,x.v,x.lo,x.hi);return b;};
    auto mx=make(),mn=make(),ex=make(),circ=make();
    auto [ok,flow]=mx.max_flow(s,t); auto [ok2,low]=mn.min_flow(s,t);
    check(ok==!oracle.empty() && ok2==ok,"lower-bound feasibility");
    if(ok){
        check(flow==oracle.rbegin()->first && low==oracle.begin()->first,"lower-bound min/max");
        check(mx.getMinCut(s).value==flow,"lower-bound cut");
        ll total=0;for(auto [path,f]:mx.get_flow_paths(s,t)) total+=f;
        check(total==flow,"lower-bound decomposition");
        vi b(n);
        for(int i=0;i<(int)arcs.size();i++){auto x=arcs[i]; ll f=mx.edge_flow(i);check(x.lo<=f&&f<=x.hi,"lower-bound capacity");b[x.u]+=f;b[x.v]-=f;}
        for(int u=0;u<n;u++)check(b[u]==(u==s?flow:u==t?-flow:0),"lower-bound conservation");
    }
    check(ex.exact_flow(s,t,k)==bool(oracle.count(k)),"lower-bound exact");
    check(circ.feasible_circulation()==bool(oracle.count(0)),"circulation");
}
int main(int argc,char** argv){
    int count=argc>1?atoi(argv[1]):1000;
    ll start=argc>2?atoll(argv[2]):1;
    bool hao=argc>3 && string(argv[3])=="hao";
    for(seed=start;seed<start+count;seed++){rng.seed(seed);run(hao);}
    cout<<"PASS "<<count<<" seeds, "<<checks<<" assertions\n";
}
