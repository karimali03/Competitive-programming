// Choose items from distinct groups. ch contains nonnegative group sizes.
// Return {number of pairs, number of triples}. O(ch.size()) time, O(1) space.
// The running sum, pair and triple counts must fit long long.
pair<long long, long long> countPairsAndTriples(const vector<int>& ch) {
    long long sum = 0, pairs = 0, triples = 0;
    for (int s : ch) {
        // Each coefficient uses only the groups processed before this one.
        triples += s * pairs;
        pairs += s * sum;
        sum += s;
    }
    return {pairs, triples};
}

// Count ways of choosing exactly k items. k = 0 gives 1.
// O(ch.size() * k) time, O(k) space. Every stored coefficient must fit long long.
// This extracts [x^k] from the product of (1 + ch[i] * x).
long long countFromDistinctGroups(const vector<int>& ch, int k) {
    if (k < 0 || (size_t)k > ch.size()) return 0;
    vector<long long> dp(k + 1);
    dp[0] = 1;
    for (int s : ch)
        for (int i = k; i >= 1; --i)
            dp[i] += s * dp[i - 1];
    return dp[k];
}
