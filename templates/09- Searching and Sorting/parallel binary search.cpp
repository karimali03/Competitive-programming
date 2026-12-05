struct KthLargestResult {
    bool found = false;
    int value = 0;
};

// Find the kth largest value for each {l,r,k}, with a closed 0-based range
// and 1-based k. Check found before reading value.
// Sort values, then sweep active array positions once per search round.
// O((n+q)*log^2(n+1)) time and O(n+q) extra space.
vector<KthLargestResult> parallel_kth_largest(const vector<int> &a,
                                             const vector<array<int,3>> &queries) {
    int n = a.size(), q = queries.size();
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int i, int j) { return a[i] > a[j]; });

    vector<int> lo(q), hi(q, -1);
    vector<KthLargestResult> ans(q);
    for (int i = 0; i < q; ++i) {
        auto [l,r,k] = queries[i];
        if (0 <= l && l <= r && r < n && 1 <= k && k <= r-l+1) hi[i] = n-1;
    }

    vector<int> head(n, -1), next_query(q), bit(n+1);
    auto prefix = [&](int p) {
        int sum = 0;
        for (; p > 0; p -= p & -p) sum += bit[p];
        return sum;
    };
    while (true) {
        bool pending = false;
        for (int i = 0; i < q; ++i) {
            if (lo[i] > hi[i]) continue;
            int mid = lo[i] + (hi[i]-lo[i])/2;
            next_query[i] = head[mid];
            head[mid] = i;
            pending = true;
        }
        if (!pending) return ans;

        fill(bit.begin(), bit.end(), 0);
        for (int mid = 0; mid < n; ++mid) {
            for (int p = order[mid]+1; p <= n; p += p & -p) ++bit[p];
            for (int id = head[mid]; id != -1; id = next_query[id]) {
                auto [l,r,k] = queries[id];
                if (prefix(r+1) - prefix(l) >= k) {
                    ans[id] = {true, a[order[mid]]};
                    hi[id] = mid-1;
                } else {
                    lo[id] = mid+1;
                }
            }
            head[mid] = -1;
        }
    }
}
