#include "Centroid Paths.cpp"

// QTREE5. Call build_centroid_paths() and init_nearest_marked() before queries.
bool marked[CENTROID_MAXN];
multiset<long long> marked_distances[CENTROID_MAXN];

void init_nearest_marked() {
    fill(marked, marked + centroid_n, false);
    for (int u = 0; u < centroid_n; ++u) marked_distances[u].clear();
}

// O(log² n). Erase one copy because several marks can be equally far away.
void set_marked(int vertex, bool on) {
    if (marked[vertex] == on) return;
    for (auto [c, d] : centroid_paths[vertex]) {
        if (on) marked_distances[c].insert(d);
        else marked_distances[c].erase(marked_distances[c].find(d));
    }
    marked[vertex] = on;
}

void toggle_marked(int vertex) {
    set_marked(vertex, !marked[vertex]);
}

// O(log n). Returns false on an empty set of marks.
bool nearest_marked(int vertex, long long& answer) {
    long long best = LLONG_MAX;
    bool found = false;
    for (auto [c, d] : centroid_paths[vertex]) {
        if (marked_distances[c].empty()) continue;
        long long other = *marked_distances[c].begin();
        if (other > LLONG_MAX - d) continue;
        best = min(best, d + other);
        found = true;
    }
    if (!found) return false;
    answer = best;
    return true;
}
