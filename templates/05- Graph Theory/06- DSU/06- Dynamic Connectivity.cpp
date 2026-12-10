// Offline dynamic connectivity: segment tree over time + rollback DSU.
// O(m log m log n). Supports multi-edges (same edge added several times).
struct dsu {
    vector<int> size, par;
    vector<array<int,2>> history;
    int cc;
    dsu() {}
    dsu(int n) : size(n, 1), par(n), cc(n) {
        for (int i = 0; i < n; i++) par[i] = i;
        history.reserve(n);
    }

    int get(int x) {
        while (x != par[x]) x = par[x];
        return x;
    }

    bool merge(int x, int y) {
        x = get(x);
        y = get(y);
        if (x == y) { history.push_back({-1, -1}); return false; }
        if (size[x] > size[y]) swap(x, y);
        par[x] = y;
        size[y] += size[x];
        cc--;
        history.push_back({x, y});
        return true;
    }
    int state() {
        return history.size();
    }
    void rollback(int state) {
        while ((int)history.size() > state) {
            auto [x, y] = history.back(); history.pop_back();
            if (x == -1) continue;
            cc++;
            size[y] -= size[x];
            par[x] = x;
        }
    }
};

struct SegTree {
    int n;
    vector<vector<array<int,2>>> t;   // edges living on each node's time range
    vector<int> ans;                  // ans[i] = number of components at time i
    dsu ds;

    SegTree(int n, int dsu_n) : n(n), t(2 * n), ans(n) {
        ds = dsu(dsu_n);
    }

    // edge e is alive on times [l, r] (inclusive)
    void update(int l, int r, array<int,2> e) {
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) t[l++].push_back(e);
            if (r & 1) t[--r].push_back(e);
        }
    }

    void dfs(int u = 1) {
        int state = ds.state();
        for (auto [x, y] : t[u]) ds.merge(x, y);
        if (u >= n) ans[u - n] = ds.cc;    // leaf
        else {
            dfs(u << 1);
            dfs(u << 1 | 1);
        }
        ds.rollback(state);
    }
};

void solve() {
    int n, m; cin >> n >> m;
    if (m == 0) return;
    SegTree st(m, n);
    map<array<int,2>, vector<int>> mp;   // edge -> stack of start times (handles multi-edges)
    vector<bool> vld(m);
    for (int i = 0; i < m; i++) {
        char c; cin >> c;
        if (c == '?') {
            vld[i] = true;
        } else {
            int x, y; cin >> x >> y; x--, y--;
            if (x > y) swap(x, y);
            if (c == '+') {
                mp[{x, y}].push_back(i);
            } else {   // '-'
                auto &v = mp[{x, y}];
                int start = v.back(); v.pop_back();
                st.update(start, i - 1, {x, y});
            }
        }
    }

    for (auto &[e, v] : mp)
        for (int start : v) st.update(start, m - 1, e);

    st.dfs(1);
    for (int i = 0; i < m; i++)
        if (vld[i]) cout << st.ans[i] << '\n';
}