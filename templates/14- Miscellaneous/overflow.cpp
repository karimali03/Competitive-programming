#ifndef int
#include <algorithm>
#include <cassert>
#endif

// In a minimization DP, choose a cap above every relevant finite optimum.
// Saturation discards the amount past the cap. Signed overflow is undefined.
const long long INF = 2'000'000'000'000'000'000LL;

// Return min(INF, (x-1)*c) for x >= 1 and c >= 0. O(1) time/space.
// Division guard for environments without 128-bit integers.
long long calculateDirectCostMethod1(long long x, long long c) {
    assert(x >= 1 && c >= 0);
    if (c == 0) return 0;
    return x - 1 > INF / c ? INF : (x - 1) * c;
}

// Same contract using a signed 128-bit intermediate in GNU C++17.
long long calculateDirectCostMethod2(long long x, long long c) {
    assert(x >= 1 && c >= 0);
    return std::min<__int128>(INF, (__int128)(x - 1) * c);
}
