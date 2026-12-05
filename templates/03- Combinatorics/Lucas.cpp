// C(n,k) modulo a small prime p when n can be >= p.
// Require prime p >= 2. O(p) build and space, O(log_p(n+1)) per query.
// Example: LucasBinomial binom(7); binom.choose(100, 3) returns 0.
struct LucasBinomial {
    int p;
    vector<long long> fact, inv_fact;

    explicit LucasBinomial(int prime) : p(prime), fact(p, 1), inv_fact(p, 1) {
        for (int i = 1; i < p; ++i) fact[i] = multiply(fact[i - 1], i);
        long long base = fact[p - 1], inverse = 1;
        for (int exponent = p - 2; exponent; exponent >>= 1) {
            if (exponent & 1) inverse = multiply(inverse, base);
            base = multiply(base, base);
        }
        inv_fact[p - 1] = inverse;
        for (int i = p - 1; i > 0; --i) inv_fact[i - 1] = multiply(inv_fact[i], i);
    }

    long long choose(long long n, long long k) const {
        if (k < 0 || k > n) return 0;
        long long ans = 1;
        while (k > 0) {
            int a = n % p, b = k % p;
            if (b > a) return 0;
            long long digit = multiply(fact[a], inv_fact[b]);
            digit = multiply(digit, inv_fact[a - b]);
            ans = multiply(ans, digit);
            n /= p;
            k /= p;
        }
        return ans;
    }

private:
    long long multiply(long long a, long long b) const {
        return (__int128)a * b % p;
    }
};
