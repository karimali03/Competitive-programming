#include "Centroid Paths.cpp"

// CF Gym 100633D. Call build_centroid_paths() and init_radius_paint() first.
vector<long long> paint_radius[CENTROID_MAXN], paint_time[CENTROID_MAXN];
vector<int> paint_color[CENTROID_MAXN];
int initial_paint_color;
long long paint_clock;

void init_radius_paint(int initial_color = 0) {
    initial_paint_color = initial_color;
    paint_clock = 0;
    for (int u = 0; u < centroid_n; ++u) {
        paint_radius[u].clear();
        paint_time[u].clear();
        paint_color[u].clear();
    }
}

// Amortized O(log n). A newer radius dominates older radii it contains.
void paint_ball(int vertex, long long radius, int color) {
    ++paint_clock;
    for (auto [c, d] : centroid_paths[vertex]) {
        if (d > radius) continue;
        long long remaining = radius - d;
        while (!paint_radius[c].empty() && paint_radius[c].back() <= remaining) {
            paint_radius[c].pop_back();
            paint_time[c].pop_back();
            paint_color[c].pop_back();
        }
        paint_radius[c].push_back(remaining);
        paint_time[c].push_back(paint_clock);
        paint_color[c].push_back(color);
    }
}

// O(log n log(q+2)) after q paints. Each history decreases by radius.
int color_at(int vertex) {
    int color = initial_paint_color;
    long long latest = 0;
    for (auto [c, d] : centroid_paths[vertex]) {
        const auto& radii = paint_radius[c];
        int lo = 0, hi = radii.size();
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (radii[mid] >= d) lo = mid + 1;
            else hi = mid;
        }
        if (lo > 0 && paint_time[c][lo - 1] > latest) {
            latest = paint_time[c][lo - 1];
            color = paint_color[c][lo - 1];
        }
    }
    return color;
}
