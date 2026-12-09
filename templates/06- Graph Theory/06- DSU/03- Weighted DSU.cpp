struct DSU {
    // dif: Relation of node 'i' to 'par[i]'
    //  Logic: Value[i] - Value[par[i]] = dif[i]
    vector<int> sz, par;
    vector<long long> dif;
    int cc;

    DSU(int n) : sz(n, 1), par(n), dif(n, 0), cc(n) {
        for (int i = 0; i < n; i++) par[i] = i;
    }

    int get(int x) {
        if (x == par[x]) return x;
        int root = get(par[x]);

        // Path Compression: Accumulate weights up to the root.
        // x --- par[x] ---- root
        dif[x] += dif[par[x]];

        return par[x] = root;
    }

    // If connected: returns Value[x] - Value[y]. Caller must check same component first.
    long long diff(int x, int y) {
        get(x); get(y);
        return dif[x] - dif[y];
    }

    bool same(int x, int y) { return get(x) == get(y); }

    // Given relation: Value[x] - Value[y] = w
    // Returns false only on contradiction (true if merged OR already consistent)
    bool merge(int x, int y, long long w) {
        int rx = get(x), ry = get(y);

        // Case 1: Already in same set -> check consistency
        if (rx == ry) return (dif[x] - dif[y] == w);

        // Case 2: Different sets (Triangle Logic)
        // cost = Value[rx] - Value[ry] = w - dif[x] + dif[y]
        long long cost = dif[y] - dif[x] + w;

        if (sz[rx] > sz[ry]) {
            par[ry] = rx;
            dif[ry] = -cost;
            sz[rx] += sz[ry];
        } else {
            par[rx] = ry;
            dif[rx] = cost;
            sz[ry] += sz[rx];
        }
        cc--;
        return true;
    }
};