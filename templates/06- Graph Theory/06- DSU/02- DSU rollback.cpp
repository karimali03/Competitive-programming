// No path compression (needed for rollback); union by size -> O(log n) get.
// Usage: int s = d.state(); ...merges...; d.rollback(s);
//    or: d.checkpoint(); ...merges...; d.undo();
struct dsu {
    vector<int> size, par;
    vector<array<int,2>> history;   // {child, parent}; {-1,-1} = no-op merge, {-2,-2} = checkpoint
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

    bool same(int x, int y) { return get(x) == get(y); }
    int getSize(int x) { return size[get(x)]; }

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

    // Undo the single most recent history entry (merge, no-op, or checkpoint)
    void rollbackOne() {
        auto [x, y] = history.back(); history.pop_back();
        if (x < 0) return;
        cc++;
        size[y] -= size[x];
        par[x] = x;
    }

    // Snapshot style
    int state() { return history.size(); }
    void rollback(int state) {
        while ((int)history.size() > state) rollbackOne();
    }

    // Checkpoint style
    void checkpoint() { history.push_back({-2, -2}); }
    void undo() {   // undo everything back to (and including) the last checkpoint
        while (!history.empty() && history.back()[0] != -2) rollbackOne();
        if (!history.empty()) history.pop_back();
    }
};