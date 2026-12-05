const int MOD = 1e9 + 7;

// Multiply by (1 + x^w) modulo MOD, keeping degrees 0..capacity.
void knapsack_add_one(vi& dp, int w) {
    assert(w >= 0);
    for (int j = (int)dp.size()-1; j >= w; --j)
        dp[j] = (dp[j] + dp[j-w]) % MOD;
}

// Divide by the factor of one known occurrence. For w=0 the factor is 2.
void knapsack_remove_one(vi& dp, int w) {
    assert(w >= 0);
    if (w == 0) {
        for (int& x : dp) x = 1LL * x * ((MOD+1)/2) % MOD;
        return;
    }
    for (int j = w; j < (int)dp.size(); ++j)
        dp[j] = (dp[j] - dp[j-w] + MOD) % MOD;
}

// Entry j counts subsets of item indices whose weight totals exactly j.
// Weights are nonnegative. O((weights.size()+1)*(mx+1)) time, O(mx+1) DP space.
vi knapsack_trick(int mx, vi weights) {
    assert(mx >= 0);
    vi dp(mx+1);
    dp[0] = 1;
    for (int w : weights) knapsack_add_one(dp, w);
    return dp;
}
