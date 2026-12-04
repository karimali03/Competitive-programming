// Count permutations of 1..n with the n-1 adjacent relations in s.
// O(n^2) time, O(n) space, modulo MOD. Empty s means n=1.
const int MOD = 1e9 + 7;
int count_inequality_permutations(const string& s) {
    vi dp = {1};
    for (char c : s) {
        assert(c == '<' || c == '>');
        int m = dp.size();
        vi pref(m+1), next(m+1);
        for (int i = 0; i < m; ++i) pref[i+1] = (pref[i] + dp[i]) % MOD;
        // r is the zero-based rank of the new last value.
        for (int r = 0; r <= m; ++r) {
            next[r] = c == '<' ? pref[r] : (pref[m] - pref[r] + MOD) % MOD;
        }
        dp.swap(next);
    }
    int ans = 0;
    for (int ways : dp) ans = (ans + ways) % MOD;
    return ans;
}

void solve(int test_case) {
    int n;
    string s;
    cin >> n;
    if (n > 1) cin >> s;
    cout << count_inequality_permutations(s) << '\n';
}
