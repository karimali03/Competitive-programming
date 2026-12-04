// Global Minimum Cut - Stoer-Wagner O(V^3)
// Divide vertices into 2 nonempty groups, minimizing the sum of crossing edge weights.
//
// Ideas:
// - Minimum edges/cost to disconnect an undirected graph.
// - Split vertices into 2 groups with minimum separation penalty.
// - Find the weakest connection in a network (edge connectivity).
// - Find the minimum K such that removing edges of total cost K can disconnect the graph.
// - Contract vertices that must stay together before finding the cut.
//
// Difference:
// - Global Min Cut: choose ANY 2 nonempty groups (no fixed s, t).
// - S-T Min Cut: separate specific vertices s and t (use Max Flow).
// - Vertex Cut: remove vertices instead of edges.
// - Global Min Cut does NOT guarantee balanced group sizes.
//
// Notes: Undirected graph, nonnegative weights, missing edges = 0.
// Returns {minimum cut cost, vertices on one side}.

// O(n^3) time, O(n^2) space. n>=2, symmetric nonnegative matrix, zero diagonal.
// Sum of capacities must fit long long. Return side is nonempty and proper.
template<class T>
pair<long long, vi> globalMinCut(const vector<vector<T>>& input) {
    int n=input.size(); assert(n>=2);
    vector<vector<long long>> mat(n,vector<long long>(n));
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) if(i!=j) mat[i][j]=input[i][j];
    vi active(n); iota(active.begin(),active.end(),0);
    vector<vi> groups(n);
    for(int i=0;i<n;i++) groups[i]={i};
    pair<long long,vi> best={LLONG_MAX,{}};
    while(active.size()>1) {
        vector<long long> w(n);
        vector<bool> used(n);
        int prev=-1;
        for(int i=0;i<(int)active.size();i++) {
            int v=-1;
            for(int u:active) if(!used[u] && (v==-1 || w[u]>w[v])) v=u;
            if(i+1==(int)active.size()) {
                if(best.second.empty() || w[v]<best.first) best={w[v],groups[v]};
                for(int u:active) if(u!=v && u!=prev)
                    mat[prev][u]=mat[u][prev]=mat[prev][u]+mat[v][u];
                groups[prev].insert(groups[prev].end(),groups[v].begin(),groups[v].end());
                active.erase(find(active.begin(),active.end(),v));
                break;
            }
            used[v]=true; prev=v;
            for(int u:active) if(!used[u]) w[u]+=mat[v][u];
        }
    }
    return best;
}

// Directed Global Min Cut: O(V * T_flow)
// Divide vertices into 2 nonempty groups, minimizing outgoing cut capacity.
// Fix any vertex r, run maxFlow(r, v) and maxFlow(v, r) for every v != r.
// Both directions matter because minCut(u, v) != minCut(v, u).
// Reset the flow graph before each run.
// Answer = minimum over all 2*(V-1) runs.


