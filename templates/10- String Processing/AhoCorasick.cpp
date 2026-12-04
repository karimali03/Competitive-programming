// Lowercase patterns and text. Build once after inserts, then query many texts.
// Duplicate patterns use different IDs. Empty patterns match every boundary.
struct AhoCorasick {
    static const int ALPHABET_SIZE = 26;
    static const int BASE = 'a';
    struct Node {
        int next[ALPHABET_SIZE]{};
        int fail = 0, exit_link = 0, cnt = 0;
        vector<int> ids;
    };

    vector<Node> trie{1};
    vector<int> bfs_order;
    bool built = false;

    // O(|s|), id must index the caller's pattern arrays.
    void insert(const string &s, int id) {
        assert(!built && id >= 0);
        int u = 0;
        for (char c : s) {
            int k = c - BASE;
            assert(0 <= k && k < ALPHABET_SIZE);
            if (trie[u].next[k] == 0) {
                trie[u].next[k] = trie.size();
                trie.emplace_back();
            }
            u = trie[u].next[k];
        }
        trie[u].ids.push_back(id);
        ++trie[u].cnt;
    }

    // O(26 * nodes) time and storage, including the completed DFA.
    void build() {
        if (built) return;
        built = true;
        bfs_order = {0};
        for (int v : trie[0].next) if (v) bfs_order.push_back(v);
        for (size_t i = 1; i < bfs_order.size(); ++i) {
            int u = bfs_order[i];
            int p = trie[u].fail;
            trie[u].exit_link = trie[p].ids.empty() ? trie[p].exit_link : p;
            trie[u].cnt += trie[p].cnt;
            for (int c = 0; c < ALPHABET_SIZE; ++c) {
                int v = trie[u].next[c];
                int fallback = trie[p].next[c];
                if (v) {
                    trie[v].fail = fallback;
                    bfs_order.push_back(v);
                } else {
                    trie[u].next[c] = fallback;
                }
            }
        }
    }

    // Total matches across all inserted patterns, counted with overlaps. O(|text|).
    long long search(const string &text) const {
        assert(built);
        int u = 0;
        long long total = trie[0].cnt;
        for (char c : text) {
            u = trie[u].next[c - BASE];
            total += trie[u].cnt;
        }
        return total;
    }

    // Counts indexed by pattern ID via reverse fail-link propagation.
    // O(|text| + nodes + inserted patterns + pattern_count) time.
    vector<long long> occurrence_counts(const string &text, int pattern_count) const {
        assert(built && pattern_count >= 0);
        vector<long long> visits(trie.size()), ans(pattern_count);
        int u = 0;
        ++visits[0]; // Initial empty boundary.
        for (char c : text) {
            u = trie[u].next[c - BASE];
            ++visits[u];
        }
        for (size_t i = bfs_order.size(); i > 1; --i) {
            int v = bfs_order[i - 1];
            visits[trie[v].fail] += visits[v];
        }
        for (size_t v = 0; v < trie.size(); ++v)
            for (int id : trie[v].ids) ans[id] += visits[v];
        return ans;
    }

    // Append increasing 0-based starting positions to ans[id].
    // O(|text| + matches). len[id] is the length of the inserted pattern.
    void search(const string &text, const vi &len, vii &ans) const {
        assert(built);
        for (int id : trie[0].ids) ans[id].push_back(0);
        int u = 0;
        for (int i = 0; i < (int)text.size(); ++i) {
            u = trie[u].next[text[i] - BASE];
            for (int cur = u; cur; cur = trie[cur].exit_link)
                for (int id : trie[cur].ids) ans[id].push_back(i - len[id] + 1);
            for (int id : trie[0].ids) ans[id].push_back(i + 1);
        }
    }

    vi in, out;
    vii g;
    // Euler intervals of the failure-link tree, inclusive. O(nodes) time/space.
    // A pattern node is an ancestor of exactly the states ending with that pattern.
    void build_failTree() {
        assert(built);
        int n = trie.size();
        in.assign(n, 0);
        out.assign(n, 0);
        g.assign(n, {});
        for (int v = 1; v < n; ++v) g[trie[v].fail].push_back(v);

        int timer = 0;
        vector<pair<int, size_t>> stack{{0, 0}};
        while (!stack.empty()) {
            auto &[u, next_child] = stack.back();
            if (next_child == g[u].size()) {
                out[u] = timer;
                stack.pop_back();
            } else {
                int v = g[u][next_child++];
                in[v] = ++timer;
                stack.push_back({v, 0});
            }
        }
    }
};
