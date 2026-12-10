const int N = 300005;
vector<int> adj[N];
int tin[N], low[N], timer;
int comp[N], comp_cnt;
stack<int> st;
bool on_stack[N];

void init(int n) {
    for (int i = 0; i < n; i++) {
        adj[i].clear();
        tin[i] = low[i] = -1;
        comp[i] = -1;
        on_stack[i] = false;
    }
    while (!st.empty()) st.pop();
    timer = comp_cnt = 0;
}

void dfs(int v) {
    tin[v] = low[v] = timer++;
    st.push(v);
    on_stack[v] = true;

    for (int u : adj[v]) {
        if (tin[u] == -1) {
            dfs(u);
            low[v] = min(low[v], low[u]);
        } else if (on_stack[u]) {
            low[v] = min(low[v], tin[u]);
        }
    }
    // tarjain assign SCC number in reverse topo sort   if C1 -> C2  them ID1 > ID2
    if (low[v] == tin[v]) {
        while (true) {
            int u = st.top(); st.pop();
            comp[u] = comp_cnt;
            on_stack[u] = false;
            if (u == v) break;
        }
        comp_cnt++;
    }
}

void scc(int n) {
    for (int i = 0; i < n; i++) if (tin[i] == -1) dfs(i);
}

// After computing all SCCs, return the deduplicated condensation DAG.
// IDs are sink-first: an edge a -> b always has a > b. O(V+E) time and space.
vector<vector<int>> condensation(int n) {
    vector<vector<int>> members(comp_cnt), dag(comp_cnt);
    vector<int> last(comp_cnt, -1);
    for (int u = 0; u < n; ++u) members[comp[u]].push_back(u);
    for (int c = 0; c < comp_cnt; ++c) {
        for (int u : members[c]) {
            for (int v : adj[u]) {
                int d = comp[v];
                if (d == c || last[d] == c) continue;
                last[d] = c;
                dag[c].push_back(d);
            }
        }
    }
    return dag;
}

// example
scc(n);
auto dag = condensation(n);
vector<long long> w(comp_cnt), best(comp_cnt);
for (int v = 0; v < n; v++) w[comp[v]] += val[v];   // a whole SCC can be collected

for (int c = 0; c < comp_cnt; c++) {                 // sinks first
    best[c] = 0;
    for (int d : dag[c]) best[c] = max(best[c], best[d]);
    best[c] += w[c];
}
// answer = max over best[c]