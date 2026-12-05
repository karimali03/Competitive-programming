// For an adjacency matrix G, (G^k)[i][j] counts walks of exactly k edges.
// Count parallel edges in G; G^0 is the identity and represents empty walks.
// For minimum cost in exactly k edges, use min over A[i][p]+B[p][j], with
// infinity for missing entries and 0 on the identity diagonal. Skip infinity sums.

// sequence and permutation share 0-based indices. output[i]=sequence[permutation[i]].
// Applying one step costs O(n) time and space.
vector<int> applyPermutation(vector<int> sequence, vector<int> permutation) {
    vector<int> newSequence(sequence.size());
    for(int i = 0; i < sequence.size(); i++) {
        newSequence[i] = sequence[permutation[i]];
    }
    return newSequence;
}

// Binary powering: O(n log(k+1)) time, O(n) space, k >= 0.
vector<int> permute(vector<int> sequence, vector<int> permutation, long long k) {
    while (k > 0) {
        if (k & 1) {
            sequence = applyPermutation(sequence, permutation);
        }
        permutation = applyPermutation(permutation, permutation);
        k >>= 1;
    }
    return sequence;
}


// O(n) time and O(n) space. Requires a true permutation and k >= 0.
vector<int> permute_cycles(const vector<int>& sequence, const vector<int>& permutation, long long k) {
    int n = sequence.size();
    vector<bool> seen(n);
    vector<int> result(n);
    for (int start = 0; start < n; ++start) {
        if (seen[start]) continue;
        vector<int> cycle;
        for (int x = start; !seen[x]; x = permutation[x]) {
            seen[x] = true;
            cycle.push_back(x);
        }
        int length = cycle.size(), shift = k % length;
        for (int i = 0; i < length; ++i)
            result[cycle[i]] = sequence[cycle[(i + shift) % length]];
    }
    return result;
}
