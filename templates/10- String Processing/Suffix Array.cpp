// Sort the nonempty suffixes of s using unsigned-byte lexicographic order.
// Returns their 0-based starts. Doubling with counting sort is O(n log n)
// time and O(n + 256) space. The internal symbol 0 is strictly smallest.
vector<int> build_suffix_array(const string &s) {
    int n = (int)s.size() + 1;
    vector<int> sa(n), cls(n), order(n), new_cls(n);
    vector<int> count(max(n, (int)257), 0);
    auto symbol = [&](int i) -> int {
        return i == n - 1 ? 0 : (unsigned char)s[i] + 1;
    };
    for (int i = 0; i < n; ++i) ++count[symbol(i)];
    for (int c = 1; c <= 256; ++c) count[c] += count[c - 1];
    for (int i = n - 1; i >= 0; --i) sa[--count[symbol(i)]] = i;

    int classes = 1;
    for (int i = 1; i < n; ++i) {
        classes += symbol(sa[i - 1]) != symbol(sa[i]);
        cls[sa[i]] = classes - 1;
    }
    for (int width = 1; width < n && classes < n; ) {
        fill(count.begin(), count.begin() + classes, 0);
        for (int i = 0; i < n; ++i) {
            order[i] = sa[i] >= width ? sa[i] - width : sa[i] + (n - width);
            ++count[cls[order[i]]];
        }
        for (int c = 1; c < classes; ++c) count[c] += count[c - 1];
        for (int i = n - 1; i >= 0; --i) sa[--count[cls[order[i]]]] = order[i];
        auto second = [&](int v) {
            return cls[v < n - width ? v + width : v - (n - width)];
        };
        classes = 1;
        new_cls[sa[0]] = 0;
        for (int i = 1; i < n; ++i) {
            int a = sa[i - 1], b = sa[i];
            classes += cls[a] != cls[b] || second(a) != second(b);
            new_cls[b] = classes - 1;
        }
        cls.swap(new_cls);
        if (width > n / 2) break;
        width *= 2;
    }
    return vector<int>(sa.begin() + 1, sa.end());
}

// Kasai's O(n) time and space. lcp[0]=0; lcp[i] compares sa[i-1] with sa[i].
// For arbitrary suffix LCP queries, build an RMQ over the returned array.
vector<int> build_lcp_array(const string &s, const vector<int> &sa) {
    int n = s.size();
    assert(sa.size() == s.size());
    vector<int> rank(n), lcp(n);
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    for (int u = 0, len = 0; u < n; ++u) {
        int i = rank[u];
        if (i == 0) {
            len = 0;
            continue;
        }
        int v = sa[i - 1];
        while (len < n - max(u, v) && s[u + len] == s[v + len]) ++len;
        lcp[i] = len;
        if (len) --len;
    }
    return lcp;
}
