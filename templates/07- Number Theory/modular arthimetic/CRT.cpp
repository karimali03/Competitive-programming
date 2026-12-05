// All moduli must be positive. Residues can be negative.
long long modular_multiply(long long a, long long b, long long m) {
    long long res = (__int128_t)a * b % m;
    return res < 0 ? res + m : res;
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

// Return {x, period}, with 0 <= x < period and period=lcm(moduli).
// Empty system -> {0,1}; incompatible merge -> {-1,-1}; overflow -> {-1,0}.
// Stops at the first failed merge. O(k log(max modulus)) time, O(log(max modulus)) stack.
pair<long long, long long> crt(const vector<long long>& a, const vector<long long>& m) {
    assert(a.size() == m.size());
    using Wide = __int128_t;
    long long residue = 0, period = 1;
    for (size_t i = 0; i < a.size(); ++i) {
        assert(m[i] > 0);
        long long x, y;
        long long g = extendedGcd(period % m[i], m[i], x, y);
        Wide diff = (Wide)a[i] - residue;
        if (diff % g) return {-1, -1};
        Wide next_period = (Wide)period * (m[i] / g);
        if (next_period > LLONG_MAX) return {-1, 0};

        long long k = modular_multiply(diff / g % (m[i] / g), x, m[i] / g);
        residue = residue + (Wide)k * period; // strictly less than next_period
        period = next_period;
    }
    return {residue, period};
}
