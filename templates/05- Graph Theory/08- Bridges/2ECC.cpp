/*
    ==================== 2-EDGE CONNECTED COMPONENTS ====================

    Use this template for UNDIRECTED graphs when the problem involves:

    - bridges
    - removing one edge / edge failures
    - edges that MUST appear on every path
    - two edge-disjoint paths
    - compressing a graph into a tree
    - doing subtree DP / LCA / path queries between bridge-separated parts

    MAIN IDEA:
        Remove all bridges.
        The remaining connected parts are 2-edge-connected components (2-ECC).

        Compress every 2-ECC into one node:

            cyclic part --- bridge --- cyclic part --- bridge --- part

        becomes:

                 A -------- B -------- C

        This compressed graph is the BRIDGE TREE
        (bridge FOREST if the original graph is disconnected).


    ==================== INPUT ====================

    vector<pair<int,int>> edges;   // 0-indexed, edges[id] = {u, v}
    TwoECC ecc(n, edges);

    Parallel edges and self-loops are allowed.
    If you only have an adjacency list, build the edge list first
    (edge IDs are what make parallel edges work).


    ==================== OUTPUT ====================

    ecc.k                  -> number of 2-ECCs (= nodes of the bridge tree)

    ecc.comp_id[v]         -> 2-ECC of vertex v, in [0, k)
                              comp_id[u] == comp_id[v]  <=>  no bridge separates u and v
                              (and they are connected)

    ecc.bridges            -> list of bridge edge IDs
    ecc.is_bridge[e]       -> whether edge e is a bridge

    ecc.TwoEdgeCC[c]       -> vertices inside component c
    ecc.TwoEdgeCCEdges[c]  -> non-bridge edge IDs inside component c

    ecc.tree[c]            -> bridge tree, list of {neighbor component, bridge edge ID}
                              Compact IDs 0..k-1, so arrays of size k work.
                              Each bridge appears once in each direction.


    ==================== COMMON USES ====================

    1) Check if u and v are in same 2-ECC:

        if(ecc.comp_id[u] == ecc.comp_id[v]) {
            // no bridge separates them
            // there are 2 edge-disjoint paths between them
        }


    2) Process every bridge:

        for(int e : ecc.bridges) {
            auto [u, v] = edges[e];
        }


    3) Number of unavoidable edges (bridges) on every u-v path:

        = distance between comp_id[u] and comp_id[v] in ecc.tree
          (depth + LCA)


    4) Vertex weights:

        vector<ll> compWeight(ecc.k);
        for(int v = 0; v < n; v++)
            compWeight[ecc.comp_id[v]] += w[v];

        Then do tree DP on ecc.tree.


    5) "Remove edge e and calculate something on both sides":

        Only bridges can split the graph.
        Root the bridge tree, compute subtree sums, and for each tree edge
        {child, eid} the answer for bridge eid uses
            sub[child]  and  total - sub[child].
        Non-bridge edges: removing them changes nothing.


    6) Minimum edges to add so the graph has NO bridges (connected graph):

        L = number of leaves of the bridge tree (nodes with degree 1)

        k == 1  -> answer 0
        else    -> answer (L + 1) / 2

        Disconnected graph: handle each tree of the forest
        (isolated components need extra edges to connect first).


    ==================== LOW-LINK RULES ====================

    tin[v] = DFS entry time

    low[v] = smallest tin reachable from v's DFS subtree
             without using the parent EDGE

    For DFS edge v -> u:

        low[u] > tin[v]
            => (v,u) is a BRIDGE

    When:

        low[v] == tin[v]

    v is the top of one 2-ECC.
    Pop the DFS stack until v to create that component.


    ==================== IMPORTANT DETAILS ====================

    * Skip the parent EDGE, not the parent VERTEX:

            if(eid == parent_edge) continue;     // correct
            if(u == p) continue;                 // WRONG with parallel edges

      With  v ===== u  one edge is the tree edge,
      the other must be treated as a back edge (so neither is a bridge).

    * The bridge tree is a FOREST if the graph is disconnected.
      Run tree DP from every unvisited component.

    * dfs() is recursive, depth up to n.
      Fine on Codeforces (256 MB stack). On judges with small stacks
      (e.g. 8 MB) a long path graph with n >= ~2e5 can overflow.


    ==================== MEMORY TRIGGER ====================

    If the statement says:

        "remove one edge"
        "edge must be used"
        "edge failure"
        "two edge-disjoint paths"
        "bridge"
        "add edges so graph has no bridges"

    THINK:

        BRIDGES
           ↓
        2-ECC
           ↓
        COMPRESS
           ↓
        BRIDGE TREE
           ↓
        TREE ALGORITHM

    Core takeaway:

        "If bridges are the only difficult edges,
         compress everything between bridges."
*/
struct TwoECC {
    int n, k, timer;

    vector<pair<int,int>> edges;           // edges[id] = {u, v}
    vector<vector<pair<int,int>>> g;       // g[v] = {to, edge_id}

    vector<int> tin, low;
    vector<int> comp_id;                   // compact component index of vertex

    vector<int> bridges;                   // bridge edge IDs
    vector<bool> is_bridge;

    vector<int> st;                        // DFS vertex stack

    vector<vector<int>> TwoEdgeCC;         // vertices in each 2-ECC
    vector<vector<int>> TwoEdgeCCEdges;    // non-bridge edge IDs in each 2-ECC

    vector<vector<pair<int,int>>> tree;    // tree[c] = {neighbor comp, bridge edge ID}

    // Builds the adjacency list from the edge list, runs the DFS from every
    // unvisited vertex (so disconnected graphs work), then builds the bridge tree.
    // n = number of vertices, ed = 0-indexed undirected edges (parallel/self-loops OK).
    TwoECC(int n, const vector<pair<int,int>> &ed) : n(n), k(0), timer(0), edges(ed) {
        int m = edges.size();

        g.assign(n, {});
        for(int i = 0; i < m; i++) {
            auto [u, v] = edges[i];
            g[u].push_back({v, i});
            g[v].push_back({u, i});
        }

        tin.assign(n, -1);
        low.assign(n, -1);
        comp_id.assign(n, -1);
        is_bridge.assign(m, false);

        for(int i = 0; i < n; i++)
            if(tin[i] == -1)
                dfs(i, -1);

        k = TwoEdgeCC.size();
        build();
    }

    // Tarjan low-link DFS.
    // - parent_edge: ID of the edge used to enter v (-1 for a root).
    //   Only that edge is skipped, so parallel edges count as back edges.
    // - Marks bridges (low[u] > tin[v]).
    // - When low[v] == tin[v], v is the top of a 2-ECC: pops the stack down to v
    //   and records that component.
    void dfs(int v, int parent_edge) {
        tin[v] = low[v] = timer++;
        st.push_back(v);

        for(auto [u, eid] : g[v]) {
            if(eid == parent_edge) continue;

            if(tin[u] != -1) {                 // back edge (or finished descendant: harmless)
                low[v] = min(low[v], tin[u]);
            }
            else {                             // tree edge
                dfs(u, eid);
                low[v] = min(low[v], low[u]);

                if(low[u] > tin[v]) {
                    bridges.push_back(eid);
                    is_bridge[eid] = true;
                }
            }
        }

        if(low[v] == tin[v]) {
            int cid = TwoEdgeCC.size();
            vector<int> comp;

            while(true) {
                int u = st.back();
                st.pop_back();

                comp.push_back(u);
                comp_id[u] = cid;

                if(u == v) break;
            }

            TwoEdgeCC.push_back(comp);
        }
    }

    // Runs after the DFS. Goes over every edge once:
    // - both ends in the same component -> internal edge, goes to TwoEdgeCCEdges
    // - different components            -> bridge, becomes a bridge-tree edge
    //   (stored in both directions together with its edge ID)
    void build() {
        TwoEdgeCCEdges.assign(k, {});
        tree.assign(k, {});

        for(int eid = 0; eid < (int)edges.size(); eid++) {
            auto [u, v] = edges[eid];
            int cu = comp_id[u], cv = comp_id[v];

            if(cu == cv) {
                TwoEdgeCCEdges[cu].push_back(eid);
            }
            else {
                tree[cu].push_back({cv, eid});
                tree[cv].push_back({cu, eid});
            }
        }
    }

    // Minimum number of edges to add so the graph has no bridges.
    // Assumes the original graph is CONNECTED (bridge tree is one tree).
    int min_edges_to_bridgeless() const {
        if(k == 1) return 0;
        int leaves = 0;
        for(int c = 0; c < k; c++)
            if(tree[c].size() == 1) leaves++;
        return (leaves + 1) / 2;
    }
};