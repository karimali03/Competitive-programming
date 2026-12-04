// Count nonempty subarrays with at most k distinct values. O(n log(d+1))
// time and O(d) space, where d is the smaller of k and the distinct count.
long long atMostK(vector<int>& a, int k) {
    if (k <= 0) return 0;
    map<int,int> freq;
    int l = 0;
    long long res = 0;
    for (int r = 0; r < a.size(); r++) {
        freq[a[r]]++;
        while (freq.size() > k) {
            if (--freq[a[l]] == 0) freq.erase(a[l]);
            l++;
        }
        res += (r - l + 1); // all subarrays ending at r
        // 1. Both l and r only move forward -> O(n) map operations
        // 2. At this point, window [l, r] is valid (at most k distinct)
        // 3. All subarrays ending at r and starting anywhere from l..r are valid
        //    -> there are (r - l + 1) such subarrays
    }
    return res;
}
// To get exactly K distinct subarrays:
// For K > 0 use atMostK(a, K) - atMostK(a, K-1). For K <= 0 return 0.


// cnt[1..M] contains nonnegative weights. Return the shortest circular
// length with sum >= NEED (0 for NEED <= 0, -1 if impossible). O(M) time, O(1) space.
int circular_two_pointer(vector<int>& cnt, int M, long long NEED) {
    if (NEED <= 0) return 0;
    int best = -1;
    long long r = 1;
    __int128 sum = 0;
    for (int l = 1; l <= M; l++) {
        // Expand right pointer until condition is satisfied
        while (r - l < M && sum < NEED) {
            int pos = (r - 1) % M + 1; // int pos = r % n; (0 indexed)
            sum += cnt[pos];
            r++;
        }
        // Current window is [l, r)
        if (sum >= NEED) {
            int len = r - l;
            if (best == -1 || len < best) best = len;
        }
        // Remove left position before l moves
        sum -= cnt[l];
    }

    return best;
}
