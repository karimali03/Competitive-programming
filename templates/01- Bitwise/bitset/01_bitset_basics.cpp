// 01_bitset_basics.cpp — std::bitset members, iterating set bits, sieve
//
// w = 64 (word size). N = bitset length. "N/64" means ceil(N/64) words.
//
//  Operation                         | Time        | Notes
//  ----------------------------------+-------------+--------------------------------------------
//  bitset<N> b;                      | O(N/64)     | all zero. Memory = ceil(N/64)*8 bytes
//  b[i], b.test(i)                   | O(1)        | test() checks bounds (throws), [] doesn't
//  b.set(i) / reset(i) / flip(i)     | O(1)        |
//  b.set() / reset() / flip()        | O(N/64)     | whole bitset
//  b.count()                         | O(N/64)     | uses popcount per word
//  b.any() / none() / all()          | O(N/64)     | early exit possible
//  b.size()                          | O(1)        | = N
//  a & b, a | b, a ^ b, ~a           | O(N/64)     | also &=, |=, ^=
//  b << k, b >> k (and <<=, >>=)     | O(N/64)     | bits shifted out are lost
//  a == b, a != b                    | O(N/64)     |
//  b._Find_first()                   | O(N/64)     | GCC only; returns N if none
//  b._Find_next(i)                   | O(N/64)     | GCC only; first set bit > i, N if none
//  b.to_string()                     | O(N)        | bit N-1 first
//  b.to_ulong() / to_ullong()        | O(N/64)     | throws if a set bit doesn't fit
//  bitset<N>(string) / (ull)         | O(N)        |
//
//  LIMITATION: N must be a compile-time constant. For runtime sizes see 02_runtime_size.cpp.
//
//  Memory guide: bitset<10^6> = 125 KB, vector<bitset<2000>>(2000) = 500 KB,
//                vector<bitset<5000>>(5000) = ~3 MB.
//  Large bitsets go in global/static memory, not on the stack.
//
//  Functions in this file
//  ----------------------------------+----------------------+------------------------------
//  setBits (iterate set bits)        | O(N/64 + popcount)   | -
//  sieve (Eratosthenes)              | O(N log log N)       | N/8 bytes

#include <bits/stdc++.h>
using namespace std;

// Iterate set bits of a std::bitset (GCC). O(N/64 + number of set bits).
template <size_t N>
vector<int> setBits(const bitset<N>& b) {
    vector<int> res;
    for (size_t i = b._Find_first(); i < N; i = b._Find_next(i)) res.push_back((int)i);
    return res;
}

// Sieve of Eratosthenes. isComposite[i] = 1 for composite i (and 0, 1).
// Time O(N log log N), memory N/8 bytes (vs N bytes for vector<char>).
const int SIEVE_N = 1000000;
bitset<SIEVE_N + 1> isComposite;

void sieve() {
    isComposite.reset();
    isComposite[0] = isComposite[1] = 1;
    for (long long i = 2; i * i <= SIEVE_N; ++i)
        if (!isComposite[i])
            for (long long j = i * i; j <= SIEVE_N; j += i) isComposite[j] = 1;
}

int main() {
    // Basic members
    bitset<8> a("10110000"), b(0b00010001);
    assert(a.count() == 3 && (a & b).count() == 1 && (a | b).count() == 4);
    assert((a >> 4) == bitset<8>("00001011"));
    assert(a.to_string() == "10110000" && b.to_ullong() == 17);
    assert(a._Find_first() == 4 && a._Find_next(5) == 7 && a._Find_next(7) == 8);

    // setBits
    bitset<100> c;
    c[3] = c[50] = c[99] = 1;
    assert((setBits(c) == vector<int>{3, 50, 99}));

    // sieve: 78498 primes up to 10^6
    sieve();
    assert(SIEVE_N + 1 - (int)isComposite.count() == 78498);

    cout << "01_bitset_basics: all tests passed.\n";
}
