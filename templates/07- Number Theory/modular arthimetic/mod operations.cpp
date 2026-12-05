const int mod = 1000000007;

// Normalize before using residual representatives, including negative input.
int norm_mod(int a, int m = mod) {
    a %= m;
    return a < 0 ? a + m : a;
}

int add(int a, int b) {
    return (1LL * norm_mod(a) + norm_mod(b)) % mod;
}

int mul(int a, int b) {
    return (1LL * norm_mod(a) * norm_mod(b)) % mod;
}

int sub(int a, int b) {
    return norm_mod(norm_mod(a) - norm_mod(b));
}

// O(log b) time, O(1) space; exponent b >= 0 and modulus m > 0.
int fp(int a, int b, int m) {
    int res = 1 % m;
    a = norm_mod(a, m);
    while (b > 0) {
        if (b & 1) res = (__int128_t)a * res % m;
        a = (__int128_t)a * a % m;
        b >>= 1;
    }
    return res;
}

int fp(int a, int b) {
    return fp(a, b, mod);
}

// Fermat inverse. m must be prime, x must be nonzero modulo m.
int modinv(int x, int m) {
    return fp(x, m - 2, m);
}

int divison(int a, int b) {
    return mul(a, modinv(b, mod));
}
