// Smallest missing nonnegative integer. Ignore negatives and values > n.
// O(n) time and space. The input is unchanged.
int compute_mex(vector<int> &values) {
    int n = values.size();
    vector<bool> seen(n + 1, false);
 
    for (const auto &x : values)
        if (0 <= x && x <= n)
            seen[x] = true;
 
    int mex = 0;
 
    while (seen[mex])
        mex++;
 
    return mex;
}
