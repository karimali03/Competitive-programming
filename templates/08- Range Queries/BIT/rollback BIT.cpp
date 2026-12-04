// Add and sum on an inclusive 1-based array, with LIFO undo.
// Build O(n); space O(n + active updates). Add/query O(log n).
// snapshot() is O(1); rollback costs O(log n) per reverted add.
// A token only refers to a remaining prefix of the current history.
struct BIT {
    int n;
    vector<int> tree;
    vector<pair<int, int>> history; // Stores {index, value_added}

    BIT(int sz) : n(sz), tree(sz + 1, 0) {}

    // Add val to index idx
    void add(int idx, int val) {
        assert(1 <= idx && idx <= n);
        history.push_back({idx, val}); // Record for rollback
        for (; idx <= n; idx += idx & -idx) 
            tree[idx] += val;
    }

    // Prefix sum up to idx
    int query(int idx) {
        int sum = 0;
        for (; idx > 0; idx -= idx & -idx) 
            sum += tree[idx];
        return sum;
    }

    // Get range sum [l, r]
    int query(int l, int r) {
        if (l > r) return 0;
        return query(r) - query(l - 1);
    }

    // --- Rollback Features ---

    // Get current state ID
    int snapshot() {
        return history.size();
    }

    // Revert to a previous state ID
    void rollback(int snap) {
        assert(0 <= snap && snap <= (int)history.size());
        while ((int)history.size() > snap) {
            auto [idx, val] = history.back();
            history.pop_back();
            // Manually subtract to undo (don't call add() here)
            for (; idx <= n; idx += idx & -idx) 
                tree[idx] -= val;
        }
    }
};
