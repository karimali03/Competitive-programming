// Inclusive 1-based ranges. Construct a zero array in O(n) time and memory.
// Range addition and prefix/range sums are O(log n). Use signed updates.
// Prefix sum at i is i * sum(diff[1..i]) - sum((j-1) * diff[j], j <= i).
// Query results must fit long long. Internal arithmetic uses signed 128 bits.
struct RangeBIT {
    int n;
    vector<__int128> diff, weighted;

    explicit RangeBIT(int n) : n(n), diff(size_t(n) + 1), weighted(size_t(n) + 1) {}

private:
    void add_difference(int pos, __int128 delta) {
        __int128 w = (pos - 1) * delta;
        for (size_t i = pos; i <= (size_t)n; i += i & -i) {
            diff[i] += delta;
            weighted[i] += w;
        }
    }

    __int128 wide_prefix_sum(int pos) const {
        assert(0 <= pos && pos <= n);
        __int128 d = 0, w = 0;
        for (int i = pos; i > 0; i -= i & -i) {
            d += diff[i];
            w += weighted[i];
        }
        return pos * d - w;
    }

    static long long checked_sum(__int128 value) {
        assert(LLONG_MIN <= value && value <= LLONG_MAX);
        return value;
    }

public:
    void range_add(int l, int r, long long delta) {
        if (l > r) return;
        assert(1 <= l && r <= n);
        add_difference(l, delta);
        if (r < n) add_difference(r + 1, -(__int128)delta);
    }

    long long prefix_sum(int pos) const {
        return checked_sum(wide_prefix_sum(pos));
    }

    long long range_sum(int l, int r) const {
        return l > r ? 0 : checked_sum(wide_prefix_sum(r) - wide_prefix_sum(l - 1));
    }
};
