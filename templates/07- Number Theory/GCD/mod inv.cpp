// Extended gcd in O(log max(|a|,|b|)) time and stack space.
// Returns a nonnegative gcd; the outputs must fit in long long.
long long extendedGcd(long long a, long long b, long long &x, long long &y) {
    if (a == 0) {
        x = 0;
        y = b < 0 ? -1 : 1;
        return (__int128_t)b * y;
    }
    long long x1, y1;
    __int128_t wa = a, wb = b;
    long long g = extendedGcd(wb % wa, a, x1, y1);
    x = y1 - (wb / wa) * x1;
    y = x1;
    return g;
}

// Return x in [0,m) with a*x == 1 (mod m), or -1 if gcd(a,m) != 1.
// Requires m > 0. The modulus can be composite; for m=1 returns 0.
long long modInverse(long long a, long long m) {
    assert(m > 0);
    a %= m;
    if (a < 0) a += m;
    long long x, y;
    if (extendedGcd(a, m, x, y) != 1) return -1;
    x %= m;
    return x < 0 ? x + m : x;
}

// Solve a*x == b (mod m). Return {least nonnegative x, period}, or {-1,-1}.
// All solutions differ by multiples of m/gcd(a,m).
pair<long long, long long> solveCongruence(long long a, long long b, long long m) {
    assert(m > 0);
    a %= m;
    if (a < 0) a += m;
    long long x, y;
    long long g = extendedGcd(a, m, x, y);
    if (b % g) return {-1, -1};
    long long period = m / g;
    long long answer = (__int128_t)x * (b / g) % period;
    if (answer < 0) answer += period;
    return {answer, period};
}
