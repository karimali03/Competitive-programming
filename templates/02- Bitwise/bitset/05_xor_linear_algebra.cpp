// 05_xor_linear_algebra.cpp — linear algebra over GF(2): XOR equations and XOR basis
// Compile: g++ -std=c++17 -O2 05_xor_linear_algebra.cpp
//
//  Function                      | Time              | Answers
//  ------------------------------+-------------------+-------------------------------------------
//  gaussGF2                      | O(n^2 * m / 64)   | solve m XOR equations in n variables
//  XorBasis::insert              | O(64)             | add a number (false if already makeable)
//  XorBasis::canMake(x)          | O(64)             | can some subset XOR to x?
//  XorBasis::maxXor(y = 0)       | O(64)             | max of y ^ (subset XOR)
//  XorBasis::minXor()            | O(64)             | min XOR of a NON-EMPTY subset
//  XorBasis::distinctCount()     | O(1)              | number of distinct subset XORs (incl. 0)
//  XorBasis::countSubsets(x, M)  | O(64)             | subsets (incl. empty) with XOR = x, mod M
//  XorBasis::kth(k)              | O(64^2)           | k-th smallest distinct subset XOR, k from 0
//  XorBasis::merge(other)        | O(64^2)           | basis of both sets (e.g. segment tree)
//  RangeXorBasis::push(x)        | O(B)              | append a[i]
//  RangeXorBasis::maxXor(l, r)   | O(B)              | max subset XOR of a[l..r]
//  RangeXorBasis::canMake(l,r,x) | O(B)              | can a subset of a[l..r] XOR to x?
//
// Use the XOR basis when a problem XORs ANY SUBSET of numbers. For pairs, one element vs a
// query value, or subarrays (prefix-XOR pairs), use a binary trie instead.
// Deleting a number is not supported.

#include <bits/stdc++.h>
using namespace std;

// Each row: bits 0..n-1 = coefficients, bit n = right-hand side.
// Returns -1 if no solution, else the rank (solutions = 2^(n - rank)).
// x gets one solution, free variables = 0.
const int GAUSS_V = 512;  // must be > number of variables

int gaussGF2(vector<bitset<GAUSS_V>> a, int n, bitset<GAUSS_V>& x) {
    assert(n < GAUSS_V);
    int m = a.size(), row = 0;
    vector<int> where(n, -1);
    for (int col = 0; col < n && row < m; ++col) {
        int sel = -1;
        for (int i = row; i < m; ++i)
            if (a[i][col]) { sel = i; break; }
        if (sel == -1) continue;
        swap(a[sel], a[row]);
        where[col] = row;
        for (int i = 0; i < m; ++i)
            if (i != row && a[i][col]) a[i] ^= a[row];
        ++row;
    }
    for (int i = row; i < m; ++i)
        if (a[i][n]) return -1;  // 0 = 1
    x.reset();
    for (int col = 0; col < n; ++col)
        if (where[col] != -1) x[col] = a[where[col]][n];
    return row;
}

struct XorBasis {
    uint64_t b[64] = {};  // b[i] has highest set bit i, or is 0
    int size = 0;         // rank
    long long cnt = 0;    // numbers inserted (with repeats); cnt > size means 0 is makeable non-empty

    bool insert(uint64_t x) {
        ++cnt;
        for (int i = 63; i >= 0; --i) {
            if (!(x >> i & 1)) continue;
            if (!b[i]) { b[i] = x; ++size; return true; }
            x ^= b[i];
        }
        return false;
    }

    bool canMake(uint64_t x) const {
        for (int i = 63; i >= 0; --i)
            if (x >> i & 1) {
                if (!b[i]) return false;
                x ^= b[i];
            }
        return true;
    }

    uint64_t maxXor(uint64_t y = 0) const {
        for (int i = 63; i >= 0; --i) y = max(y, y ^ b[i]);
        return y;
    }

    // Requires at least one inserted number.
    uint64_t minXor() const {
        assert(cnt > 0);
        if (cnt > size) return 0;  // some subset cancels out
        for (int i = 0; i < 64; ++i)
            if (b[i]) return b[i];  // lowest vector: nothing below can reduce it
        return 0;                   // only zeros inserted
    }

    // Distinct values of subset XORs, 0 included. Overflows if size == 64.
    unsigned long long distinctCount() const { return 1ULL << size; }

    // Subsets of the inserted multiset (empty included) with XOR = x, mod M.
    long long countSubsets(uint64_t x, long long M) const {
        if (!canMake(x)) return 0;
        long long r = 1 % M, base = 2 % M, e = cnt - size;
        for (; e > 0; e >>= 1, base = base * base % M)
            if (e & 1) r = r * base % M;
        return r;
    }

    // k-th smallest DISTINCT subset XOR, k = 0 gives 0. Requires k < 2^size.
    // For "k-th smallest over non-empty subsets (distinct)", skip 0 when cnt == size: use kth(k+1).
    uint64_t kth(unsigned long long k) const {
        assert(size == 64 || k < (1ULL << size));
        uint64_t r[64];
        memcpy(r, b, sizeof r);
        for (int i = 0; i < 64; ++i)  // reduced form: bit i set only in r[i]
            if (r[i])
                for (int j = i + 1; j < 64; ++j)
                    if (r[j] >> i & 1) r[j] ^= r[i];
        uint64_t res = 0;
        int t = 0;
        for (int i = 0; i < 64; ++i)
            if (r[i]) {
                if (k >> t & 1) res ^= r[i];
                ++t;
            }
        return res;
    }

    void merge(const XorBasis& o) {
        long long total = cnt + o.cnt;
        for (int i = 0; i < 64; ++i)
            if (o.b[i]) insert(o.b[i]);
        cnt = total;
    }
};

// Subset-XOR queries on ranges a[l..r] (0-indexed, inclusive), online.
// Keeps, per prefix, a basis that prefers the most recent positions.
// B = number of bits in the values. Memory: n * B * 12 bytes (n = 2e5, B = 30 -> ~72 MB;
// use B = 20 or values < 2^20 if tight).
template <int B>
struct RangeXorBasis {
    vector<array<uint64_t, B>> bas;
    vector<array<int, B>> pos;

    void push(uint64_t x) {
        array<uint64_t, B> b{};
        array<int, B> p{};
        p.fill(-1);
        if (!bas.empty()) b = bas.back(), p = pos.back();
        int idx = bas.size();
        for (int i = B - 1; i >= 0; --i) {
            if (!(x >> i & 1)) continue;
            if (!b[i]) { b[i] = x; p[i] = idx; break; }
            if (p[i] < idx) swap(b[i], x), swap(p[i], idx);  // keep the newer one
            x ^= b[i];
        }
        bas.push_back(b);
        pos.push_back(p);
    }

    uint64_t maxXor(int l, int r) const {
        uint64_t res = 0;
        for (int i = B - 1; i >= 0; --i)
            if (pos[r][i] >= l) res = max(res, res ^ bas[r][i]);
        return res;
    }

    bool canMake(int l, int r, uint64_t x) const {
        for (int i = B - 1; i >= 0; --i)
            if (x >> i & 1) {
                if (pos[r][i] < l) return false;
                x ^= bas[r][i];
            }
        return true;
    }
};

int main() {
    // Gauss: x0^x1 = 1, x1^x2 = 0, x0 = 1  ->  (1, 0, 0)
    {
        int n = 3;
        vector<bitset<GAUSS_V>> rows(3);
        rows[0][0] = rows[0][1] = 1; rows[0][n] = 1;
        rows[1][1] = rows[1][2] = 1;
        rows[2][0] = 1;              rows[2][n] = 1;
        bitset<GAUSS_V> x;
        assert(gaussGF2(rows, n, x) == 3 && x[0] && !x[1] && !x[2]);

        vector<bitset<GAUSS_V>> bad(2);  // x0 = 0 and x0 = 1
        bad[0][0] = 1;
        bad[1][0] = 1; bad[1][n] = 1;
        assert(gaussGF2(bad, n, x) == -1);
    }

    // XorBasis against brute force over all subsets
    mt19937_64 rng(7);
    const long long MOD = 1000000007;
    for (int iter = 0; iter < 300; ++iter) {
        int n = 1 + rng() % 12;
        int bits = 1 + rng() % 6;
        vector<uint64_t> a(n);
        for (auto& v : a) v = rng() % (1ULL << bits);

        map<uint64_t, long long> ways;  // XOR value -> number of subsets (empty included)
        uint64_t bestNonEmptyMin = UINT64_MAX;
        for (int mask = 0; mask < (1 << n); ++mask) {
            uint64_t x = 0;
            for (int i = 0; i < n; ++i)
                if (mask >> i & 1) x ^= a[i];
            ++ways[x];
            if (mask) bestNonEmptyMin = min(bestNonEmptyMin, x);
        }

        XorBasis xb;
        for (auto v : a) xb.insert(v);
        assert(xb.maxXor() == ways.rbegin()->first);
        assert(xb.minXor() == bestNonEmptyMin);
        assert(xb.distinctCount() == ways.size());
        vector<uint64_t> sorted;
        for (auto& [v, w] : ways) sorted.push_back(v);
        for (size_t k = 0; k < sorted.size(); ++k) assert(xb.kth(k) == sorted[k]);
        for (uint64_t x = 0; x < (1ULL << bits); ++x) {
            assert(xb.canMake(x) == ways.count(x));
            assert(xb.countSubsets(x, MOD) == (ways.count(x) ? ways[x] % MOD : 0));
        }
        uint64_t y = rng() % (1ULL << bits), best = 0;
        for (auto& [v, w] : ways) best = max(best, y ^ v);
        assert(xb.maxXor(y) == best);

        // merge: split a in two halves
        XorBasis left, right;
        for (int i = 0; i < n; ++i) (i < n / 2 ? left : right).insert(a[i]);
        left.merge(right);
        assert(left.size == xb.size && left.cnt == xb.cnt && left.maxXor() == xb.maxXor());
        assert(left.minXor() == xb.minXor());
    }

    // RangeXorBasis against XorBasis built per range
    for (int iter = 0; iter < 50; ++iter) {
        int n = 1 + rng() % 30;
        vector<uint64_t> a(n);
        for (auto& v : a) v = rng() % 64;
        RangeXorBasis<6> rb;
        for (auto v : a) rb.push(v);
        for (int l = 0; l < n; ++l)
            for (int r = l; r < n; ++r) {
                XorBasis xb;
                for (int i = l; i <= r; ++i) xb.insert(a[i]);
                assert(rb.maxXor(l, r) == xb.maxXor());
                for (uint64_t x = 0; x < 64; ++x) assert(rb.canMake(l, r, x) == xb.canMake(x));
            }
    }

    cout << "05_xor_linear_algebra: all tests passed.\n";
}