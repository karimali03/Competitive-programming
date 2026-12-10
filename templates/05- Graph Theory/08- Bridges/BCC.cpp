/*
    ================= BICONNECTED COMPONENTS / BLOCK-CUT TREE =================

    VERTEX version of the bridge-tree idea.

        Edge failure   : bridges            -> 2-edge-connected comps -> Bridge Tree   (use TwoECC)
        Vertex failure : articulation points -> biconnected comps (BCC) -> Block-Cut Tree (use THIS)


    ================= WHEN TO USE =================

    UNDIRECTED graph (multi-edges & self-loops allowed) and the statement says:

        - "remove one VERTEX / city / router"
        - cut vertex / articulation point
        - "vertex that every u -> v path must pass through"
        - "can we go from a to b avoiding c?"
        - connectivity after one vertex fails
        - simple cycles / cactus graphs (every simple cycle lies inside ONE block)

    THINK:  articulation point -> BCC -> Block-Cut Tree -> tree algorithm (LCA, path sums, DP)


    ================= DEFINITIONS =================

    Block (BCC) = maximal set of EDGES with no single vertex whose removal disconnects it.
        - every edge belongs to exactly ONE block
        - a vertex belongs to SEVERAL blocks  <=>  it is a cut vertex
        - a single bridge is its own block (2 vertices, 1 edge)

        triangle(a,b,x) --- triangle(x,c,d)    BCC1 = {a,b,x}, BCC2 = {x,c,d}, x is shared

    Unlike 2ECC, blocks OVERLAP at cut vertices, so we cannot just shrink
    each block to one node like the bridge tree. Instead use TWO node kinds:

        cut-vertex node x  ----  block node B     iff x belongs to B

        BCC1 -- x -- BCC2 -- y -- BCC3            (tree, or forest if graph disconnected)


    ================= LOW-LINK RULES =================

    For DFS tree edge u -> v:
        low[v] >= tin[u]  => v's subtree cannot reach above u without passing through u,
                             so u closes a block (u is a cut vertex, unless u is root)
        low[v] >  tin[u]  => edge (u,v) is a BRIDGE
    Root is a cut vertex  <=>  it has >= 2 DFS children.


    ================= OUTPUT =================

    BlockCut g(n, edges);           // vertices 0..n-1, edges = vector<pair<int,int>>

    g.is_cutpoint[v]                // true if v is an articulation point
    g.comps()                       // number of blocks
    g.BCC[k]                        // edge ids of block k
    g.BCC_vertices[k]               // distinct vertices of block k
    g.tree                          // Block-Cut Tree adjacency (forest)
    g.id[v]                         // BCT node of original vertex v
                                    //   cut vertex     -> v itself
                                    //   non-cut vertex -> its block node

    Have an adjacency list instead?  Build edges with  if (u < v) edges.push_back({u,v});
    (u < v keeps each edge once; parallel edges stay as separate copies.)
    g.block_node(k) = n + k         // BCT node of block k
    g.is_block(x)                   // BCT node x is a block (x >= n)

    BCT node layout:
        0 .. n-1        cut-vertex nodes (non-cut indices stay EMPTY, never root a DFS there)
        n .. n+B-1      block nodes, block k <-> node n+k
    Isolated vertices get their own block with 0 edges and 1 vertex.
    Self-loops are ignored (they belong to no block).


    ================= COMMON USAGE =================

    1) Components after removing cut vertex c: its component splits into tree[c].size() pieces.

    2) Must every u -> v path pass through c?  (u,v,c distinct, same component)
           c is cut  AND  c lies on the BCT path id[u] ... id[v].

    3) Number of cut vertices strictly between u and v:
           LCA on BCT, weight 1 on cut nodes, path sum; subtract u / v if they are cut.

    4) Bridges     : blocks with BCC[k].size() == 1.
       Simple cycle: block with E == V (E = BCC[k].size(), V = BCC_vertices[k].size()).
                     (2 parallel edges u-v also give E == V == 2.)
       Cactus      : every block is a single edge or a simple cycle.

    5) Many vertex-deletion queries: compress to BCT, then solve tree path / subtree queries.

    6) Any two vertices of a block with >= 3 vertices lie on a common simple cycle.
       If a block is NOT bipartite, every vertex in it lies on some odd cycle.

    Complexity: O(n + m).  Recursive DFS: depth up to n (raise stack limit for n ~ 1e6).
*/
struct BlockCut {
    int n, timer, bct_n;
    vector<pair<int,int>> edges;              // edges[id] = {u, v}
    vector<vector<pair<int,int>>> adj;        // adj[u] = {to, edge_id}
    vector<int> tin, low, st;                 // st = stack of edge ids
    vector<bool> is_cutpoint;

    vector<vector<int>> BCC;                  // BCC[k] = edge ids of block k
    vector<vector<int>> BCC_vertices;         // BCC_vertices[k] = distinct vertices of block k

    vector<vector<int>> tree;                 // Block-Cut Tree
    vector<int> id;                           // original vertex -> BCT node

    // Build everything: articulation points, blocks, Block-Cut Tree.
    BlockCut(int n, const vector<pair<int,int>>& ed) : n(n), timer(0), edges(ed) {
        adj.assign(n, {});
        for (int i = 0; i < (int)edges.size(); i++) {
            auto [u, v] = edges[i];
            if (u == v) continue;             // self-loop: not part of any block
            adj[u].push_back({v, i});
            adj[v].push_back({u, i});
        }
        tin.assign(n, 0);
        low.assign(n, 0);
        is_cutpoint.assign(n, false);

        for (int i = 0; i < n; i++)
            if (!tin[i]) dfs(i, -1);

        build_tree();
    }

    // Tarjan DFS: computes tin/low, marks cut vertices, pops one block
    // off the edge stack every time low[v] >= tin[u] on a tree edge u -> v.
    // Skips the parent EDGE (not parent vertex) so parallel edges work.
    void dfs(int u, int parent_edge) {
        tin[u] = low[u] = ++timer;
        int children = 0;

        for (auto [v, eid] : adj[u]) {
            if (eid == parent_edge) continue;

            if (!tin[v]) {                    // tree edge
                children++;
                st.push_back(eid);
                dfs(v, eid);
                low[u] = min(low[u], low[v]);

                if (low[v] >= tin[u]) {       // u separates v's subtree -> new block
                    if (parent_edge != -1) is_cutpoint[u] = true;
                    vector<int> comp;
                    while (true) {
                        int e = st.back(); st.pop_back();
                        comp.push_back(e);
                        if (e == eid) break;
                    }
                    BCC.push_back(comp);
                }
            } else if (tin[v] < tin[u]) {     // back edge to ancestor (pushed once, from below)
                st.push_back(eid);
                low[u] = min(low[u], tin[v]);
            }
        }

        if (parent_edge == -1 && children > 1) is_cutpoint[u] = true;
    }

    // Collect distinct vertices of each block (O(m) with a marker array),
    // add 1-vertex blocks for isolated vertices, then connect
    // cut vertex c <-> block k  iff  c belongs to block k.
    void build_tree() {
        vector<int> mark(n, -1);
        BCC_vertices.assign(BCC.size(), {});
        for (int k = 0; k < (int)BCC.size(); k++) {
            for (int e : BCC[k]) {
                for (int x : {edges[e].first, edges[e].second}) {
                    if (mark[x] != k) {
                        mark[x] = k;
                        BCC_vertices[k].push_back(x);
                    }
                }
            }
        }

        // isolated vertices (degree 0, or only self-loops) -> own block
        for (int u = 0; u < n; u++) {
            if (adj[u].empty()) {
                BCC.push_back({});
                BCC_vertices.push_back({u});
            }
        }

        tree.assign(n + BCC.size(), {});
        id.assign(n, -1);
        bct_n = n + BCC.size();

        for (int k = 0; k < (int)BCC.size(); k++) {
            int block = n + k;
            for (int u : BCC_vertices[k]) {
                if (is_cutpoint[u]) {
                    tree[u].push_back(block);
                    tree[block].push_back(u);
                    id[u] = u;
                } else {
                    id[u] = block;
                }
            }
        }
    }

    // Number of blocks (including 1-vertex blocks of isolated vertices).
    int comps() const { return BCC.size(); }

    // BCT node index of block k.
    int block_node(int k) const { return n + k; }

    // True if BCT node x is a block node, false if it is a cut-vertex node.
    bool is_block(int x) const { return x >= n; }
};