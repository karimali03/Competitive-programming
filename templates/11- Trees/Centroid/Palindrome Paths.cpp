#include "Centroid Decomposition.cpp"

// CF 914E. Count paths through each vertex whose labels can be rearranged
// into a palindrome. Include singleton paths. Labels are in 'a'..'t'.
struct CentroidPalindromePaths {
    struct MaskVisit {
        int vertex, parent_index, mask;
        long long contribution;
    };

    CentroidDecomposition& tree;
    static const int ALPHABET = 20;

    explicit CentroidPalindromePaths(CentroidDecomposition& tree) : tree(tree) {}

    // O(20 n log n + 2^20) time and O(n + 2^20) space.
    vector<long long> count_through(const string& labels) {
        assert(labels.size() == (size_t)tree.n);
        vector<int> label_bit(tree.n);
        for (int u = 0; u < tree.n; ++u) {
            assert('a' <= labels[u] && labels[u] < 'a' + ALPHABET);
            label_bit[u] = 1 << (labels[u] - 'a');
        }

        vector<long long> answer(tree.n);
        vector<int> freq(1 << ALPHABET);
        vector<MaskVisit> nodes;
        vector<int> ends;
        vector<CentroidDecomposition::Visit> branch;

        tree.build([&](int c) {
            nodes.clear();
            ends.assign(1, 0);
            ++freq[0];
            for (auto e : tree.graph[c]) {
                tree.collect(c, e, branch);
                if (branch.empty()) continue;
                int offset = nodes.size();
                for (auto v : branch) {
                    int p = v.parent_index == -1 ? -1 : offset + v.parent_index;
                    int mask = label_bit[v.vertex] ^ (p == -1 ? 0 : nodes[p].mask);
                    nodes.push_back({v.vertex, p, mask, 0});
                    ++freq[mask];
                }
                ends.push_back(nodes.size());
            }

            long long endpoint_hits = 0, center_paths = 0;
            for (int j = 1; j < (int)ends.size(); ++j) {
                int l = ends[j - 1], r = ends[j];
                for (int i = l; i < r; ++i) --freq[nodes[i].mask];
                for (int i = r - 1; i >= l; --i) {
                    auto& v = nodes[i];
                    int target = v.mask ^ label_bit[c];
                    long long hits = freq[target];
                    for (int bit = 0; bit < ALPHABET; ++bit)
                        hits += freq[target ^ (1 << bit)];
                    center_paths += (target & (target - 1)) == 0;
                    endpoint_hits += hits;
                    v.contribution += hits;
                    answer[v.vertex] += v.contribution;
                    if (v.parent_index != -1)
                        nodes[v.parent_index].contribution += v.contribution;
                }
                for (int i = l; i < r; ++i) ++freq[nodes[i].mask];
            }

            // Cross-branch pairs hit two endpoints. Add the center-ended
            // paths once more before halving, then add the singleton.
            answer[c] += (endpoint_hits + center_paths) / 2 + 1;
            for (auto v : nodes) --freq[v.mask];
            --freq[0];
        });
        return answer;
    }
};
