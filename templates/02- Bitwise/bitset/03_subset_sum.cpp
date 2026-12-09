// 03_subset_sum.cpp — subset sum / knapsack feasibility with std::bitset
//
// Bit s of the result is 1 iff sum s can be formed.
//
//  Function                    | Time                    | Memory     | Use when
//  ----------------------------+-------------------------+------------+------------------------------
//  subsetSum01                 | O(n * S/64)             | S/8 bytes  | each item at most once
//  subsetSumBounded            | O(S/64 * sum log c_i)   | S/8 bytes  | item i up to c_i times
//  groupValues + Bounded       | O(S * sqrt(S) / 64)     | S/8 bytes  | sum of ALL items = S
//  subsetSumUnbounded          | O(k * S/64 * log S)     | S/8 bytes  | coins, unlimited copies
//
// Compare: plain vector<char> DP is O(n * S) — the bitset is ~64x faster.
// Runtime-size versions: see 02_runtime_size.cpp.

#include <bits/stdc++.h>
using namespace std;

const int MAXS = 200000;  // max sum; set to suit the problem

// 0/1 subset sum.
bitset<MAXS + 1> subsetSum01(const vector<int>& values) {
    bitset<MAXS + 1> b;
    b.set(0);
    for (int v : values) {
        assert(v >= 0);
        if (v <= MAXS) b |= b << v;
    }
    return b;
}

// If the sum of all items is S, there are at most ~sqrt(2S) distinct values.
// Group equal items, then call subsetSumBounded: O(S * sqrt(S) / 64).
void groupValues(const vector<int>& items, vector<int>& values, vector<int>& counts) {
    map<int, int> freq;
    for (int x : items) ++freq[x];
    values.clear();
    counts.clear();
    for (auto [v, c] : freq) {
        values.push_back(v);
        counts.push_back(c);
    }
}

// Bounded: values[i] may be used up to counts[i] times.
// Binary splitting: c copies of v -> pieces 1, 2, 4, ..., rest (times v), then 0/1.
bitset<MAXS + 1> subsetSumBounded(const vector<int>& values, const vector<int>& counts) {
    assert(values.size() == counts.size());
    bitset<MAXS + 1> b;
    b.set(0);
    for (size_t i = 0; i < values.size(); ++i) {
        long long v = values[i];
        int c = counts[i];
        assert(v >= 0 && c >= 0);
        for (int piece = 1; c > 0; piece *= 2) {
            int take = min(piece, c);
            c -= take;
            long long shift = v * take;
            if (shift <= MAXS) b |= b << shift;
        }
    }
    return b;
}


// Unbounded: each coin any number of times.
// Shifting by v, 2v, 4v, ... reaches every multiple 0..(2^k - 1)*v in log(S/v) steps.
bitset<MAXS + 1> subsetSumUnbounded(const vector<int>& coins) {
    bitset<MAXS + 1> b;
    b.set(0);
    for (int v : coins) {
        assert(v >= 0);
        if (v == 0) continue;
        for (long long step = v; step <= MAXS; step *= 2) b |= b << step;
    }
    return b;
}

int main() {
    // 0/1 against a plain DP
    mt19937 rng(12345);
    vector<int> vals;
    for (int i = 0; i < 40; ++i) vals.push_back(rng() % 500);
    int maxSum = 5000;
    vector<char> dp(maxSum + 1, 0);
    dp[0] = 1;
    for (int v : vals)
        for (int s = maxSum; s >= v; --s) dp[s] = dp[s] || dp[s - v];
    auto b1 = subsetSum01(vals);
    for (int s = 0; s <= maxSum; ++s) assert(b1[s] == (bool)dp[s]);

    // Bounded against expanding every copy
    vector<int> values = {3, 7, 10}, counts = {5, 2, 3}, expanded;
    for (size_t i = 0; i < values.size(); ++i)
        for (int c = 0; c < counts[i]; ++c) expanded.push_back(values[i]);
    auto ref = subsetSum01(expanded);
    assert(subsetSumBounded(values, counts) == ref);
    vector<int> gv, gc;
    groupValues(expanded, gv, gc);
    assert(subsetSumBounded(gv, gc) == ref);

    // Unbounded coins {6, 10, 15}: 29 is the largest unreachable sum
    auto u = subsetSumUnbounded({6, 10, 15});
    assert(u[0] && !u[1] && !u[29] && u[30] && u[31] && u[1000]);

    cout << "03_subset_sum: all tests passed.\n";
}
