// Inclusive 1-based ranges. Construct a zero array in O(n) time and memory.
// Range addition and prefix/range sums are O(log n). Use signed updates.
// Prefix sum at i is i * sum(diff[1..i]) - sum((j-1) * diff[j], j <= i).
// All totals and weighted differences must fit long long.
struct RangeBIT {
    int n;
    vector<long long> diff, weighted;

    explicit RangeBIT(int n) : n(n), diff(n + 1), weighted(n + 1) {}

    void add_difference(int pos, long long delta) {
        long long w = (__int128)(pos - 1) * delta;
        for (int i = pos; i <= n; i += i & -i) {
            diff[i] += delta;
            weighted[i] += w;
        }
    }

    void range_add(int l, int r, long long delta) {
        if (l > r) return;
        assert(1 <= l && r <= n);
        add_difference(l, delta);
        if (r < n) add_difference(r + 1, -delta);
    }

    long long prefix_sum(int pos) const {
        assert(0 <= pos && pos <= n);
        long long d = 0, w = 0;
        for (int i = pos; i > 0; i -= i & -i) {
            d += diff[i];
            w += weighted[i];
        }
        return (__int128)pos * d - w;
    }

    long long range_sum(int l, int r) const {
        return l > r ? 0 : prefix_sum(r) - prefix_sum(l - 1);
    }
};
