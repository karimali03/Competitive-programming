/**
 * ============================================================================
 * MANHATTAN DISTANCE TRICK (45-Degree Rotation / Chebyshev Transformation)
 * ============================================================================
 * 
 * THE PROBLEM:
 * Evaluating Manhattan distance D = |x1 - x2| + |y1 - y2| across many pairs 
 * is difficult because the X and Y components depend on each other when 
 * maximizing or minimizing.
 * 
 * THE TRICK:
 * Transform every point (x, y) into a new coordinate system (u, v):
 *      u = x + y
 *      v = x - y
 * 
 * In this new system, the Manhattan distance between any two original points 
 * perfectly equals the maximum absolute difference of their new coordinates 
 * (Chebyshev distance):
 *      D = max(|u1 - u2|, |v1 - v2|)
 * 
 * WHY IT WORKS (The Proof):
 * For any real numbers a and b: |a| + |b| = max(|a + b|, |a - b|)
 * If you substitute a = x1 - x2 and b = y1 - y2, expanding the right side 
 * naturally yields |u1 - u2| and |v1 - v2|.
 * 
 * CLASSIC USE-CASE: Maximum Manhattan Distance among N points in O(N).
 * Instead of checking all pairs in O(N^2), you track the minimum and maximum 
 * values of both u and v across all points. The answer is simply the maximum 
 * spread in either the u or v dimension.
 */

// O(N) time, O(1) space. Empty set returns 0; distance must fit in long long.
long long maxManhattanDistance(const vector<pair<long long, long long>>& points) {
    if (points.empty()) return 0;
    using Wide = __int128_t;
    Wide min_u = (Wide)points[0].first + points[0].second, max_u = min_u;
    Wide min_v = (Wide)points[0].first - points[0].second, max_v = min_v;

    for (const auto& [x, y] : points) {
        Wide u = (Wide)x + y, v = (Wide)x - y;
        min_u = min(min_u, u);
        max_u = max(max_u, u);
        min_v = min(min_v, v);
        max_v = max(max_v, v);
    }

    // The maximum Manhattan distance is the largest spread in either axis
    return max(max_u - min_u, max_v - min_v);
}
