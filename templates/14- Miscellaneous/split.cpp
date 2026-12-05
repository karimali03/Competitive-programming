// Distribute indices cyclically into max(2,k) groups, preserving order inside
// each group. O(n + max(2,k)) time and output space. Groups may be empty.
vii split(const vi &v, int k) {
    int n = v.size();
    k = max<int>(2, k);
    vii g(k);
    for (int i = 0; i < n; i++)
        g[i % k].push_back(v[i]);
    return g;
}

