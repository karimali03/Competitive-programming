// Pass prefix_function(s) from kmp.cpp. Empty string has period 0.
// A period p means s[i] == s[i+p] for every valid i, even if p does not divide n.
// For example, "abababa" has period 2 but repeats no block a whole number of times.
int minimum_period(const vector<int> &pi) {
    return pi.empty() ? 0 : (int)pi.size() - pi.back();
}

// Length of the shortest block whose complete repetitions give s. O(1) after pi.
int repeating_block_length(const vector<int> &pi) {
    int n = pi.size(), p = minimum_period(pi);
    return p && n % p == 0 ? p : n;
}

// All positive periods in increasing order. O(number of periods) after pi.
vector<int> string_periods(const vector<int> &pi) {
    vector<int> periods;
    int n = pi.size();
    if (n == 0) return periods;
    for (int b = pi.back(); b > 0; b = pi[b - 1]) periods.push_back(n - b);
    periods.push_back(n);
    return periods;
}
