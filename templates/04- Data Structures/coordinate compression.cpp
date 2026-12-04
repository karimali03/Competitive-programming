struct compress {
    vector<int> org;
    map<int,int>mp;
    int sz;
    compress(vector<int> v){
        sort(all(v));
        v.erase(unique(all(v)), v.end());
        for(int i = 0 ;i < (int)v.size() ; i++) mp[v[i]] = i;
        org.assign(v.begin(), v.end());
        sz = org.size();
    }
    // Exact index, or -1 if val was absent at construction.
    int idx(int val) const {
        auto it = mp.find(val);
        return it == mp.end() ? -1 : it->second;
    }

    // Count of compressed coordinates strictly below or at most val.
    int lower_idx(int val) const {
        return lower_bound(all(org), val) - org.begin();
    }

    int upper_idx(int val) const {
        return upper_bound(all(org), val) - org.begin();
    }

    int val(int idx) const {
        return org[idx];
    }
};
