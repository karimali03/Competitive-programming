// Maximum sum of a nonempty contiguous subarray. Empty input gives 0.
// O(n) time and O(1) space. The maximum subarray sum must fit long long.
long long max_subarray_sum(const vi& v) {
    if (v.empty()) return 0;
    long long ending = 0, best = LLONG_MIN;
    for (int x : v) {
        ending = max(0LL, ending) + x;
        best = max(best, ending);
    }
    return best;
}

void solve(int test_case) {
    int n;
    cin >> n;
    vi v(n);
    for (auto& x : v) cin >> x;
    cout << max_subarray_sum(v) << '\n';
}
