// dp[x][y] is the minimum cost to construct sums x and y in [0,63].
// Each value v in [1,62] can go to at most one sum and costs 2^v.
// LLONG_MAX denotes unreachable. Descending both coordinates prevents reuse.
// O(62*64^2) preprocessing, O(64^2) space and O(1) lookup.
const long long INF = LLONG_MAX;
long long dp[64][64];

void init() {
    for (auto& row : dp) fill(begin(row), end(row), INF);
    dp[0][0] = 0;
    for (int val = 1; val <= 62; ++val) {
        long long cost = 1LL << val;
        for (int x = 63; x >= 0; --x) {
            for (int y = 63; y >= 0; --y) {
                if (dp[x][y] >= INF - cost) continue;
                long long cand = dp[x][y] + cost;
                if (x + val < 64) dp[x+val][y] = min(dp[x+val][y], cand);
                if (y + val < 64) dp[x][y+val] = min(dp[x][y+val], cand);
            }
        }
    }
}
