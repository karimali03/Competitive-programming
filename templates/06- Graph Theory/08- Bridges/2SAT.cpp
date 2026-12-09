/*
    ==================== 2-SAT ====================

    Use this template when every variable is TRUE/FALSE and every
    constraint involves AT MOST TWO variables:

    - "choose one of two options for each item"   (left/right, up/down, A/B)
    - "if X then Y"
    - "X and Y can't both happen"                  (conflicts)
    - "exactly one of X, Y"
    - "X must be the same as / different from Y"
    - "at most one item in this group"             (AT_MOST_ONE_TRUE, O(k))

    NOT 2-SAT:
    - "at least one of THREE OR MORE"              (that's 3-SAT, NP-hard)
    - "exactly one of a group of size >= 3"        (needs at-least-one of k)
    - counting / optimizing the number of true variables


    ==================== MAIN IDEA ====================

    Every variable x has 2 vertices:  x  and  !x.

    A clause (a OR b) becomes two implications:
        !a -> b
        !b -> a

    Find SCCs of the implication graph.

        x and !x in the same SCC  =>  UNSATISFIABLE

    Otherwise set x = TRUE if comp[x] comes later in topological order
    than comp[!x]. Tarjan numbers SCCs in REVERSE topological order
    (sinks first), so:
        x = TRUE  <=>  comp[x] < comp[!x]


    ==================== USAGE ====================

    TwoSat ts(n);                    // variables 0 .. n-1

    Every literal is (var, neg):
        (x, false) = x
        (x, true)  = !x

    ts.OR(a, 0, b, 1);               // a OR !b
    ts.IMPLIES(a, 0, b, 0);          // a -> b
    ts.MUTEX(a, 0, b, 0);            // not both a and b
    ts.XOR(a, 0, b, 0);              // exactly one of a, b
    ts.XNOR(a, 0, b, 0);             // a == b
    ts.MUST(a, 0);                   // a is true
    ts.SET(a, false);                // a is false

    vector<pair<int,bool>> grp = {{1,0},{4,0},{7,1}};
    ts.AT_MOST_ONE_TRUE(grp);        // at most one of: x1, x4, !x7
    ts.AT_MOST_ONE_FALSE(grp);       // at most one of them is false

    if(ts.solve()) {
        for(int i = 0; i < n; i++)
            cout << ts.value(i);     // a valid assignment
    } else {
        // impossible
    }


    ==================== QUICK REFERENCE ====================

        function   meaning        both true?   both false?
        --------   ------------   ----------   -----------
        OR         at least one      yes          NO
        MUTEX      not both          NO           yes
        XOR        exactly one       NO           NO
        XNOR       same value        yes          yes
        IMPLIES    A -> B         (only A=true, B=false is forbidden)

    MUTEX = "mutual exclusion": the two things clash, they can't
    both happen. Inside, it is (!A OR !B):
        if A is true -> B must be false
        if B is true -> A must be false


    ==================== IMPORTANT DETAILS ====================

    * AT_MOST_ONE_* adds auxiliary variables, so ts.n GROWS.
      Your variables keep their IDs 0..n-1. Only read those back.

    * Graph has 2 * (variables + aux) vertices. dfs() is recursive,
      depth up to that. Fine on Codeforces; on small-stack judges a
      long implication chain can overflow.

    * solve() can be called again after adding more clauses.

    * Typical modelling: every item picks choice 0 or choice 1.

        x_i = true   <=>  item i takes choice 1
        x_i = false  <=>  item i takes choice 0

      So "item i takes choice p" is the literal (i, neg = (p == 0)):
          p = 1  ->  (i, false) = x_i
          p = 0  ->  (i, true)  = !x_i

      A forbidden pair "item i with choice p AND item j with choice q":
          ts.MUTEX(i, p == 0, j, q == 0);

      Example: Ali (0) and Sara (1) pick red (0) or blue (1),
      and "both red" is not allowed:
          ts.MUTEX(0, true, 1, true);     // not (Ali red AND Sara red)


    ==================== MEMORY TRIGGER ====================

    If the statement says:

        "each ... chooses one of two"
        "if ... then ..."
        "cannot both"
        "exactly one of the two"
        "at most one in each group"
        binary search on an answer + pairwise conflicts

    THINK:

        BOOLEAN VARIABLES
              ↓
        CLAUSES OF SIZE <= 2
              ↓
        IMPLICATION GRAPH
              ↓
        SCC (x vs !x)
*/
struct TwoSat {
    int n;            // number of variables (including auxiliary ones)
    int timer;
    int scc_count;

    vector<vector<int>> adj;   // implication graph on 2n literal vertices

    vector<int> tin;
    vector<int> low;
    vector<int> comp;          // SCC id of each literal (reverse topo order)
    vector<int> st;

    vector<bool> in_stack;
    vector<bool> assignment;   // result of solve(), size n

    // Creates a solver with variables 0..variables-1 and no clauses.
    TwoSat(int variables) {
        n = variables;

        int vertices = 2 * n;

        adj.resize(vertices);
        tin.resize(vertices);
        low.resize(vertices);
        comp.resize(vertices);
        in_stack.resize(vertices);
        assignment.resize(n);
    }

    // Vertex of a literal:
    //   2*var     = x_var
    //   2*var + 1 = !x_var
    // So (literal ^ 1) is always its negation.
    int get_literal(int var, bool negated) {
        return 2 * var + negated;
    }

    // Core clause: (lit_a OR lit_b).
    // Adds the two implications  !lit_a -> lit_b  and  !lit_b -> lit_a.
    // Every other constraint below is built from this one.
    void add_clause(int a, bool neg_a, int b, bool neg_b) {
        int x = get_literal(a, neg_a);
        int y = get_literal(b, neg_b);

        int not_x = x ^ 1;
        int not_y = y ^ 1;

        adj[not_x].push_back(y);
        adj[not_y].push_back(x);
    }

    // (A OR B): at least one is true.
    void OR(int a, bool neg_a, int b, bool neg_b) {
        add_clause(a, neg_a, b, neg_b);
    }

    // A must be true.  Written as (A OR A), i.e. the edge !A -> A.
    void MUST(int a, bool neg_a) {
        add_clause(a, neg_a, a, neg_a);
    }

    // Force variable a to the given value.
    // SET(a, true) == MUST(a, false),  SET(a, false) == MUST(a, true).
    void SET(int a, bool val) {
        MUST(a, !val);
    }

    // A -> B,  same as (!A OR B).
    void IMPLIES(int a, bool neg_a, int b, bool neg_b) {
        add_clause(a, !neg_a, b, neg_b);
    }

    // A and B cannot both be true:  (!A OR !B).
    void MUTEX(int a, bool neg_a, int b, bool neg_b) {
        add_clause(a, !neg_a, b, !neg_b);
    }

    // Exactly one of A, B is true:  (A OR B) AND (!A OR !B).
    void XOR(int a, bool neg_a, int b, bool neg_b) {
        add_clause(a, neg_a, b, neg_b);
        add_clause(a, !neg_a, b, !neg_b);
    }

    // A == B:  (!A OR B) AND (A OR !B).
    void XNOR(int a, bool neg_a, int b, bool neg_b) {
        add_clause(a, !neg_a, b, neg_b);
        add_clause(a, neg_a, b, !neg_b);
    }

    // Adds a new auxiliary variable and returns its ID.
    // Grows every per-vertex array so solve() still works.
    int addVar() {
        int id = n++;

        adj.resize(2 * n);
        tin.resize(2 * n);
        low.resize(2 * n);
        comp.resize(2 * n);
        in_stack.resize(2 * n);
        assignment.resize(n);

        return id;
    }

    // At most one literal in v is TRUE.  O(k) clauses, k-1 aux variables.
    // Prefix encoding: s_i = "some literal among v[0..i] is true".
    //   v[i] -> s_i,   s_{i-1} -> s_i,   !(v[i] AND s_{i-1})
    // (The naive version, MUTEX on every pair, is O(k^2).)
    void AT_MOST_ONE_TRUE(const vector<pair<int,bool>> &v) {
        int k = v.size();
        if (k <= 1) return;

        // two literals: a plain MUTEX, no aux variable needed
        if (k == 2) {
            MUTEX(v[0].first, v[0].second, v[1].first, v[1].second);
            return;
        }

        int s = addVar();

        // v[0] -> s
        add_clause(v[0].first, !v[0].second, s, false);

        for (int i = 1; i < k - 1; i++) {
            int ns = addVar();

            // v[i] -> ns
            add_clause(v[i].first, !v[i].second, ns, false);

            // s -> ns
            add_clause(s, true, ns, false);

            // !(v[i] AND s)
            add_clause(v[i].first, !v[i].second, s, true);

            s = ns;
        }

        // !(last AND s)
        add_clause(v.back().first, !v.back().second, s, true);
    }

    // At most one literal in v is FALSE.
    // Same as "at most one of the NEGATED literals is true".
    void AT_MOST_ONE_FALSE(vector<pair<int,bool>> v) {
        for (auto &[x, neg] : v)
            neg ^= 1;

        AT_MOST_ONE_TRUE(v);
    }

    // Tarjan SCC on the implication graph.
    // SCC ids are given in reverse topological order (sinks get 0 first).
    void dfs(int v) {
        tin[v] = low[v] = timer++;

        st.push_back(v);
        in_stack[v] = true;

        for (int u : adj[v]) {
            if (tin[u] == -1) {
                dfs(u);
                low[v] = min(low[v], low[u]);
            }
            else if (in_stack[u]) {
                low[v] = min(low[v], tin[u]);
            }
        }

        if (low[v] == tin[v]) {
            while (true) {
                int u = st.back();
                st.pop_back();

                in_stack[u] = false;
                comp[u] = scc_count;

                if (u == v)
                    break;
            }

            scc_count++;
        }
    }

    // Returns false if the clauses are contradictory.
    // Otherwise fills `assignment` with a valid solution and returns true.
    // O(n + number of clauses). Safe to call again after adding clauses.
    bool solve() {
        int vertices = 2 * n;

        timer = 0;
        scc_count = 0;
        st.clear();

        fill(tin.begin(), tin.end(), -1);
        fill(comp.begin(), comp.end(), -1);
        fill(in_stack.begin(), in_stack.end(), false);

        for (int v = 0; v < vertices; v++) {
            if (tin[v] == -1)
                dfs(v);
        }

        for (int i = 0; i < n; i++) {
            int x = 2 * i;
            int not_x = x ^ 1;

            // x and !x imply each other -> contradiction
            if (comp[x] == comp[not_x])
                return false;

            // pick the literal that is later in topological order
            assignment[i] = comp[x] < comp[not_x];
        }

        return true;
    }

    // Value of variable i after a successful solve().
    bool value(int i) const {
        return assignment[i];
    }
};