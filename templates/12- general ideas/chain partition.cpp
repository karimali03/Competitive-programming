// Partition a sequence into the fewest increasing subsequences.
// strict=false permits equal consecutive values within a subsequence.
// Returns 0-based indices, in input order within each subsequence.
// O(n log(n+1)) time and O(n) space including the witness.
vector<vector<int>> chain_partition(const vector<int> &a, bool strict = true) {
    vector<vector<int>> chains;
    map<int, vector<int>> tails;
    for (int i = 0; i < (int)a.size(); i++) {
        auto it = strict ? tails.lower_bound(a[i]) : tails.upper_bound(a[i]);
        int id;
        if (it == tails.begin()) {
            id = chains.size();
            chains.emplace_back();
        } else {
            --it;
            id = it->second.back();
            it->second.pop_back();
            if (it->second.empty()) tails.erase(it);
        }
        chains[id].push_back(i);
        tails[a[i]].push_back(id);
    }
    return chains;
}
