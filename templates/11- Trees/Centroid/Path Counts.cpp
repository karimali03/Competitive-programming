#include "Centroid Decomposition.cpp"

// Count unordered pairs of distinct vertices. Counts use long long.
struct CentroidPathCounts {
    CentroidDecomposition& tree;

    explicit CentroidPathCounts(CentroidDecomposition& tree) : tree(tree) {}

    // CSES 2080. Count paths with exactly k edges. O(n log n) time, O(n) space.
    long long count_exact(int k) {
        if (k <= 0 || k >= tree.n) return 0;
        vector<int> freq(k + 1);
        vector<CentroidDecomposition::Visit> branch;
        long long answer = 0;
        tree.build([&](int c) {
            int deepest = 0;
            freq[0] = 1;
            for (auto e : tree.graph[c]) {
                tree.collect(c, e, branch, k);
                for (auto v : branch) answer += freq[k - v.depth];
                for (auto v : branch) {
                    ++freq[v.depth];
                    deepest = max(deepest, v.depth);
                }
            }
            fill(freq.begin(), freq.begin() + deepest + 1, 0);
        });
        return answer;
    }

    // Count pairs of entries whose depth sum is in [lo, hi].
    static long long pairs_by_depth(const vector<int>& depths, int lo, int hi) {
        if (depths.size() < 2) return 0;
        int deepest = *max_element(depths.begin(), depths.end());
        vector<int> freq(deepest + 1), prefix(deepest + 2);
        for (int d : depths) ++freq[d];
        for (int d = 0; d <= deepest; ++d) prefix[d + 1] = prefix[d] + freq[d];

        long long pairs = 0;
        for (int d = 0; d <= deepest; ++d) {
            int left = lo > d ? lo - d : 0, right = min(deepest, hi - d);
            if (left > right) continue;
            pairs += 1LL * freq[d] * (prefix[right + 1] - prefix[left]);
            if (left <= d && d <= right) pairs -= freq[d];
        }
        return pairs / 2;
    }

    // CSES 2081. Count paths with lo..hi edges. O(n log n) time, O(n) space.
    long long count_range(int lo, int hi) {
        if (lo < 1) lo = 1;
        hi = min(hi, tree.n - 1);
        if (lo > hi) return 0;
        vector<int> all_depths, depths;
        vector<CentroidDecomposition::Visit> branch;
        long long answer = 0;
        tree.build([&](int c) {
            all_depths.assign(1, 0);
            for (auto e : tree.graph[c]) {
                tree.collect(c, e, branch, hi);
                depths.clear();
                for (auto v : branch) depths.push_back(v.depth);
                answer -= pairs_by_depth(depths, lo, hi);
                all_depths.insert(all_depths.end(), depths.begin(), depths.end());
            }
            answer += pairs_by_depth(all_depths, lo, hi);
        });
        return answer;
    }

    // Each point is {weight, depth}, already within both bounds.
    // Sweep weight and keep eligible partner depths in a Fenwick tree.
    static long long pairs_with_limits(vector<pair<long long,int>>& points,
                                      int max_edges, long long max_weight) {
        if (points.size() < 2) return 0;
        sort(points.begin(), points.end());
        int deepest = 0;
        for (auto p : points) deepest = max(deepest, p.second);
        vector<int> bit(deepest + 2);

        size_t inserted = 0;
        long long pairs = 0;
        for (auto it = points.rbegin(); it != points.rend(); ++it) {
            auto [weight, depth] = *it;
            long long remaining_weight = max_weight - weight;
            while (inserted < points.size() && points[inserted].first <= remaining_weight) {
                for (int i = points[inserted].second + 1; i < (int)bit.size(); i += i & -i)
                    ++bit[i];
                ++inserted;
            }
            int remaining_edges = max_edges - depth;
            for (int i = min(deepest, remaining_edges) + 1; i > 0; i -= i & -i)
                pairs += bit[i];
            if (depth <= remaining_edges && weight <= remaining_weight) --pairs;
        }
        return pairs / 2;
    }

    // CF 293E. Count paths satisfying both caps. O(n log² n) time, O(n) space.
    long long count_close(int max_edges, long long max_weight) {
        max_edges = min(max_edges, tree.n - 1);
        if (max_edges <= 0 || max_weight < 0) return 0;
        vector<pair<long long,int>> all_points, points;
        vector<CentroidDecomposition::Visit> branch;
        long long answer = 0;
        tree.build([&](int c) {
            all_points.assign(1, {0, 0});
            for (auto e : tree.graph[c]) {
                tree.collect(c, e, branch, max_edges, max_weight);
                points.clear();
                for (auto v : branch) points.push_back({v.distance, v.depth});
                answer -= pairs_with_limits(points, max_edges, max_weight);
                all_points.insert(all_points.end(), points.begin(), points.end());
            }
            answer += pairs_with_limits(all_points, max_edges, max_weight);
        });
        return answer;
    }
};
