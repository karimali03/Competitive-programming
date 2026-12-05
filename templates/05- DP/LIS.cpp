// O(n log n) time, O(n) space. Returns zero-based indices of one LIS.
// Use nondecreasing=true to allow ties. Empty input gives an empty witness.
vi lis_indices(const vi& v, bool nondecreasing = false) {
    vi tails, last, prev(v.size(), -1);
    for (int i = 0; i < (int)v.size(); ++i) {
        int j = (nondecreasing ? upper_bound(all(tails), v[i])
                               : lower_bound(all(tails), v[i])) - tails.begin();
        if (j > 0) prev[i] = last[j-1];
        if (j == (int)tails.size()) {
            tails.push_back(v[i]);
            last.push_back(i);
        } else {
            tails[j] = v[i];
            last[j] = i;
        }
    }
    vi out;
    for (int i = last.empty() ? -1 : last.back(); i != -1; i = prev[i])
        out.push_back(i);
    reverse(all(out));
    return out;
}

vi calcLIS(vi& v) {
    return lis_indices(v);
}

// Straightforward O(n^2) alternative; O(n) space. v stays reusable.
int lengthOfLIS(vi& v) {
    vi dp(v.size(), 1);
    int ans = 0;
    for (int i = 0; i < (int)v.size(); ++i) {
        for (int j = 0; j < i; ++j)
            if (v[j] < v[i]) dp[i] = max(dp[i], dp[j] + 1);
        ans = max(ans, dp[i]);
    }
    return ans;
}
