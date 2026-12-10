// ===================== PROBABILITY TEMPLATE (mod) =====================
const long long MOD = 998244353;

struct mint {
    long long v;
    mint(long long x = 0) : v((x % MOD + MOD) % MOD) {}
    friend mint operator+(mint a, mint b) { return a.v + b.v; }
    friend mint operator-(mint a, mint b) { return a.v - b.v; }
    friend mint operator*(mint a, mint b) { return a.v * b.v; }
    friend mint operator/(mint a, mint b) { return a * b.inv(); }
    friend bool operator!=(mint a, mint b) { return a.v != b.v; }
    mint& operator+=(mint o) { return *this = *this + o; }
    mint& operator*=(mint o) { return *this = *this * o; }
    mint pw(long long e) const { mint r = 1, b = *this; for (; e; e >>= 1, b *= b) if (e & 1) r *= b; return r; }
    mint inv() const { return pw(MOD - 2); }          // MOD must be prime
};

/* ---------- CHEAT SHEET ----------
P(not A)   = 1 - P(A)                 "at least one" = 1 - P(none)
P(A or B)  = P(A) + P(B) - P(A and B)
P(A and B) = P(A) * P(B|A)            (= P(A)*P(B) if independent)
P(A|B)     = P(A and B) / P(B)        Bayes: P(B|A) * P(A) / P(B)

E[X+Y] = E[X] + E[Y]   ALWAYS  -> split answer into pieces, add P(piece)*value
E[XY]  = E[X]*E[Y]     only if independent
E[X]   = sum_{k>=1} P(X >= k)      (X integer >= 0; good for E[max])

first success, chance p   -> 1/p tries
N tries, chance p         -> N*p successes
collect all n types       -> n*(1 + 1/2 + ... + 1/n)

Prob DP: forward.   dp[start]=1, dp[j] += dp[i]*P(i->j)
EV DP:   backward.  E[end]=0,   E[i] = cost + sum P(i->j)*E[j]
Self-loop: E = c + q*E + rest  ->  E = (c + rest) / (1 - q)
Cycles:    use solveEV (gauss), n <= ~500

HIDDEN p (chosen once, reused) -> state needs #successes s:
    P(next success) = (s + 1) / (n + 2)     n = observed trials
    "alive although event kills" = 1 failure (n++, s same)
    uniform prior: P(exactly s of n) = 1/(n+1)
------------------------------------ */

// hidden p, uniform prior: chance next is success after n trials, s successes
mint nextP(int n, int s) { return mint(s + 1) / mint(n + 2); }

// E[i] = c[i] + sum_j P[i][j]*E[j]   (end states: P row = 0, c = 0)
vector<mint> solveEV(vector<vector<mint>> P, vector<mint> c) {
    int n = c.size();
    vector<vector<mint>> a(n, vector<mint>(n + 1));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) a[i][j] = mint(i == j) - P[i][j];
        a[i][n] = c[i];
    }
    for (int col = 0, row = 0; col < n; col++) {
        int piv = -1;
        for (int i = row; i < n; i++) if (a[i][col] != 0) { piv = i; break; }
        if (piv < 0) continue;
        swap(a[piv], a[row]);
        mint iv = a[row][col].inv();
        for (auto& x : a[row]) x *= iv;
        for (int i = 0; i < n; i++) if (i != row) {
            mint f = a[i][col];
            for (int j = col; j <= n; j++) a[i][j] = a[i][j] - f * a[row][j];
        }
        row++;
    }
    vector<mint> E(n);
    for (int i = 0; i < n; i++) E[i] = a[i][n];
    return E;
}

/* ---------- HIDDEN-p DP example ----------
vector<mint> dp(N + 2), nd(N + 2);  dp[0] = 1;
for (int d = 0; d < N; d++) {                 // d = observed so far
    fill(nd.begin(), nd.end(), mint(0));
    for (int s = 0; s <= d; s++) {
        mint p = nextP(d, s);
        nd[s + 1] += dp[s] * p;               // success
        nd[s]     += dp[s] * (1 - p);         // failure / survived
    }
    swap(dp, nd);
}
------------------------------------------ */