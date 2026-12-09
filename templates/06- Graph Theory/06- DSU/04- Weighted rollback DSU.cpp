struct DSU {
    // dif: Relation of node 'i' to 'par[i]'
    //  Logic: Value[i] - Value[par[i]] = dif[i]
    vector<int> sz, par;
    vector<long long> dif;
    int cc;
    int bad = 0;   // number of active contradictory constraints

    struct Change {
        int child, parent;   // child = -1 -> same-component constraint (no structural change)
        bool conflict;
    };
    vector<Change> history;

    DSU(int n) : sz(n, 1), par(n), dif(n, 0), cc(n) {
        for (int i = 0; i < n; i++) par[i] = i;
        history.reserve(n);
    }

    // Returns {root, Value[x] - Value[root]}. No path compression (needed for rollback).
    pair<int, long long> get(int x) const {
        long long d = 0;
        while (x != par[x]) {
            // [ x - par[x] ] + [ par[x] - root ]  = x - root
            d += dif[x];
            x = par[x];
        }
        return {x, d};
    }

    // Given relation: Value[x] - Value[y] = w
    // Returns false if THIS constraint is contradictory
    bool merge(int x, int y, long long w) {
        auto [rx, dx] = get(x);
        auto [ry, dy] = get(y);

        // Case 1: Already in same set -> check consistency
        if (rx == ry) {
            bool conflict = (dx - dy != w);
            history.push_back({-1, -1, conflict});
            if (conflict) bad++;
            return !conflict;
        }

        // Case 2: cost = Value[rx] - Value[ry]
        long long cost = dy - dx + w;
        if (sz[rx] > sz[ry]) {
            par[ry] = rx;
            dif[ry] = -cost;
            sz[rx] += sz[ry];
            history.push_back({ry, rx, false});
        } else {
            par[rx] = ry;
            dif[rx] = cost;
            sz[ry] += sz[rx];
            history.push_back({rx, ry, false});
        }
        cc--;
        return true;
    }

    void rollback(int state) {
        while ((int)history.size() > state) {
            auto [c, p, conflict] = history.back(); history.pop_back();
            if (c == -1) { if (conflict) bad--; continue; }
            cc++;
            par[c] = c;
            dif[c] = 0;
            sz[p] -= sz[c];
        }
    }

    int state() const { return history.size(); }
    bool consistent() const { return bad == 0; }

    // If connected: returns {true, Value[x] - Value[y]}, else {false, 0}
    pair<bool, long long> relation(int x, int y) const {
        auto [rx, dx] = get(x);
        auto [ry, dy] = get(y);
        if (rx != ry) return {false, 0};
        return {true, dx - dy};
    }
};