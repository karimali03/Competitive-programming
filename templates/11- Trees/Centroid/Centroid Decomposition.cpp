#ifndef CONTEST_CENTROID_DECOMPOSITION
#define CONTEST_CENTROID_DECOMPOSITION

// Connected 0-based tree with nonnegative weights. Distances fit long long.
const int CENTROID_MAXN = 200'005;
int centroid_n;
vector<pair<int, long long>> centroid_adj[CENTROID_MAXN];
bool removed[CENTROID_MAXN];
int subtree_size[CENTROID_MAXN], centroid_parent[CENTROID_MAXN];
int component[CENTROID_MAXN], component_size;

int branch_size;
int branch_vertex[CENTROID_MAXN], branch_parent[CENTROID_MAXN];
int branch_depth[CENTROID_MAXN];
long long branch_distance[CENTROID_MAXN];

void init_centroid(int n) {
    assert(0 <= n && n <= CENTROID_MAXN);
    for (int u = 0; u < centroid_n; ++u) centroid_adj[u].clear();
    centroid_n = n;
    fill(removed, removed + n, false);
}

void add_centroid_edge(int u, int v, long long weight = 1) {
    assert(weight >= 0);
    centroid_adj[u].push_back({v, weight});
    centroid_adj[v].push_back({u, weight});
}

// Root the active component, then walk toward a side larger than half.
int find_centroid(int root) {
    component_size = 1;
    component[0] = root;
    centroid_parent[root] = -1;
    for (int i = 0; i < component_size; ++i) {
        int u = component[i];
        subtree_size[u] = 1;
        for (auto [v, w] : centroid_adj[u]) {
            if (removed[v] || v == centroid_parent[u]) continue;
            centroid_parent[v] = u;
            component[component_size++] = v;
        }
    }
    for (int i = component_size - 1; i > 0; --i) {
        int u = component[i];
        subtree_size[centroid_parent[u]] += subtree_size[u];
    }

    int u = root;
    while (true) {
        int next = -1;
        for (auto [v, w] : centroid_adj[u]) {
            if (!removed[v] && centroid_parent[v] == u &&
                subtree_size[v] > component_size / 2) {
                next = v;
                break;
            }
        }
        if (next == -1) return u;
        u = next;
    }
}

// Fill one branch in parent-before-child order. branch_parent stores indices.
// Bounds are inclusive. Calling again overwrites the previous branch.
void collect_branch(int c, int v, long long weight, int max_depth = CENTROID_MAXN,
                    long long max_distance = LLONG_MAX) {
    branch_size = 0;
    if (removed[v] || max_depth < 1 || weight > max_distance) return;
    branch_vertex[0] = v;
    branch_parent[0] = -1;
    branch_depth[0] = 1;
    branch_distance[0] = weight;
    branch_size = 1;
    for (int i = 0; i < branch_size; ++i) {
        if (branch_depth[i] == max_depth) continue;
        int p = branch_parent[i] == -1 ? c : branch_vertex[branch_parent[i]];
        for (auto [to, w] : centroid_adj[branch_vertex[i]]) {
            if (removed[to] || to == p || w > max_distance - branch_distance[i]) continue;
            int j = branch_size++;
            branch_vertex[j] = to;
            branch_parent[j] = i;
            branch_depth[j] = branch_depth[i] + 1;
            branch_distance[j] = branch_distance[i] + w;
        }
    }
}

void decompose_centroid(int root, void (*process)(int)) {
    int c = find_centroid(root);
    process(c);
    removed[c] = true;
    for (auto [v, w] : centroid_adj[c]) {
        if (!removed[v]) decompose_centroid(v, process);
    }
}

// O(n log n) before process() work. process(c) sees the active component.
// Only the decomposition recurses, so recursion depth is O(log n).
void build_centroid(void (*process)(int)) {
    if (centroid_n == 0) return;
    fill(removed, removed + centroid_n, false);
    decompose_centroid(0, process);
}

#endif
