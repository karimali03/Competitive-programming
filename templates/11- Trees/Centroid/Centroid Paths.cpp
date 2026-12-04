#ifndef CONTEST_CENTROID_PATHS
#define CONTEST_CENTROID_PATHS

#include "Centroid Decomposition.cpp"

vector<pair<int, long long>> centroid_paths[CENTROID_MAXN];

void save_centroid_paths(int c) {
    centroid_paths[c].push_back({c, 0});
    for (auto [v, w] : centroid_adj[c]) {
        collect_branch(c, v, w);
        for (int i = 0; i < branch_size; ++i)
            centroid_paths[branch_vertex[i]].push_back({c, branch_distance[i]});
    }
}

// Lists {centroid ancestor, distance} for every vertex, including itself.
// O(n log n) time and space. Build after adding all edges.
void build_centroid_paths() {
    for (int u = 0; u < centroid_n; ++u) centroid_paths[u].clear();
    build_centroid(save_centroid_paths);
}

#endif
