// Compress a set of 0-based vertices to the marked vertices and their LCAs.
// in[u] and out[u] are the half-open subtree endpoints under the same root as lca.
// Returns DFS-ordered original vertex IDs and parent -> child arcs in original IDs.
// Each arc can stand for several original edges. Duplicates and an empty set are OK.
// O(k log k + k * LCA) time and O(k) space for k input marks.
pair<vector<int>,vector<pair<int,int>>> virtual_tree(vector<int> marked,
        const vector<int> &in, const vector<int> &out,
        const function<int(int, int)> &lca){
    if(marked.empty()) return {};
    auto dfs_order = [&](int u,int v){ return in[u] < in[v]; };
    sort(marked.begin(),marked.end(),dfs_order);
    marked.erase(unique(marked.begin(),marked.end()),marked.end());
    int k = marked.size();
    for(int i = 1; i < k; i++) marked.push_back(lca(marked[i-1],marked[i]));
    sort(marked.begin(),marked.end(),dfs_order);
    marked.erase(unique(marked.begin(),marked.end()),marked.end());

    vector<pair<int,int>> edges;
    vector<int> st;
    for(int v : marked){
        while(!st.empty() && in[v] >= out[st.back()]) st.pop_back();
        if(!st.empty()) edges.push_back({st.back(),v});
        st.push_back(v);
    }
    return {marked,edges};
}
