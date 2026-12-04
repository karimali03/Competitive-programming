// Build O(n); get/merge O(log n); rollback O(1); snapshot O(1).
// Space O(n + history size). No path compression. One history entry per merge attempt.
struct dsu {
    vector<int> size, par;
    vector<array<int,2>>history;
    int cc;

    dsu(int n) : size(n, 1), par(n), cc(n) {
        for (int i = 0; i < n; i++) par[i] = i;
        history.reserve(n);
    }

    int get(int x) {
        while(x != par[x]){
            x = par[x];
        }
        return x;
    }

    bool merge(int x, int y) {
        x = get(x);
        y = get(y);
        history.push_back({-1,-1});
        if (x == y) return false;
        if (size[x] > size[y]) swap(x, y);
        par[x] = y;
        size[y] += size[x];
        cc--;
        history.back() = {x,y};
        return true;
    }

    void rollback(){
        assert(!history.empty());
        auto [x,y] = history.back(); history.pop_back();
        if(x < 0) return;
        cc++;
        size[y] -= size[x];
        par[x] = x;
    }

    int snapshot() const { return history.size(); }
    void rollback_to(int s) {
        assert(s >= 0 && s <= (int)history.size());
        while((int)history.size() > s) rollback();
    }
    void checkpoint() { history.push_back({-2,-2}); }
    void undo(){
        while(!history.empty() && history.back()[0] != -2){
            rollback();
        }
        assert(!history.empty());
        history.pop_back();
    }

};
