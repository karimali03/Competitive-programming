/*
==================== GRAPH CONNECTIVITY — QUICK REFERENCE ====================

[0] WHICH TOOL?   (problem says ...                    → use ...)
  "remove one EDGE, still connected?"                 → bridges / 2ECC (bridge tree)   [TwoECC]
  "remove one VERTEX, still connected?"               → articulation pts / block-cut tree [BCC]
  "orient edges so everyone reaches everyone"         → possible ⇔ connected + no bridges
  "u and v reach each other" / cycles in digraph      → SCC + condensation DAG
  "DP / longest path on digraph that has cycles"      → condense SCCs, DP in topo order
  "boolean choices + pairwise constraints"            → 2-SAT                          [TwoSat]
  "min edges to make digraph strongly connected"      → 0 if 1 SCC, else max(#src, #sink)
                                                         of condensation (global, NOT per WCC)
  "min edges to make conn. undirected graph 2-edge-connected"
                                                      → bridge tree: 0 if 1 node, else ceil(leaves/2)
  "connected ignoring directions" (dir. Euler path)   → WCC via DSU

[1] DFS TREE
  Undirected: only TREE + BACK edges (no forward/cross).
    → every non-tree edge closes a cycle with the tree path.
  Directed: tree, back (→ ancestor), forward (→ descendant), cross (→ finished node, other branch).
    Digraph has a cycle ⇔ DFS finds a back edge (to a node still on the stack).
  Robbins: undirected G strongly orientable ⇔ G CONNECTED and has NO BRIDGES.
    Construction: orient each edge in the direction DFS first walks it
    (tree edges parent→child, back edges descendant→ancestor).

[2] BRIDGES & ARTICULATION POINTS            O(n + m), one DFS
  tin[v] = discovery time
  low[v] = min tin reachable from v's subtree using at most one back edge
  Bridge (v,to), to = child:         low[to] >  tin[v]
  Cut vertex v (not root):           ∃ child with low[to] >= tin[v]
  Cut vertex v (root):               ≥ 2 DFS children
  Facts:
   - edge is a bridge ⇔ it lies on no cycle
   - edge e separates s,t ⇔ e is a bridge on the s–t path of the bridge tree
   - contract 2-edge-connected comps → bridge tree (forest if G disconnected)
  PITFALLS:
   - MULTI-EDGES: skip the parent EDGE by id, not the parent VERTEX
     (otherwise a doubled edge u–v is wrongly reported as a bridge)
   - G may be disconnected: start DFS from every unvisited node

[3] WCC                                       O(n + m) or DSU
  Components after ignoring directions. Nodes in one WCC need NOT reach each other.
  Every SCC lies inside exactly one WCC.
  Use for: "one piece?" checks (directed Euler path: all edges in one WCC
  + in/out degree conditions), splitting into independent subproblems.

[4] SCC                                       O(n + m)
  Maximal set with PATHS u⇝v and v⇝u for every pair.
  size > 1 ⇒ contains a cycle; size 1 ⇒ on a cycle only via a SELF-LOOP.
  Condensation (SCC graph) is a DAG; add edge comp[u]→comp[v] when they differ
  (dedupe if counting degrees matters... it doesn't for src/sink counts).
  Tarjan:   SCC ids come out in REVERSE topological order (first found = a sink).
  Kosaraju: pass 1 on G (finish order), pass 2 on reversed G by decreasing finish
            → SCCs come out in TOPOLOGICAL order.
  2-SAT: x and ¬x in same SCC ⇒ UNSAT.
         Else with TARJAN ids:   x = (comp[x] < comp[¬x])
              with KOSARAJU ids: x = (comp[x] > comp[¬x])

[!] GENERAL PITFALLS
  - Recursion depth: n ~ 1e6 can overflow the stack → iterative DFS (or raise stack limit).
  - Multi-test: reset tin, low, vis, comp, timer, adjacency.
  - Check whether input allows self-loops / multi-edges, and 0- vs 1-indexing.
=============================================================================
*/