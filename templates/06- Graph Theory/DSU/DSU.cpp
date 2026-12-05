// Build/space O(n); get/merge/component_size/same amortized O(alpha(n)).
struct dsu {
    vector<int> size, par;
    int cc;

    dsu(int n) :size(n, 1), par(n),cc(n) {
        for (int i = 0; i < n; i++) par[i] = i;
    }

    int get(int x) {
        if (x == par[x]) return x;
        return par[x] = get(par[x]);
    }

    bool merge(int x, int y) {
        x = get(x);
        y = get(y);
        if (x == y) return false;
        if (size[x] > size[y]) swap(x, y);
        par[x] = y;
        size[y] += size[x];
        cc--;
        return true;
    }

    bool same(int x,int y) { return get(x)==get(y); }
    int component_size(int x) { return size[get(x)]; }
};
