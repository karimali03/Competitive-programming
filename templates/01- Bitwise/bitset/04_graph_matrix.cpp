// 04_graph_matrix.cpp — graphs and boolean matrices with bitset rows
//
//  Function              | Time                 | Result
//  ----------------------+----------------------+-----------------------------------------
//  countTriangles        | O(m * n/64)          | number of triangles
//  transitiveClosure     | O(n^3/64)            | reach[i][j]: path i -> j
//  dagReachability       | O((n+m) * n/64)      | same, faster on a DAG
//  boolMatMul            | O(n^3/64)            | A x B: A-move then B-move
//  gf2MatMul             | O(n^3/64)            | A x B mod 2
//  identityMatrix        | O(n * n/64)          | I: don't move
//  addIdentity           | O(n)                 | A + I: move or stay
//  matPow                | O(n^3/64 * log L)    | A^L: exactly L moves, all starts
//  stepOnce              | O(n * n/64)          | apply a matrix to a set of positions
//  buildPowers           | O(n^3/64 * LOG)      | pw[j] = A^(2^j), once
//  query                 | O(n^2/64 * log L)    | from s, exactly L moves, per query
//
// Memory: one n x n matrix = n*n/8 bytes (n = 2000 -> 500 KB).
//
// Matrices as moves: M[i][j] = 1 means you can move i -> j.
//   A x B   = A-move then B-move        A^L     = exactly L moves
//   I       = don't move (A x I = A)    A + I   = move or stay
//   (A+I)^L = at most L moves           Walks may repeat vertices.
//
// Which to use for "exactly L moves":
//   one start, small L         -> stepOnce L times        O(L * n^2/64)
//   one start, huge L          -> matPow                  O(n^3/64 * log L)
//   many queries, huge L       -> buildPowers + query
//   at most L moves            -> same, with addIdentity(A)
//   alternating move types     -> matPow(boolMatMul(A, B), L)

#include <bits/stdc++.h>
using namespace std;

const int MAXV = 2000;  // max vertices
using Mat = vector<bitset<MAXV>>;

long long countTriangles(int n, const vector<pair<int, int>>& edges) {
    assert(n <= MAXV);
    Mat adj(n);
    for (auto [u, v] : edges) adj[u][v] = adj[v][u] = 1;
    long long total = 0;
    for (auto [u, v] : edges) total += (adj[u] & adj[v]).count();  // common neighbors
    return total / 3;  // each triangle counted once per edge
}

// Floyd–Warshall: if i reaches k, i reaches everything k reaches.
Mat transitiveClosure(Mat reach, int n) {
    for (int i = 0; i < n; ++i) reach[i][i] = 1;  // remove if i -> i is not wanted
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            if (reach[i][k]) reach[i] |= reach[k];
    return reach;
}

// Reverse topological order: reach[u] = {u} | reach[v] for each edge u -> v.
Mat dagReachability(int n, const vector<vector<int>>& g) {
    vector<int> indeg(n, 0), order;
    for (int u = 0; u < n; ++u)
        for (int v : g[u]) ++indeg[v];
    queue<int> q;
    for (int u = 0; u < n; ++u)
        if (!indeg[u]) q.push(u);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : g[u])
            if (--indeg[v] == 0) q.push(v);
    }
    assert((int)order.size() == n);  // must be a DAG
    Mat reach(n);
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        reach[u][u] = 1;
        for (int v : g[u]) reach[u] |= reach[v];
    }
    return reach;
}

// Row i of C = OR of rows B[k] where A[i][k] = 1.
Mat boolMatMul(const Mat& A, const Mat& B, int n) {
    Mat C(n);
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < n; ++k)
            if (A[i][k]) C[i] |= B[k];
    return C;
}

Mat gf2MatMul(const Mat& A, const Mat& B, int n) {
    Mat C(n);
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < n; ++k)
            if (A[i][k]) C[i] ^= B[k];
    return C;
}

Mat identityMatrix(int n) {
    Mat I(n);
    for (int i = 0; i < n; ++i) I[i][i] = 1;
    return I;
}

Mat addIdentity(Mat A, int n) {
    for (int i = 0; i < n; ++i) A[i][i] = 1;
    return A;
}

Mat matPow(Mat A, long long L, int n) {
    Mat R = identityMatrix(n);
    while (L > 0) {
        if (L & 1) R = boolMatMul(R, A, n);
        L >>= 1;
        if (L > 0) A = boolMatMul(A, A, n);
    }
    return R;
}

// next = OR of M[v] for every v in cur. With M = A^k this moves cur forward k steps.
bitset<MAXV> stepOnce(const bitset<MAXV>& cur, const Mat& M, int n) {
    bitset<MAXV> next;
    for (int v = cur._Find_first(); v < n; v = cur._Find_next(v)) next |= M[v];
    return next;
}

// Many queries "from s, exactly L moves": build pw[j] = A^(2^j) once, then jump by
// the set bits of L. Jump order doesn't matter. Memory: LOG * n*n/8 bytes.
const int LOG = 60;  // 2^60 > 1e18
Mat pw[LOG];

void buildPowers(const Mat& A, int n) {
    pw[0] = A;
    for (int j = 1; j < LOG; ++j) pw[j] = boolMatMul(pw[j - 1], pw[j - 1], n);
}

// Positions reachable from s in exactly L moves. Call buildPowers first.
bitset<MAXV> query(int s, long long L, int n) {
    assert(L < (1LL << LOG));
    bitset<MAXV> cur;
    cur[s] = 1;
    for (int j = 0; j < LOG; ++j)
        if (L >> j & 1) cur = stepOnce(cur, pw[j], n);
    return cur;
}

int main() {
    // K4 has 4 triangles
    vector<pair<int, int>> e = {{0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3}};
    assert(countTriangles(4, e) == 4);

    // Chain 0 -> 1 -> 2, vertex 3 isolated
    {
        int n = 4;
        Mat adj(n);
        adj[0][1] = adj[1][2] = 1;
        auto r = transitiveClosure(adj, n);
        assert(r[0][2] && !r[2][0] && !r[0][3]);

        vector<vector<int>> g(n);
        g[0] = {1};
        g[1] = {2};
        auto d = dagReachability(n, g);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) assert(d[i][j] == r[i][j]);

        auto C = boolMatMul(adj, adj, n);
        assert(C[0][2] && C[0].count() == 1 && C[1].none());
        auto D = gf2MatMul(adj, adj, n);
        assert(D[0][2] && D[0].count() == 1);
    }

    // Bus 0->1, 1->2; train 1->0, 2->0
    {
        int m = 3;
        Mat bus(m), train(m);
        bus[0][1] = bus[1][2] = 1;
        train[1][0] = train[2][0] = 1;

        auto AB = boolMatMul(bus, train, m);
        assert(AB[0][0] && AB[1][0] && AB[0].count() == 1 && AB[1].count() == 1 && AB[2].none());
        auto AA = boolMatMul(bus, bus, m);
        assert(AA[0][2] && AA[0].count() == 1 && AA[1].none());
        auto AI = boolMatMul(bus, identityMatrix(m), m);
        for (int i = 0; i < m; ++i) assert(AI[i] == bus[i]);
        auto upTo2 = matPow(addIdentity(bus, m), 2, m);
        assert(upTo2[0].count() == 3 && upTo2[1].count() == 2 && upTo2[2].count() == 1);
    }

    // matPow, stepOnce and query agree. Cycle 0->1->2->3->0 plus chord 0->2.
    {
        int m = 4;
        Mat A(m);
        A[0][1] = A[1][2] = A[2][3] = A[3][0] = A[0][2] = 1;
        buildPowers(A, m);
        for (int s = 0; s < m; ++s) {
            bitset<MAXV> cur;
            cur[s] = 1;
            for (long long L = 0; L <= 40; ++L) {
                auto P = matPow(A, L, m);
                auto Q = query(s, L, m);
                for (int j = 0; j < m; ++j) assert(P[s][j] == cur[j] && Q[j] == cur[j]);
                cur = stepOnce(cur, A, m);
            }
        }
        // Huge L: query matches matPow
        long long big = 1000000000000000000LL + 7;
        auto P = matPow(A, big, m);
        for (int s = 0; s < m; ++s) {
            auto Q = query(s, big, m);
            for (int j = 0; j < m; ++j) assert(P[s][j] == Q[j]);
        }
    }

    cout << "04_graph_matrix: all tests passed.\n";
}