#include "Centroid Decomposition.cpp"

// CF Gym 100633D. Paint a weighted-distance ball and query the latest color.
struct CentroidRadiusPaint {
    struct Paint {
        long long remaining;
        int color;
        long long time;
    };

    vector<vector<pair<int,long long>>> paths;
    vector<vector<Paint>> paints;
    int initial_color;
    long long time = 0;

    explicit CentroidRadiusPaint(CentroidDecomposition& tree, int initial_color = 0)
        : paths(tree.build_paths()), paints(tree.n), initial_color(initial_color) {}

    // Amortized O(log n). A newer radius dominates older radii it contains.
    void paint(int vertex, long long radius, int color) {
        ++time;
        for (auto [c, d] : paths[vertex]) {
            if (d > radius) continue;
            long long remaining = radius - d;
            auto& history = paints[c];
            while (!history.empty() && history.back().remaining <= remaining)
                history.pop_back();
            history.push_back({remaining, color, time});
        }
    }

    // O(log n log(q+2)) after q paints. Each history decreases by radius.
    int color_at(int vertex) const {
        int color = initial_color;
        long long latest = 0;
        for (auto [c, d] : paths[vertex]) {
            const auto& history = paints[c];
            int lo = 0, hi = history.size();
            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;
                if (history[mid].remaining >= d) lo = mid + 1;
                else hi = mid;
            }
            if (lo > 0 && history[lo - 1].time > latest) {
                latest = history[lo - 1].time;
                color = history[lo - 1].color;
            }
        }
        return color;
    }
};
