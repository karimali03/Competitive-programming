// Requires conv, ntt, modpow and mod from NTT.cpp. Exponent must be nonnegative.
// Keep degrees <= limit without padding. O(C log(p+1)), where C is the cost
// of convolving the largest intermediate polynomials.
vector<int> poly_pow(vector<int> poly, int p, int limit = 1000000000) {
    assert(p >= 0);
    if (limit < 0) return {};
    auto trim = [&](vector<int>& coeff) {
        if (!coeff.empty() && coeff.size() - 1 > (size_t)limit) coeff.resize((size_t)limit + 1);
    };
    trim(poly);
    vector<int> ans{1};
    while (p) {
        if (p & 1) {
            ans = conv(ans, poly);
            trim(ans);
        }
        p >>= 1;
        if (p) {
            poly = conv(poly, poly);
            trim(poly);
        }
    }
    return ans;
}

// Untruncated power using one forward transform and one inverse transform.
// O(N log N + N log(p+1)), where N covers degree p*(|a|-1).
vector<int> conv(const vector<int> &a, ll p) {
    assert(p >= 0);
    if (p == 0) return {1};
    if (a.empty()) return {};
    __int128_t size = 1 + (__int128_t)(a.size() - 1) * p;
    assert(size <= (1 << 23));
    int s = size, n = 1;
    while (n < s) n <<= 1;
    int inv = modpow(n, mod - 2, mod);
    vector<int> L(a), out(n);
    L.resize(n);
    ntt(L);
    for (int i = 0; i < n; ++i) out[-i & (n - 1)] = modpow(L[i], p, mod) * inv % mod;
    ntt(out);
    return {out.begin(), out.begin() + s};
}
