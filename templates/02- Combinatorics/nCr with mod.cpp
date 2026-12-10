const int N = 1'000'005;
const int MOD = 1'000'000'007;

int fact[N], inv_fact[N];

int fp(int x, int y) {
    x = (x % MOD + MOD) % MOD;
    int res = 1;

    while (y > 0) {
        if (y & 1) res = 1LL * res * x % MOD;
        x = 1LL * x * x % MOD;
        y >>= 1;
    }

    return res;
}

// O(N + log MOD)
void INIT() {
    fact[0] = 1;

    for (int i = 1; i < N; i++)
        fact[i] = 1LL * i * fact[i - 1] % MOD;

    inv_fact[N - 1] = fp(fact[N - 1], MOD - 2);

    for (int i = N - 2; i >= 0; i--)
        inv_fact[i] = 1LL * inv_fact[i + 1] * (i + 1) % MOD;
}

// Combinations - O(1)
int nCr(int n, int k) {
    if (n < 0 || k < 0 || k > n) return 0;
    assert(n < N);

    return 1LL * fact[n] * inv_fact[k] % MOD
                         * inv_fact[n - k] % MOD;
}

// Permutations - O(1)
int nPr(int n, int r) {
    if (n < 0 || r < 0 || r > n) return 0;
    assert(n < N);

    return 1LL * fact[n] * inv_fact[n - r] % MOD;
}

// Modular inverse - O(1), for 1 <= x < N
int inv(int x) {
    assert(x > 0 && x < N);

    return 1LL * fact[x - 1] * inv_fact[x] % MOD;
}

// Catalan numbers - O(1)
// C(n) = nCr(2n, n) - nCr(2n, n+1)
int catalan(int n) {
    if (n < 0) return 0;

    return (nCr(2 * n, n) - nCr(2 * n, n + 1) + MOD) % MOD;
}

// 1. Identical balls, distinct boxes, empty allowed
// x1 + x2 + ... + xk = balls, xi >= 0
// O(1)
int starsAndBars(int balls, int boxes) {
    if (balls < 0 || boxes < 0) return 0;
    if (boxes == 0) return balls == 0;

    return nCr(balls + boxes - 1, boxes - 1);
}

// 2. Identical balls, distinct boxes, NO empty boxes
// xi >= 1
// O(1)
int starsAndBarsNoEmpty(int balls, int boxes) {
    return starsAndBars(balls - boxes, boxes);
}

// 3. Identical balls, distinct boxes, each gets AT LEAST L
// xi >= L
// O(1)
int starsAndBarsLowerBound(int balls, int boxes, int L) {
    if (L < 0 || boxes < 0) return 0;

    return starsAndBars(balls - 1LL * L * boxes, boxes);
}

// 4. Identical balls, distinct boxes, each gets [L, R]
// L <= xi <= R
// Inclusion-exclusion - O(boxes) worst case
int starsAndBarsBounds(int balls, int boxes, int L, int R) {
    if (balls < 0 || boxes < 0 || L < 0 || L > R)
        return 0;

    if (boxes == 0) return balls == 0;

    if (balls < 1LL * boxes * L ||
        balls > 1LL * boxes * R)
        return 0;

    int adjusted = balls - 1LL * boxes * L;
    ll width = 1LL * R - L + 1;
    int res = 0;

    for (int i = 0; i <= min(1LL * boxes, adjusted / width); i++) {
        int val = adjusted - i * width;

        int ways = 1LL * nCr(boxes, i)
                       * starsAndBars(val, boxes) % MOD;

        if (i & 1)
            res = (res - ways + MOD) % MOD;
        else
            res = (0LL + res + ways) % MOD;
    }

    return res;
}



