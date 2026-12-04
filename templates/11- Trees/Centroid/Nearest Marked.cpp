#include "Centroid Decomposition.cpp"

// QTREE5. All vertices start unmarked. Build after adding all tree edges.
struct CentroidNearestMarked {
    vector<vector<pair<int,long long>>> paths;
    vector<multiset<long long>> distances;
    vector<char> marked;

    explicit CentroidNearestMarked(CentroidDecomposition& tree)
        : paths(tree.build_paths()), distances(tree.n), marked(tree.n) {}

    // O(log² n). Erase one copy because several marks can be equally far away.
    void set_marked(int vertex, bool on) {
        if (marked[vertex] == on) return;
        for (auto [c, d] : paths[vertex]) {
            if (on) distances[c].insert(d);
            else distances[c].erase(distances[c].find(d));
        }
        marked[vertex] = on;
    }

    void toggle(int vertex) {
        set_marked(vertex, !marked[vertex]);
    }

    // O(log n). Returns false on an empty set of marks.
    bool nearest(int vertex, long long& answer) const {
        long long best = LLONG_MAX;
        bool found = false;
        for (auto [c, d] : paths[vertex]) {
            if (distances[c].empty()) continue;
            long long other = *distances[c].begin();
            if (other > LLONG_MAX - d) continue;
            best = min(best, d + other);
            found = true;
        }
        if (!found) return false;
        answer = best;
        return true;
    }
};
