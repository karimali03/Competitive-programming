#include "Centroid Decomposition.cpp"

// CF 914E. Count paths through each vertex whose labels can be rearranged
// into a palindrome. Include singleton paths. Labels are in 'a'..'t'.
const int PAL_ALPHABET = 20;
int label_bit[CENTROID_MAXN], mask_freq[1 << PAL_ALPHABET];
int pal_vertex[CENTROID_MAXN], pal_parent[CENTROID_MAXN], pal_mask[CENTROID_MAXN];
int pal_branch_end[CENTROID_MAXN];
long long pal_hits[CENTROID_MAXN], pal_answer[CENTROID_MAXN];

void process_palindrome_paths(int c) {
    int nodes = 0, branches = 0;
    pal_branch_end[0] = 0;
    ++mask_freq[0];
    for (auto [v, w] : centroid_adj[c]) {
        collect_branch(c, v, w);
        if (branch_size == 0) continue;
        int offset = nodes;
        for (int i = 0; i < branch_size; ++i) {
            int j = nodes++;
            int p = branch_parent[i] == -1 ? -1 : offset + branch_parent[i];
            pal_vertex[j] = branch_vertex[i];
            pal_parent[j] = p;
            pal_mask[j] = label_bit[pal_vertex[j]] ^ (p == -1 ? 0 : pal_mask[p]);
            pal_hits[j] = 0;
            ++mask_freq[pal_mask[j]];
        }
        pal_branch_end[++branches] = nodes;
    }

    long long endpoint_hits = 0, center_paths = 0;
    for (int j = 1; j <= branches; ++j) {
        int l = pal_branch_end[j - 1], r = pal_branch_end[j];
        for (int i = l; i < r; ++i) --mask_freq[pal_mask[i]];
        for (int i = r - 1; i >= l; --i) {
            int target = pal_mask[i] ^ label_bit[c];
            long long hits = mask_freq[target];
            for (int bit = 0; bit < PAL_ALPHABET; ++bit)
                hits += mask_freq[target ^ (1 << bit)];
            center_paths += (target & (target - 1)) == 0;
            endpoint_hits += hits;
            pal_hits[i] += hits;
            pal_answer[pal_vertex[i]] += pal_hits[i];
            if (pal_parent[i] != -1) pal_hits[pal_parent[i]] += pal_hits[i];
        }
        for (int i = l; i < r; ++i) ++mask_freq[pal_mask[i]];
    }

    // Cross-branch paths appear twice. Center-ended paths appear once.
    pal_answer[c] += (endpoint_hits + center_paths) / 2 + 1;
    for (int i = 0; i < nodes; ++i) --mask_freq[pal_mask[i]];
    --mask_freq[0];
}

// O(20 n log n) work and O(CENTROID_MAXN + 2^20) space.
vector<long long> count_through(const string& labels) {
    assert(labels.size() == (size_t)centroid_n);
    for (int u = 0; u < centroid_n; ++u) {
        assert('a' <= labels[u] && labels[u] < 'a' + PAL_ALPHABET);
        label_bit[u] = 1 << (labels[u] - 'a');
        pal_answer[u] = 0;
    }
    build_centroid(process_palindrome_paths);
    return vector<long long>(pal_answer, pal_answer + centroid_n);
}
