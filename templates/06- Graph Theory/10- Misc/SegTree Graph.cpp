/*
 ============================================================================
  SEGMENT TREE GRAPH  (range edges + shortest paths)
 ============================================================================
  WHAT IT SOLVES
    Shortest paths where edges connect RANGES of nodes:
      - u  -> every v in [l, r]           NodeToRange
      - every v in [l, r] -> u            RangeToNode
      - every a in [l1,r1] -> every b in [l2,r2]   RangeToRange
    Adding these edges naively is O(n) per edge (O(n*q) total).
    Here each range edge becomes O(log n) real edges.

  NODE IDS
    * Real nodes are 1..n (1-indexed!). The leaves of both trees ARE the real
      nodes, so dist[i] for i in [1..n] is the answer for node i.
    * Ids > n are internal tree nodes / auxiliary nodes -> ignore them.

  HOW IT WORKS
    out-tree: parent -> children (weight 0). Reaching out[p] = reaching all of [l,r].
    in-tree : children -> parent (weight 0). Any node in [l,r] reaches in[p] for free.

  COMPLEXITY
    build ...................... O(n),   about 3n nodes, 4n edges
    AddEdge .................... O(1)
    NodeToRange / RangeToNode .. O(log n) edges added (at most 2 log n)
    RangeToRange ............... O(log n) edges + 1 extra node
    Dijkstra / MultiDijkstra ... O((V + E) log V),  V ~ 3n + q,  E ~ 4n + q*log n
    ZeroOneBFS ................. O(V + E)   (all weights must be 0 or 1)
    GetPath .................... O(path length)
    Memory: about 4n + 2q*log n edges. With n, q = 2e5 that is about 8e6 edges, so it fits.

  CONTEST IDEAS / PATTERNS
    1. "From i you can go to any j in [l, r] with cost w" -> NodeToRange.
    2. "Jump from i to any j with |i - j| <= a[i]"
         -> NodeToRange(i, max(1, i - a[i]), min(n, i + a[i]), 1), then BFS.
    3. CF 786B "Legacy" = textbook (types 1, 2, 3 map to the three functions).
    4. "every node in [l1,r1] connects to every node in [l2,r2] with cost w"
       -> RangeToRange (only 1 extra node, NOT (r1-l1+1)*(r2-l2+1) edges).
    5. Distance from every node TO a target t: build a second instance with
       every edge reversed (NodeToRange <-> RangeToNode, swap the two ranges
       in RangeToRange) and run Dijkstra from t there.
    6. Edges defined by VALUE ranges (u -> every v with a[v] in [x, y]):
       sort nodes by value, map them to positions 1..n; then value ranges
       become index ranges (use lower_bound to get [l, r]).
    7. Unweighted / 0-1 weights -> ZeroOneBFS (faster than Dijkstra).
    8. Several start nodes / "nearest special node" -> MultiDijkstra.
    9. Undirected range edge between u and [l,r]: call both NodeToRange and
       RangeToNode.
   10. Connectivity only (can u reach v?): ZeroOneBFS with any weight, check < INF.
    Gotchas:
      - Weights must be >= 0 (Dijkstra).
      - Check that 1 <= l <= r <= n before calling; swap or skip empty ranges.
      - NodeToRange(u, u, u, w) is fine (just an edge u -> u).
 ============================================================================
*/
struct Edge{
    int to;
    ll w;
};
const ll INF = (1LL << 62);

struct SegTreeGraph{
    int n;              // number of real nodes (1..n)
    int nodes;          // current total node count (real + tree + aux)
    vector<int> in,out; // in[p] / out[p]: graph id of segment-tree position p
    vector<vector<Edge>> g;
    vector<int> par;    // filled by Dijkstra / ZeroOneBFS, used by GetPath

    // Create the graph for real nodes 1..n.  O(n)
    SegTreeGraph(int n):n(n){
        assert(n > 0);
        nodes = n;
        in.resize(4 * n + 5);
        out.resize(4 * n + 5);
        g.resize(3 * n + 5);
        build(1,1,n);
    }

    // Raw directed edge between ANY two graph ids.  O(1)
    void add(int from,int to,ll w){
        if(max(from,to) >= (int)g.size()) g.resize(max(from,to) + 1);
        g[from].push_back({to,w});
    }

    // Directed edge between two REAL nodes u -> v.  O(1)
    void AddEdge(int u,int v,ll w){ add(u,v,w); }

    // Undirected edge between two real nodes.  O(1)
    void AddUndirected(int u,int v,ll w){ add(u,v,w); add(v,u,w); }

    // Creates a new empty helper node and returns its id. Useful when you
    // want to build your own "hub" (e.g. many sources -> hub -> many ranges).
    int NewNode(){
        int id = ++nodes;
        if(id >= (int)g.size()) g.resize(id + 1);
        return id;
    }

    void build(int p,int l,int r){
        if(l == r){
            in[p] = out[p] = l; return;   // leaf = real node l
        }
        int mid = (l+r) >> 1;
        build(p*2,l,mid);
        build(p*2+1,mid+1,r);
        in[p] = ++nodes;
        out[p] = ++nodes;
        // out-tree: parent -> children
        add(out[p],out[p*2],0); add(out[p],out[p*2+1],0);
        // in-tree: children -> parent
        add(in[p*2],in[p],0); add(in[p*2+1],in[p],0);
    }

    // u -> every node in [ql, qr] with cost w.   O(log n)
    // (u can be a real node OR an aux node from NewNode)
    void NodeToRange(int u,int ql,int qr,ll w,int p,int l,int r){
        if(ql <= l && qr >= r){
            add(u,out[p],w);
            return;
        }
        int mid = (l+r) >> 1;
        if(ql <= mid) NodeToRange(u,ql,qr,w,p*2,l,mid);
        if(qr > mid)  NodeToRange(u,ql,qr,w,p*2+1,mid+1,r);
    }
    void NodeToRange(int u,int ql,int qr,ll w){
        if(ql > qr) return;
        NodeToRange(u,ql,qr,w,1,1,n);
    }

    // every node in [ql, qr] -> u with cost w.   O(log n)
    void RangeToNode(int u,int ql,int qr,ll w,int p,int l,int r){
        if(ql <= l && qr >= r){
            add(in[p],u,w);
            return;
        }
        int mid = (l+r) >> 1;
        if(ql <= mid) RangeToNode(u,ql,qr,w,p*2,l,mid);
        if(qr > mid)  RangeToNode(u,ql,qr,w,p*2+1,mid+1,r);
    }
    void RangeToNode(int u,int ql,int qr,ll w){
        if(ql > qr) return;
        RangeToNode(u,ql,qr,w,1,1,n);
    }

    // u <-> every node in [ql, qr] (both directions) with cost w.  O(log n)
    void NodeRangeBoth(int u,int ql,int qr,ll w){
        NodeToRange(u,ql,qr,w);
        RangeToNode(u,ql,qr,w);
    }

    // every a in [l1, r1] -> every b in [l2, r2] with cost w.  O(log n), +1 node
    // (cost w is paid once: range -> aux costs w, aux -> range costs 0)
    void RangeToRange(int l1,int r1,int l2,int r2,ll w){
        if(l1 > r1 || l2 > r2) return;
        int aux = NewNode();
        RangeToNode(aux,l1,r1,w);
        NodeToRange(aux,l2,r2,0);
    }

    // Both directions between two ranges with cost w.  O(log n), +2 nodes
    void RangeRangeBoth(int l1,int r1,int l2,int r2,ll w){
        RangeToRange(l1,r1,l2,r2,w);
        RangeToRange(l2,r2,l1,r1,w);
    }

    // Shortest distances from ONE source.  O((V+E) log V)
    // Returns a vector of size nodes+1. Only read dist[1..n]. INF = unreachable.
    vector<ll> Dijkstra(int src){
        return MultiDijkstra({{src, 0}});
    }

    // Several sources, each with its own starting cost {node, startDist}.
    // E.g. "nearest hospital": pass every hospital with 0.  O((V+E) log V)
    vector<ll> MultiDijkstra(const vector<pair<int,ll>>& sources){
        vector<ll> dist(nodes+1,INF);
        par.assign(nodes+1,-1);
        priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<>> q;
        for(auto [s,d0] : sources){
            if(d0 < dist[s]){ dist[s] = d0; q.push({d0,s}); }
        }
        while(!q.empty()){
            auto [d,v] = q.top(); q.pop();
            if(d != dist[v]) continue;
            for(auto &e : g[v]){
                assert(e.w >= 0);
                if(e.w < INF - d && dist[e.to] > d + e.w){
                    dist[e.to] = d + e.w;
                    par[e.to] = v;
                    q.push({dist[e.to],e.to});
                }
            }
        }
        return dist;
    }

    // 0-1 BFS: use when EVERY weight you added is 0 or 1 (tree edges are 0).
    // O(V + E), faster than Dijkstra. Same return format as Dijkstra.
    vector<ll> ZeroOneBFS(int src){
        vector<ll> dist(nodes+1,INF);
        par.assign(nodes+1,-1);
        deque<int> dq;
        dist[src] = 0; dq.push_back(src);
        while(!dq.empty()){
            int v = dq.front(); dq.pop_front();
            for(auto &e : g[v]){
                assert(e.w == 0 || e.w == 1);
                if(dist[e.to] > dist[v] + e.w){
                    dist[e.to] = dist[v] + e.w;
                    par[e.to] = v;
                    if(e.w == 0) dq.push_front(e.to);
                    else dq.push_back(e.to);
                }
            }
        }
        return dist;
    }

    // After Dijkstra / MultiDijkstra / ZeroOneBFS: the REAL nodes on the
    // shortest path from the source to t, in order (tree/aux nodes removed).
    // Returns {} if t is unreachable.  O(path length)
    vector<int> GetPath(int t, const vector<ll>& dist){
        if(dist[t] >= INF) return {};
        vector<int> path;
        for(int v = t; v != -1; v = par[v])
            if(v <= n) path.push_back(v);
        reverse(path.begin(), path.end());
        return path;
    }

    // Number of nodes currently in the graph (for debugging / memory checks).
    int TotalNodes() const { return nodes; }
};

/* ---------------- Example: CF 786B "Legacy" ----------------
   type 1: v u w        -> AddEdge(v, u, w)
   type 2: v l r w      -> NodeToRange(v, l, r, w)
   type 3: v l r w      -> RangeToNode(v, l, r, w)
   print dist from s, -1 if unreachable.
*/
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n, q, s;
    cin >> n >> q >> s;
    SegTreeGraph G(n);
    while(q--){
        int t; cin >> t;
        if(t == 1){
            int v, u; ll w; cin >> v >> u >> w;
            G.AddEdge(v, u, w);
        } else {
            int v, l, r; ll w; cin >> v >> l >> r >> w;
            if(t == 2) G.NodeToRange(v, l, r, w);
            else       G.RangeToNode(v, l, r, w);
        }
    }
    auto dist = G.Dijkstra(s);
    for(int i = 1; i <= n; i++)
        cout << (dist[i] >= INF ? -1 : dist[i]) << " \n"[i == n];
}
