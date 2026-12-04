// Prime MOD, N <= MOD; factorial indices 0..N-1.
// INIT O(N + log MOD), space O(N); nCr/nPr/catalan O(1); bounded stars/bars O(boxes).
// Build before queries. Valid upper binomial indices must be < N.
const int N = 1'000'005;
const int MOD = 1'000'000'007;
int fact[N], inv_fact[N];

int fp(int x, int y) {
    int res = 1;
    while (y > 0) {
        if (y & 1) res = 1LL * res * x % MOD;
        x = 1LL * x * x % MOD;
        y >>= 1;
    }
    return res;
}

void INIT() {
    fact[0] = inv_fact[0] = 1;
    for (int i = 1; i < N; i++) 
        fact[i] = 1LL * i * fact[i - 1] % MOD;
    inv_fact[N-1] = fp(fact[N-1], MOD-2);
    for(int i=N-2;i>=0;i--) inv_fact[i] = 1LL * inv_fact[i+1] * (i+1) % MOD;
}

int nCr(int n, int k) {
    if (n < k || k < 0) return 0;
    assert(n < N);
    return 1LL * fact[n] * inv_fact[k] % MOD * inv_fact[n - k] % MOD;
}

int nPr(int n, int r) {
    if (n < r || r < 0) return 0;
    assert(n < N);
    return 1LL * fact[n] * inv_fact[n - r] % MOD;
}

int catalan(int n) {
    if (n < 0) return 0;
    if (n == 0) return 1;
    assert(n <= (N - 1) / 2);
    return (nCr(2*n,n) - nCr(2*n,n+1) + MOD) % MOD;
}

// Identical balls, distinct boxes. Zero boxes allow only the empty assignment.
static int starsAndBarsWide(__int128 balls, int boxes) {
    if (balls < 0 || boxes < 0) return 0;
    if (boxes == 0) return balls == 0;
    __int128 upper = balls + boxes - 1;
    assert(upper < N);
    return nCr((int)upper, boxes - 1);
}

// 1. Empty boxes allowed.
int starsAndBars(int balls, int boxes) {
    return starsAndBarsWide(balls, boxes);
}

// 2. Each box receives at least one ball.
int starsAndBarsNoEmpty(int balls, int boxes) {
    return starsAndBarsWide((__int128)balls - boxes, boxes);
}

// 3. Each box receives at least L balls, L >= 0.
int starsAndBarsLowerBound(int balls, int boxes, int L) {
    if (L < 0) return 0;
    return starsAndBarsWide((__int128)balls - (__int128)L * boxes, boxes);
}

// 4. Each box receives between L and R balls, inclusive, for 0 <= L <= R.
int starsAndBarsBounds(int balls, int boxes, int L, int R) {
    if (balls < 0 || boxes < 0 || L < 0 || R < L) return 0;
    if (boxes == 0) return balls == 0;
    __int128 adjusted = (__int128)balls - (__int128)boxes * L;
    if (adjusted < 0 || balls > (__int128)boxes * R) return 0;
    assert(boxes < N);
    // Inclusion-exclusion over boxes that exceed R after shifting out L.
    __int128 width = (__int128)R - L + 1;
    int res = 0;
    for (int i = 0; i <= boxes; i++) {
        int sign = (i & 1) ? -1 : 1;
        __int128 val = adjusted - i * width;
        if (val < 0) break;
        int ways = 1LL * nCr(boxes, i) * starsAndBarsWide(val, boxes) % MOD;
        res = (res + 1LL * sign * ways + MOD) % MOD;
    }
    return res;
}


