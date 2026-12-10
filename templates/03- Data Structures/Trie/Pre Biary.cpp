// Persistent binary trie: version r holds a[0..r-1].
// Queries on a[l..r] (0-indexed) use cnt(version r+1) - cnt(version l).
struct PerTrie {
    static const int B = 30;
    vector<array<int, 2>> nx{{0, 0}};   // node 0 = null (points to itself, cnt 0)
    vector<int> c{0}, root{0};

    int clone(int p) { nx.push_back(nx[p]); c.push_back(c[p] + 1); return nx.size() - 1; }
    void push(int x) {                    // append x as next element
        int p = root.back(), v = clone(p);
        root.push_back(v);
        for (int i = B; i >= 0; i--) {
            int b = x >> i & 1, u = clone(nx[p][b]);
            nx[v][b] = u; v = u; p = nx[p][b];
        }
    }
    // max (x ^ a[i]), l <= i <= r
    int max_xor(int l, int r, int x) {
        int u = root[r + 1], v = root[l], res = 0;
        for (int i = B; i >= 0; i--) {
            int b = !(x >> i & 1);                       // wanted bit
            if (c[nx[u][b]] - c[nx[v][b]] == 0) b ^= 1;  // not available in range
            else res |= 1 << i;
            u = nx[u][b]; v = nx[v][b];
        }
        return res;
    }
    // min (x ^ a[i]), l <= i <= r
    int min_xor(int l, int r, int x) {
        int u = root[r + 1], v = root[l], res = 0;
        for (int i = B; i >= 0; i--) {
            int b = x >> i & 1;                          // wanted bit
            if (c[nx[u][b]] - c[nx[v][b]] == 0) b ^= 1, res |= 1 << i;
            u = nx[u][b]; v = nx[v][b];
        }
        return res;
    }
    // number of i in [l, r] with (x ^ a[i]) < lim
    int cnt(int l, int r, int x, long long lim) {
        if (lim <= 0) return 0;
        if (lim >> (B + 1)) return r - l + 1;
        int u = root[r + 1], v = root[l], res = 0;
        for (int i = B; i >= 0; i--) {
            int b = x >> i & 1;
            if (lim >> i & 1) res += c[nx[u][b]] - c[nx[v][b]], b ^= 1;
            u = nx[u][b]; v = nx[v][b];
        }
        return res;
    }
    // k-th smallest (0-indexed) of a[l..r]
    int kth(int l, int r, int k) {
        int u = root[r + 1], v = root[l], res = 0;
        for (int i = B; i >= 0; i--) {
            int z = c[nx[u][0]] - c[nx[v][0]], b = 0;
            if (k >= z) k -= z, b = 1, res |= 1 << i;
            u = nx[u][b]; v = nx[v][b];
        }
        return res;
    }
};

/* NOTES
 - Values must be non-negative and < 2^(B+1). Lower B if values are small (2^20 -> B = 19).
 - Requires 0 <= l <= r < number of pushed values.
 - Memory: 1 + n*(B+2) nodes (each push clones B+2 nodes, old versions stay intact).
 - Max xor of a[i] with x, i in [l, r]: push all a[i], then max_xor(l, r, x).
 - Max xor subarray inside [L, R]: push prefix xors pre[0..n]; subarray (l, r] xor = pre[r] ^ pre[l].
 - k-th smallest in a range (static array): kth(l, r, k) - alternative to a wavelet / merge-sort tree.
*/