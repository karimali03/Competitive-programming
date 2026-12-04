
// Constants
const int MAXN = 2e5 + 5;
const int M1 = 1e9 + 7, M2 = 1e9 + 9;
const int P1 = 54, P2 = 37;

// Precomputed arrays
int p_pow1[MAXN], inv_p_pow1[MAXN];
int p_pow2[MAXN], inv_p_pow2[MAXN];

// Modular exponentiation (Fermat's little theorem for inverse)
long long mod_pow(long long base, long long exp, long long mod) {
    long long res = 1;
    while (exp) {
        if (exp & 1) res = res * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return res;
}

// Grow the shared tables once; O(new powers), fixed O(MAXN) storage.
void ensure_hash_powers(int last) {
    assert(last < MAXN);
    static const long long inverse1 = mod_pow(P1, M1 - 2, M1);
    static const long long inverse2 = mod_pow(P2, M2 - 2, M2);
    static int ready = 0;
    p_pow1[0] = p_pow2[0] = inv_p_pow1[0] = inv_p_pow2[0] = 1;
    while (ready < last) {
        ++ready;
        p_pow1[ready] = 1LL * p_pow1[ready - 1] * P1 % M1;
        p_pow2[ready] = 1LL * p_pow2[ready - 1] * P2 % M2;
        inv_p_pow1[ready] = inv_p_pow1[ready - 1] * inverse1 % M1;
        inv_p_pow2[ready] = inv_p_pow2[ready - 1] * inverse2 % M2;
    }
}

// Optional eager O(MAXN) preprocessing. Constructors grow the tables as needed.
void INIT() { ensure_hash_powers(MAXN - 1); }

// Lowercase input, at most MAXN characters. Build O(n), query O(1).
struct DoubleHasher {
    vector<long long> hash1, hash2;

    DoubleHasher(const string &s) {
        assert(s.size() <= (size_t)MAXN);
        int n = s.size();
        ensure_hash_powers(n - 1);
        hash1.resize(n + 1, 0);
        hash2.resize(n + 1, 0);

        for (int i = 0; i < n; i++) {
            hash1[i + 1] = (hash1[i] + 1LL * (s[i] - 'a' + 1) * p_pow1[i]) % M1;
            hash2[i + 1] = (hash2[i] + 1LL * (s[i] - 'a' + 1) * p_pow2[i]) % M2;
        }
    }

    // 0-based inclusive; empty intervals hash to {0,0}.
    pair<long long, long long> get_hash(int l, int r) const {
        if (l > r) return {0, 0};
        assert(0 <= l && r < (int)hash1.size() - 1);
        long long h1 = (hash1[r + 1] - hash1[l] + M1) % M1;
        h1 = h1 * inv_p_pow1[l] % M1;

        long long h2 = (hash2[r + 1] - hash2[l] + M2) % M2;
        h2 = h2 * inv_p_pow2[l] % M2;

        return {h1, h2};
    }
};
