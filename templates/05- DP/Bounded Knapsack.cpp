// Item types: {positive weight, signed value, nonnegative multiplicity}.
// Returns the best value for each at-most capacity 0..capacity. Zero items are allowed.
// O(types*capacity) time, O(capacity) extra space. Answers fit long long.
vector<long long> bounded_knapsack(int capacity, const vector<array<int,3>>& types) {
    assert(capacity >= 0);
    vector<long long> dp((size_t)capacity+1);
    for (auto [weight, value, count] : types) {
        assert(weight > 0 && count >= 0);
        for (int r = 0; r < weight && r <= capacity; ++r) {
            deque<pair<int,__int128>> candidates;
            for (int j = 0; j <= (capacity-r)/weight; ++j) {
                int total = r + j*weight;
                __int128 gain = (__int128)j*value;
                __int128 key = dp[total] - gain;
                while (!candidates.empty() && candidates.front().first < j-count)
                    candidates.pop_front();
                while (!candidates.empty() && candidates.back().second <= key)
                    candidates.pop_back();
                candidates.push_back({j, key});
                dp[total] = candidates.front().second + gain;
            }
        }
    }
    return dp;
}
