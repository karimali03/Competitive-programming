// Compressed multiset of signed values in nondecreasing order.
// Build/space O(n); 1-based index updates, size and first/last-k sums O(log n).
// Keep each multiplicity nonnegative. Sums and value*delta fit long long.
// Copy this file alone; it includes its own BIT.
struct BIT {
    int n;
    vector<long long> bit;

    BIT(int n = 0) : n(n), bit(n + 1) {}

    void add(int i, long long val) {
        assert(1 <= i && i <= n);
        for (; i <= n; i += i & -i)
            bit[i] += val;
    }

    long long sum(int i) {
        long long res = 0;
        for (; i > 0; i -= i & -i)
            res += bit[i];
        return res;
    }

    long long sum(int l, int r) {
        return sum(r) - sum(l - 1);
    }

    // first index with prefix sum >= k
    int kth(long long k) {
        if (n == 0 || k <= 0) return 1;
        int pos = 0;

        for (int pw = (int)(1ULL << __lg(n)); pw; pw >>= 1) {
            int nxt = pos + pw;

            if (nxt <= n && bit[nxt] < k) {
                pos = nxt;
                k -= bit[nxt];
            }
        }

        return pos + 1;
    }
};


struct OrderedSum {
    int n;
    BIT cnt, sum;
    vector<long long> val; // val[i] = actual value of compressed index i

    OrderedSum(vector<long long> values)
        : n(values.size()), cnt(n), sum(n), val(n + 1) {

        for (int i = 1; i <= n; i++)
            val[i] = values[i - 1];
    }

    // add/remove occurrence at compressed index i
    // delta = +1 insert, -1 erase
    void add(int i, int delta) {
        cnt.add(i, delta);
        sum.add(i, val[i] * delta);
    }

    // number of existing elements
    long long size() {
        return cnt.sum(n);
    }

    // sum of smallest k existing elements
    long long first_k_sum(long long k) {
        k = min(k, size());
        if (k <= 0) return 0;

        int i = cnt.kth(k);

        long long beforeCnt = cnt.sum(i - 1);
        long long beforeSum = sum.sum(i - 1);

        long long need = k - beforeCnt;

        return beforeSum + need * val[i];
    }

    // Sum of largest k existing elements; k is clamped to [0, size()].
    long long last_k_sum(long long k) {
        k = max(0LL, min(k, size()));
        return sum.sum(n) - first_k_sum(size() - k);
    }
};