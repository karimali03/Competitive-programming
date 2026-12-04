#ifndef CONTEST_CENTROID_DECOMPOSITION
#define CONTEST_CENTROID_DECOMPOSITION

// Connected 0-based tree. Use nonnegative edge weights and representable distances.
struct CentroidDecomposition {
    struct Edge {
        int to;
        long long weight;
    };
    struct Visit {
        int vertex, parent_index, depth;
        long long distance;
    };

    int n;
    vector<vector<Edge>> graph;
    vector<char> removed;
    vector<int> size, parent, component;

    explicit CentroidDecomposition(int n)
        : n(n), graph(n), removed(n), size(n), parent(n) {
        component.reserve(n);
    }

    void add_edge(int u, int v, long long weight = 1) {
        assert(weight >= 0);
        graph[u].push_back({v, weight});
        graph[v].push_back({u, weight});
    }

    // Root the active component, then walk to its heavy side. Linear in the
    // adjacency scanned, including edges to previously removed centroids.
    int find_centroid(int root) {
        component.clear();
        component.push_back(root);
        parent[root] = -1;
        for (size_t i = 0; i < component.size(); ++i) {
            int u = component[i];
            size[u] = 1;
            for (Edge e : graph[u]) {
                if (removed[e.to] || e.to == parent[u]) continue;
                parent[e.to] = u;
                component.push_back(e.to);
            }
        }
        for (int i = (int)component.size() - 1; i > 0; --i) {
            int u = component[i];
            size[parent[u]] += size[u];
        }

        int u = root, half = size[root] / 2;
        while (true) {
            int next = -1;
            for (Edge e : graph[u]) {
                if (!removed[e.to] && parent[e.to] == u && size[e.to] > half) {
                    next = e.to;
                    break;
                }
            }
            if (next == -1) return u;
            u = next;
        }
    }

    // Walk one active neighbor branch. The parent index refers to an earlier
    // entry, or -1 for the vertex next to the centroid. Bounds are inclusive.
    void collect(int centroid, Edge first, vector<Visit>& branch,
                 int max_depth = INT_MAX, long long max_distance = LLONG_MAX) const {
        branch.clear();
        if (removed[first.to] || max_depth < 1 || first.weight > max_distance) return;
        branch.push_back({first.to, -1, 1, first.weight});
        for (size_t i = 0; i < branch.size(); ++i) {
            Visit cur = branch[i];
            if (cur.depth == max_depth) continue;
            int p = cur.parent_index == -1 ? centroid : branch[cur.parent_index].vertex;
            for (Edge e : graph[cur.vertex]) {
                if (removed[e.to] || e.to == p || e.weight > max_distance - cur.distance) continue;
                branch.push_back({e.to, (int)i, cur.depth + 1, cur.distance + e.weight});
            }
        }
    }

    void decompose(int root, const function<void(int)>& process) {
        int c = find_centroid(root);
        process(c);
        removed[c] = true;
        for (Edge e : graph[c]) {
            if (!removed[e.to]) decompose(e.to, process);
        }
    }

    // process(c) runs while c and its current component are still active.
    // O(n log n) before callback work. Component walks are iterative.
    void build(const function<void(int)>& process) {
        fill(removed.begin(), removed.end(), false);
        if (n > 0) decompose(0, process);
    }

    // Lists {centroid ancestor, distance} for every vertex, including itself.
    // O(n log n) time and space, with no LCA calls during queries.
    vector<vector<pair<int,long long>>> build_paths() {
        vector<vector<pair<int,long long>>> paths(n);
        vector<Visit> branch;
        build([&](int c) {
            paths[c].push_back({c, 0});
            for (Edge e : graph[c]) {
                collect(c, e, branch);
                for (Visit v : branch) paths[v.vertex].push_back({c, v.distance});
            }
        });
        return paths;
    }
};

#endif
