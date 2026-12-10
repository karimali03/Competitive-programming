// Kruskal-reconstruction-tree style DSU with "add val to whole component".
// Every merge creates a new virtual node (ids n .. 2n-2), so original ids 0..n-1 stay valid.
// add(v, val): add val to every vertex in v's component.  getVal(x): value of original vertex x.
// get() is iterative: the tree has no union by size and can be O(n) deep.
struct LazyDsu {
    vector<int> par, sz;
    vector<long long> lazy, res;
    int cnt;

    LazyDsu(int n) : par(2 * n + 1), sz(2 * n + 1, 1), lazy(2 * n + 1, 0), res(2 * n + 1, 0) {
        cnt = n;
        iota(par.begin(), par.end(), 0);
    }

    void apply(int v, long long val) {
        res[v] += val;
        lazy[v] += val;
    }

    int get(int x) {
        // collect path x -> ... -> (node whose parent is root)
        static vector<int> path;
        path.clear();
        while (par[x] != x) { path.push_back(x); x = par[x]; }
        int root = x;
        // process top-down: each node absorbs its (already compressed) parent's lazy
        for (int i = (int)path.size() - 1; i >= 0; i--) {
            int v = path[i];
            if (par[v] != root) {
                apply(v, lazy[par[v]]);
                par[v] = root;
            }
        }
        return root;
    }

    void add(int v, long long val) {
        apply(get(v), val);
    }

    long long getVal(int x) {
        int p = get(x);
        return res[x] + (x != p ? lazy[p] : 0);
    }

    bool same(int x, int y) { return get(x) == get(y); }
    int getSize(int x) { return sz[get(x)]; }

    bool merge(int x, int y) {
        x = get(x), y = get(y);
        if (x == y) return false;
        int p = cnt++;
        par[x] = par[y] = p;
        lazy[p] = res[p] = 0;
        sz[p] = sz[x] + sz[y];
        return true;
    }
};