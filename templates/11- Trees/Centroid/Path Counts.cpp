#include "Centroid Decomposition.cpp"

// Count unordered pairs of distinct vertices. Counts use long long.
int path_lo, path_hi;
long long path_weight_limit, path_count;
int depth_freq[CENTROID_MAXN];

void process_exact_paths(int c) {
    int deepest = 0;
    depth_freq[0] = 1;
    for (auto [v, w] : centroid_adj[c]) {
        collect_branch(c, v, w, path_hi);
        for (int i = 0; i < branch_size; ++i)
            path_count += depth_freq[path_hi - branch_depth[i]];
        for (int i = 0; i < branch_size; ++i) {
            ++depth_freq[branch_depth[i]];
            deepest = max(deepest, branch_depth[i]);
        }
    }
    fill(depth_freq, depth_freq + deepest + 1, 0);
}

// CSES 2080. Count paths with exactly k edges. O(n log n) time, O(n) working space.
long long count_exact(int k) {
    if (k <= 0 || k >= centroid_n) return 0;
    path_hi = k;
    path_count = 0;
    build_centroid(process_exact_paths);
    return path_count;
}

// Count pairs of entries whose depth sum is in [lo, hi].
long long pairs_by_depth(const vector<int>& depths, int lo, int hi) {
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


void process_range_paths(int c) {
    vector<int> all_depths{0}, depths;
    for (auto [v, w] : centroid_adj[c]) {
        collect_branch(c, v, w, path_hi);
        depths.assign(branch_depth, branch_depth + branch_size);
        path_count -= pairs_by_depth(depths, path_lo, path_hi);
        all_depths.insert(all_depths.end(), depths.begin(), depths.end());
    }
    path_count += pairs_by_depth(all_depths, path_lo, path_hi);
}

// CSES 2081. Count paths with lo..hi edges. O(n log n) time, O(n) working space.
long long count_range(int lo, int hi) {
    path_lo = lo < 1 ? 1 : lo;
    path_hi = min(hi, centroid_n - 1);
    if (path_lo > path_hi) return 0;
    path_count = 0;
    build_centroid(process_range_paths);
    return path_count;
}

// Each point is {weight, depth}, already within both bounds.
// Sweep weight and keep eligible partner depths in a Fenwick tree.
long long pairs_with_limits(vector<pair<long long,int>>& points,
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


void process_close_paths(int c) {
    vector<pair<long long, int>> all_points{{0, 0}}, points;
    for (auto [v, w] : centroid_adj[c]) {
        collect_branch(c, v, w, path_hi, path_weight_limit);
        points.clear();
        points.reserve(branch_size);
        for (int i = 0; i < branch_size; ++i)
            points.push_back({branch_distance[i], branch_depth[i]});
        path_count -= pairs_with_limits(points, path_hi, path_weight_limit);
        all_points.insert(all_points.end(), points.begin(), points.end());
    }
    path_count += pairs_with_limits(all_points, path_hi, path_weight_limit);
}

// CF 293E. Count paths satisfying both caps. O(n log² n) time, O(n) working space.
long long count_close(int max_edges, long long max_weight) {
    path_hi = min(max_edges, centroid_n - 1);
    if (path_hi <= 0 || max_weight < 0) return 0;
    path_weight_limit = max_weight;
    path_count = 0;
    build_centroid(process_close_paths);
    return path_count;
}
