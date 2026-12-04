// Euclid in O(log max(|a|,|b|)) time and O(1) space. Result is nonnegative.
// The returned gcd or lcm must fit in int (long long under the contest preamble).
int gcd(int a, int b) {
    __int128_t x = a, y = b;
    while (y) {
        x %= y;
        swap(x, y);
    }
    return x < 0 ? -x : x;
}

int LCM(int a, int b) {
    if (!a || !b) return 0;
    __int128_t value = (__int128_t)(a / gcd(a, b)) * b;
    return value < 0 ? -value : value;
}

// Binary gcd with the same contract. Keep magnitudes unsigned for LLONG_MIN.
int bin_gcd(int a, int b) {
    unsigned long long x = a < 0 ? 0ULL - (unsigned long long)a : a;
    unsigned long long y = b < 0 ? 0ULL - (unsigned long long)b : b;
    if (!x || !y) return x | y;
    unsigned shift = __builtin_ctzll(x | y);
    x >>= __builtin_ctzll(x);
    do {
        y >>= __builtin_ctzll(y);
        if (x > y) swap(x, y);
        y -= x;
    } while (y);
    return x << shift;
}
