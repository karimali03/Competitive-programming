// 07_integer_bit_tricks.cpp — bit tricks on int / long long masks
// Compile: g++ -std=c++17 -O2 07_integer_bit_tricks.cpp   (C++20 for the <bit> functions)
//
// Builtins (GCC/Clang), all O(1). Use the "ll" versions for 64-bit values.
//     __builtin_popcount(x)    number of 1 bits          __builtin_popcountll(x)
//     __builtin_ctz(x)         trailing zeros (x != 0!)  __builtin_ctzll(x)
//     __builtin_clz(x)         leading zeros  (x != 0!)  __builtin_clzll(x)
//     __builtin_parity(x)      popcount % 2              __builtin_parityll(x)
//     __builtin_ffs(x)         index of lowest 1, 1-based; 0 if x == 0
//     floor(log2(x))  = 31 - __builtin_clz(x)   /  63 - __builtin_clzll(x)
//
// C++20 <bit> (unsigned types only), O(1):
//     popcount(x), countr_zero(x), countl_zero(x), countr_one(x), countl_one(x),
//     bit_width(x)  (= floor(log2 x) + 1, 0 for 0), has_single_bit(x) (power of two),
//     bit_floor(x), bit_ceil(x), rotl(x, k), rotr(x, k)
//
// One-liners, O(1):
//     x & -x               lowest set bit (as a value)
//     x & (x - 1)          clear lowest set bit
//     x | (x + 1)          set lowest zero bit
//     x && !(x & (x-1))    x is a power of two
//     (x >> i) & 1         test bit i
//     x | (1 << i)         set bit i      (use 1LL << i for i >= 31)
//     x & ~(1 << i)        clear bit i
//     x ^ (1 << i)         flip bit i
//     (1 << n) - 1         mask of n ones
//
//  Function            | Time                     | Memory
//  --------------------+--------------------------+-------------
//  bitsOf              | O(popcount)              | -
//  submasks            | O(2^popcount(mask))      | -
//    (over all masks)  | O(3^n) total             |
//  nextSamePopcount    | O(1) per step            | -
//  sumOverSubsets      | O(n * 2^n)               | 2^n values

#include <bits/stdc++.h>
using namespace std;

// Iterate set bits of an integer.
vector<int> bitsOf(unsigned long long x) {
    vector<int> res;
    while (x) {
        res.push_back(__builtin_ctzll(x));
        x &= x - 1;
    }
    return res;
}

// All submasks of mask, including 0 and mask itself.
vector<int> submasks(int mask) {
    vector<int> res;
    for (int s = mask;; s = (s - 1) & mask) {
        res.push_back(s);
        if (s == 0) break;
    }
    return res;
}

// Gosper's hack: next larger number with the same popcount.
// All k-subsets of n: for (x = (1<<k)-1; x < (1<<n); x = nextSamePopcount(x))
long long nextSamePopcount(long long x) {
    long long c = x & -x, r = x + c;
    return (((r ^ x) >> 2) / c) | r;
}

// SOS DP: f[mask] becomes the sum of f[sub] over all submasks sub of mask.
// For sum over supersets: if (!(mask >> i & 1)) f[mask] += f[mask | 1 << i].
void sumOverSubsets(vector<long long>& f, int n) {
    assert((int)f.size() == (1 << n));
    for (int i = 0; i < n; ++i)
        for (int mask = 0; mask < (1 << n); ++mask)
            if (mask >> i & 1) f[mask] += f[mask ^ (1 << i)];
}

int main() {
    // Builtins and one-liners
    int x = 0b101100;
    assert(__builtin_popcount(x) == 3 && __builtin_ctz(x) == 2 && 31 - __builtin_clz(x) == 5);
    assert((x & -x) == 0b100 && (x & (x - 1)) == 0b101000 && (x | (x + 1)) == 0b101101);

    assert((bitsOf(0b101001) == vector<int>{0, 3, 5}));
    assert(submasks(0b101).size() == 4);

    assert(nextSamePopcount(0b0111) == 0b1011);
    int cnt = 0;  // C(5, 2) = 10
    for (long long y = 0b11; y < (1 << 5); y = nextSamePopcount(y)) ++cnt;
    assert(cnt == 10);

    vector<long long> f = {1, 2, 3, 4};  // n = 2
    sumOverSubsets(f, 2);
    assert((f == vector<long long>{1, 3, 4, 10}));

    cout << "07_integer_bit_tricks: all tests passed.\n";
}
