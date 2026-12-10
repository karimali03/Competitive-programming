// O(n^2*m) time, O(n*m) memory including input copy.
// Forbidden entries: pass finite penalty P > n * (max cost - min cost), then check
// chosen pairs with assignment_feasible. Keep n * P well below 4e18 (overflow).
//
// Usage:
//   vector<vector<ll>> a(n, vector<ll>(m));   // a[i][j] = cost of left i -> right j, n <= m
//   auto [cost, match] = hungarian(a);        // match[i] = right assigned to left i
    // with forbidden pairs set to P:
//   if (!assignment_feasible(a, match, P)) -> no valid assignment
/*
Hungarian — Assignment Problem
O(n^2 * m), usually O(n^3)
Requires:
    n <= m
Goal:
    match every LEFT vertex exactly once
    each RIGHT vertex used at most once
    minimize total cost
match[i] = right vertex assigned to left i
Maximum cost:
    negate all costs, run Hungarian, negate answer
Use Hungarian when:
    complete/dense bipartite assignment
    every left item must be assigned
    edge has cost
TYPICAL APPLICATIONS:
- Minimum Cost Perfect Matching in Bipartite Graphs
- Job Assignment / Task Scheduling
- Optimal Matching in Graphs with Weighted Edges
- Matching rows to columns based on preferences or distances
To MINIMIZE total cost:
    - Fill the cost matrix with actual costs.
    - For forbidden pairs, set cost[i][j] = P with P > n * (max - min cost),
      e.g. costs in [0, 1e9], n <= 500  ->  P = 1e12 works. Then call assignment_feasible.
To MAXIMIZE total cost:
    - Fill the cost matrix with: cost[i][j] = -original_cost[i][j].
    - For forbidden pairs, still use a large positive P (not -P),
      so that those options are avoided.
If n > m: transpose the matrix (swap sides) first.
*/

// Min-cost assignment: every left row i gets a distinct right column match[i].
// a = n x m cost matrix, n <= m (negative costs OK).
// Returns {total min cost, match}. {0, {}} if n == 0; {LLONG_MAX, {}} if n > m.
pair<ll, vector<int>> hungarian(vector<vector<ll>> a) {
    int n = a.size();
    if(!n) return {0,{}};
    int m = a[0].size();
    if(n>m) return {LLONG_MAX,{}};
    for(auto &row:a) assert((int)row.size()==m);
    const ll INF = 4e18;
    vector<ll> u(n + 1), v(m + 1);   // potentials (dual variables) for rows / columns
    vector<int> p(m + 1), way(m + 1); // p[j] = row matched to column j (1-indexed, 0 = none)
    for (int i = 1; i <= n; i++) {
        p[0] = i;
        int j0 = 0;
        vector<ll> minv(m + 1, INF);
        vector<bool> used(m + 1);
        do {
            used[j0] = true;
            int i0 = p[j0];
            ll delta = INF;
            int j1 = 0;
            for (int j = 1; j <= m; j++) {
                if (used[j]) continue;
                ll cur = a[i0 - 1][j - 1] - u[i0] - v[j];
                if (cur < minv[j]) {
                    minv[j] = cur;
                    way[j] = j0;
                }
                if (minv[j] < delta) {
                    delta = minv[j];
                    j1 = j;
                }
            }
            for (int j = 0; j <= m; j++) {
                if (used[j])
                    u[p[j]] += delta, v[j] -= delta;
                else
                    minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0);
    }
    vector<int> match(n, -1);
    for (int j = 1; j <= m; j++)
        if (p[j])
            match[p[j] - 1] = j - 1;
    return {-v[0], match};
}

// After hungarian with forbidden entries set to `forbidden` (= P):
// true if no chosen pair is forbidden, i.e. a valid assignment exists
// (and then the returned cost is the true optimum).
bool assignment_feasible(const vector<vector<ll>>& a,const vector<int>& match,ll forbidden) {
    if(a.size()!=match.size()) return false;
    for(int i=0;i<(int)a.size();i++) if(match[i]<0 || match[i]>=(int)a[i].size() || a[i][match[i]]>=forbidden) return false;
    return true;
}