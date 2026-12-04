using int128 = __int128_t;

// Print signed 128-bit integers, including the smallest signed value.
std::ostream& operator<<(std::ostream& os, int128 val) {
    bool neg = val < 0;
    __uint128_t mag = neg ? 0 - (__uint128_t)val : val;
    string s;
    do {
        s += char('0' + mag % 10);
        mag /= 10;
    } while (mag);
    if (neg) s += '-';
    reverse(s.begin(), s.end());
    return os << s;
}

// Nonnegative gcd of a,b >= 0, with a*x+b*y=g.
long long extendedGcd(long long a, long long b, long long &x, long long &y) {
    if (a == 0) {
        x = 0;
        y = 1;
        return b;
    }
    long long x1, y1;
    long long g = extendedGcd(b % a, a, x1, y1);
    x = y1 - (b / a) * x1;
    y = x1;
    return g;
}

// For positive long long moduli, return the canonical residue and its period.
// Empty system -> {0,1}; incompatible merge -> {-1,-1}; overflow -> {-1,0}.
// Stops at the first failed merge. O(k log(max modulus)) time, O(log(max modulus)) stack.
pair<int128, int128> crt128(const vector<long long>& a, const vector<long long>& m) {
    assert(a.size() == m.size());
    int128 residue = 0, period = 1;
    for (size_t i = 0; i < a.size(); ++i) {
        assert(m[i] > 0);
        long long x, y;
        long long g = extendedGcd(period % m[i], m[i], x, y);
        // Reduce the difference first to keep the next product in signed 128 bits.
        long long diff = ((int128)a[i] - residue % m[i]) % m[i];
        if (diff % g) return {-1, -1};

        long long step = m[i] / g;
        if (period > numeric_limits<int128>::max() / step) return {-1, 0};
        long long k = (int128)(diff / g) * x % step;
        if (k < 0) k += step;
        residue += (int128)k * period;
        period *= step;
    }
    return {residue, period};
}

// Compatibility wrapper for callers requiring a long long period.
pair<long long, long long> crt(const vector<long long>& a, const vector<long long>& m) {
    auto [residue, period] = crt128(a, m);
    if (period > LLONG_MAX) return {-1, 0};
    return {residue, period};
}
