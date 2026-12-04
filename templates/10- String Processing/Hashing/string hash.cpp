const int P = 41;
// safe_primes = {31, 37, 41, 53, 59, 67, 71, 79, 89, 97}; 
const int M = 1e9 + 9;
const int MAXN = 1e6 + 5;
int p_pow[MAXN], inv_p_pow[MAXN];

// Fast modular exponentiation
long long mod_pow(long long base, long long exp, long long mod) {
    long long res = 1;
    while (exp) {
        if (exp & 1) res = res * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return res;
}

// Grow the shared table once; O(new powers) time, fixed O(MAXN) storage.
void ensure_hash_powers(int last) {
    assert(last < MAXN);
    static const long long inverse = mod_pow(P, M - 2, M);
    static int ready = 0;
    p_pow[0] = inv_p_pow[0] = 1;
    while (ready < last) {
        ++ready;
        p_pow[ready] = 1LL * p_pow[ready - 1] * P % M;
        inv_p_pow[ready] = inv_p_pow[ready - 1] * inverse % M;
    }
}

// Optional eager O(MAXN) preprocessing. Constructors grow the table as needed.
void INIT() { ensure_hash_powers(MAXN - 1); }

// Lowercase input, at most MAXN characters. Build O(n), query O(1).
struct StringHasher {
    vector<long long> hash;

    StringHasher(const string &s) {
        assert(s.size() <= (size_t)MAXN);
        int n = s.size();
        ensure_hash_powers(n - 1);
        hash.resize(n + 1, 0);
        for (int i = 0; i < n; i++) {
            hash[i + 1] = (hash[i] + 1LL * (s[i] - 'a' + 1) * p_pow[i]) % M;
        }
    }

    // 0-based inclusive; empty intervals hash to 0.
    long long get_hash(int l, int r) const {
        if (l > r) return 0;
        assert(0 <= l && r < (int)hash.size() - 1);
        long long h = (hash[r + 1] - hash[l] + M) % M;
        return h * inv_p_pow[l] % M;
    }
};
