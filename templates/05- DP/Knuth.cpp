// Minimum interval merge cost. Split [i,j] between k and k+1:
// dp[i][j] = cost(i,j) + min(dp[i][k] + dp[k+1][j]).
// For a <= b <= c <= d, require cost(b,c) <= cost(a,d) and
// cost(a,c)+cost(b,d) <= cost(a,d)+cost(b,c), or prove monotone opt directly.
// O(n^2) time with O(1) cost, O(n^2) active table entries. Each result fits long long.
const int MAXN = 2005;
long long dp[MAXN][MAXN];
int opt[MAXN][MAXN];

long long knuth(int n, const function<long long(int, int)> &cost) {
    assert(0 <= n && n <= MAXN);
    if (n == 0) return 0;
    for (int i = 0; i < n; ++i)
        dp[i][i] = 0, opt[i][i] = i;

    for (int len = 2; len <= n; ++len) {
        for (int i = 0; i + len <= n; ++i) {
            int j = i + len - 1;
            int lo = opt[i][j-1], hi = min(opt[i+1][j], j-1);
            __int128 best = (__int128)dp[i][lo] + dp[lo+1][j];
            opt[i][j] = lo;
            for (int k = lo+1; k <= hi; ++k) {
                __int128 cand = (__int128)dp[i][k] + dp[k+1][j];
                // Use the rightmost optimum consistently.
                if (cand <= best) best = cand, opt[i][j] = k;
            }
            dp[i][j] = best + cost(i,j);
        }
    }
    return dp[0][n-1];
}

long long C(int i, int j) {
    // Example: return prefix_sum[j+1] - prefix_sum[i] for nonnegative weights.
    return 0; // Replace this placeholder, or pass a callable to knuth().
}

void solve(int N) {
    cout << "Minimum Cost: " << knuth(N, C) << '\n';
}
