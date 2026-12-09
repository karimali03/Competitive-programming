// 02_runtime_size.cpp — bitset speed when the size is only known at runtime
//
// std::bitset<N> needs N at compile time. Options when the size depends on input:
//
//  Option                             | Time per shift-or | Memory           | Notes
//  -----------------------------------+-------------------+------------------+-----------------------
//  vector<char>                       | O(S) (no shift)   | S bytes          | simple, 64x slower DP
//  vector<bool>                       | O(S) (no shift)   | S/8 bytes        | slow proxy access
//  Template doubling (real bitset)    | O(S/64)           | <= 2x needed bits| instantiates many sizes
//  DynBitset (vector<uint64_t>)       | O(S/64)           | S/8 bytes        | write your own ops
//  boost::dynamic_bitset              | O(S/64)           | S/8 bytes        | not on most judges
//  Fixed cap bitset<MAX>              | O(MAX/64)         | MAX/8 bytes      | pays for MAX always

#include <bits/stdc++.h>
using namespace std;
// ---------------------------------------------------------------------------------------------
// DynBitset: runtime-size bitset on vector<uint64_t>. Memory ceil(n/64)*8 bytes.
// orShiftLeft(s) is "b |= b << s" in O(n/64).
// ---------------------------------------------------------------------------------------------
struct DynBitset {
    int n;
    vector<uint64_t> w;

    explicit DynBitset(int n = 0) : n(n), w((n + 63) / 64, 0) {}

    void set(int i) { w[i >> 6] |= 1ULL << (i & 63); }
    void reset(int i) { w[i >> 6] &= ~(1ULL << (i & 63)); }
    bool test(int i) const { return (w[i >> 6] >> (i & 63)) & 1; }

    int count() const {  // O(n/64)
        int c = 0;
        for (uint64_t x : w) c += __builtin_popcountll(x);
        return c;
    }

    // Clear bits at positions >= n in the last word.
    void trim() {
        if ((n & 63) && !w.empty()) w.back() &= (1ULL << (n & 63)) - 1;
    }

    // this |= this << s. Goes from high words to low so sources are still unmodified.
    void orShiftLeft(int s) {
        if (s >= n) return;
        int ws = s >> 6, bs = s & 63;
        for (int i = (int)w.size() - 1; i >= ws; --i) {
            uint64_t v = w[i - ws] << bs;
            if (bs && i - ws - 1 >= 0) v |= w[i - ws - 1] >> (64 - bs);
            w[i] |= v;
        }
        trim();
    }

    // O(n/64) each; both bitsets must have the same n.
    void operator&=(const DynBitset& o) { for (size_t i = 0; i < w.size(); ++i) w[i] &= o.w[i]; }
    void operator|=(const DynBitset& o) { for (size_t i = 0; i < w.size(); ++i) w[i] |= o.w[i]; }
    void operator^=(const DynBitset& o) { for (size_t i = 0; i < w.size(); ++i) w[i] ^= o.w[i]; }
};

// Subset sum with runtime maxSum at bitset speed. O(n * maxSum / 64), maxSum/8 bytes.
DynBitset subsetSumDyn(const vector<int>& values, int maxSum) {
    DynBitset b(maxSum + 1);
    b.set(0);
    for (int v : values) {
        assert(v >= 0);
        b.orShiftLeft(v);
    }
    return b;
}

int main() {
    mt19937 rng(12345);
    vector<int> vals;
    for (int i = 0; i < 40; ++i) vals.push_back(rng() % 500);
    int maxSum = 5000;

    // Plain DP as reference
    vector<char> dp(maxSum + 1, 0);
    dp[0] = 1;
    for (int v : vals)
        for (int s = maxSum; s >= v; --s) dp[s] = dp[s] || dp[s - v];

    DynBitset b = subsetSumDyn(vals, maxSum);
    int expected = 0;
    for (int s = 0; s <= maxSum; ++s) {
        assert(b.test(s) == (bool)dp[s]);
        expected += dp[s];
    }
    assert(b.count() == expected);
    cout << "02_runtime_size: all tests passed.\n";
}
