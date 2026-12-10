// Stack DSU
// Use when: groups are chains / columns / stacks with a real "head",
//   and you need a node's distance from the head or the distance between two nodes.
//   e.g. "move column of i to the end of column of j", "hang group b under group a".
// pos(v) = distance of v from the head of its group (head has pos 0).
// O(alpha(n)) amortized per operation (union by size kept inside Weighted_DSU).
struct StackDSU {
    DSU d; // Weighted_DSU
    vector<int> top;   // top[DSU root] = real head of that group

    StackDSU(int n) : d(n), top(n) {
        iota(top.begin(), top.end(), 0);
    }

    int head(int v) { return top[d.get(v)]; }
    long long pos(int v) { return d.diff(v, head(v)); }
    bool same(int x, int y) { return d.same(x, y); }
    int size(int v) { return d.sz[d.get(v)]; }

    // pos(y) - pos(x) if same group, else caller must check same() first
    long long dist(int x, int y) { return d.diff(y, x); }

    // Put a's group under b's group so that head(a) ends up w below head(b).
    // The merged group's head is b's head. Returns false if already same group.
    bool attach(int a, int b, long long w) {
        int ra = d.get(a), rb = d.get(b);
        if (ra == rb) return false;
        int ta = top[ra], tb = top[rb];
        d.merge(ta, tb, w);            // Value[ta] - Value[tb] = w
        top[d.get(tb)] = tb;
        return true;
    }

    // Move a's whole column to the end of b's column (Galactic Heroes / Cube Stacking)
    bool appendAfter(int a, int b) { return attach(a, b, size(b)); }

    // Old DSU_with_len behaviour: b's group hangs 1 below a's group
    bool hangUnder(int b, int a) { return attach(b, a, 1); }
};