// Return possible subset sums for nonnegative values up to maxSum.
// possible[s] is 1 iff some subset has sum s. Sums above maxSum are ignored.
// Use when maxSum is known at runtime. O(n*(maxSum+1)) time and O(maxSum+1) space.
vector<char> possibleSubsetSums(const vector<int>& values, int maxSum) {
    assert(maxSum >= 0);
    vector<char> possible((size_t)maxSum + 1, 0);
    possible[0] = 1;

    for (int value : values) {
        assert(value >= 0);
        for (int sum = maxSum; sum >= value; --sum) {
            possible[sum] = possible[sum] || possible[sum - value];
        }
    }

    return possible;
}

// Return true if target can be formed as a subset sum of nonnegative values.
// Use when you only need one target answer.
bool canMakeSubsetSum(const vector<int>& values, int target) {
    assert(target >= 0);
    return possibleSubsetSums(values, target)[target];
}

// Return all reachable subset sums up to maxSum.
// Use when you need to iterate over the actual sums instead of checking a bit.
vector<int> listSubsetSums(const vector<int>& values, int maxSum) {
    vector<char> possible = possibleSubsetSums(values, maxSum);
    vector<int> sums;
    for (size_t sum = 0; sum < possible.size(); ++sum) {
        if (possible[sum]) sums.push_back(sum);
    }
    return sums;
}

// Packed variant when the maximum sum is known at compile time.
// bit s is reachable for 0 <= s < N. Each value is used at most once.
// GNU libstdc++ processes O(n * ceil(N / word bits)) words and stores O(N) bits.
template<size_t N>
bitset<N> possibleSubsetSumsBitset(const vector<int>& values) {
    static_assert(N > 0, "the bitset must store sum zero");
    bitset<N> possible;
    possible.set(0);
    for (int value : values) {
        assert(value >= 0);
        if ((size_t)value < N) possible |= possible << value;
    }
    return possible;
}
