// String trie over A characters starting at C.
// lowercase: A=26 C='a' | uppercase: A=26 C='A' | digits: A=10 C='0' (keep numbers as strings
// if leading zeros matter) | binary: A=2 C='0'
// cnt = words passing through node (root = all words), len = sum of their full lengths,
// end = copies of the word ending here. erase() only lowers counts; queries check cnt > 0.
// Every char must be in [C, C+A), otherwise out-of-bounds access.
struct Trie {
    static const int A = 26;
    static const char C = 'a';
    struct node { int nxt[A], cnt = 0, end = 0; long long len = 0; node() { memset(nxt, -1, sizeof nxt); } };
    vector<node> t;
    Trie(int chars = 0) { t.reserve(chars + 1); t.emplace_back(); }   // chars = total inserted chars

    int size() { return t[0].cnt; }
    int go(int v, int c) { int u = t[v].nxt[c]; return u != -1 && t[u].cnt > 0 ? u : -1; }

    void insert(const string &s, int from = 0) {         // inserts s[from..] (suffix of s)
        int v = 0, n = s.size() - from; t[v].cnt++; t[v].len += n;
        for (int i = from; i < (int)s.size(); i++) {
            int c = s[i] - C;
            if (t[v].nxt[c] == -1) { t[v].nxt[c] = t.size(); t.emplace_back(); }
            v = t[v].nxt[c]; t[v].cnt++; t[v].len += n;
        }
        t[v].end++;
    }
    int find(const string &s) {          // node of prefix s if some word has it, else -1
        int v = size() ? 0 : -1;
        for (char ch : s) { if (v == -1) break; v = go(v, ch - C); }
        return v;
    }
    int count_word(const string &s)   { int v = find(s); return v == -1 ? 0 : t[v].end; }
    int count_prefix(const string &s) { int v = find(s); return v == -1 ? 0 : t[v].cnt; }
    long long len_prefix(const string &s) { int v = find(s); return v == -1 ? 0 : t[v].len; } // sum of lengths of words with prefix s

    int erase(const string &s, int k = 1) {   // removes up to k copies, returns #removed (0 if absent)
        k = min(k, count_word(s));
        if (!k) return 0;
        long long d = 1LL * k * s.size();
        int v = 0; t[v].cnt -= k; t[v].len -= d;
        for (char ch : s) { v = t[v].nxt[ch - C]; t[v].cnt -= k; t[v].len -= d; }
        t[v].end -= k;
        return k;
    }
    int erase_all(const string &s) { return erase(s, INT_MAX); }

    // longest common prefix of ALL words
    string lcp_all() {
        string r; int v = size() ? 0 : -1;
        while (v != -1 && !t[v].end) {                   // stops where a word ends
            int one = -1, k = 0;
            for (int c = 0; c < A; c++) if (go(v, c) != -1) one = c, k++;
            if (k != 1) break;
            r += char(C + one); v = go(v, one);
        }
        return r;
    }

    // length of the longest / shortest stored WORD that is a prefix of s, or -1
    int longest_word_prefix(const string &s) {
        int v = size() ? 0 : -1, best = -1;
        for (int k = 0; v != -1; k++) {
            if (t[v].end) best = k;
            if (k == (int)s.size()) break;
            v = go(v, s[k] - C);
        }
        return best;
    }
    int shortest_word_prefix(const string &s) {
        int v = size() ? 0 : -1;
        for (int k = 0; v != -1; k++) {
            if (t[v].end) return k;
            if (k == (int)s.size()) break;
            v = go(v, s[k] - C);
        }
        return -1;
    }

    // length of the longest prefix of s that is a prefix of some word
    int lcp_with(const string &s) {
        int v = size() ? 0 : -1, k = 0;
        while (v != -1 && k < (int)s.size() && (v = go(v, s[k] - C)) != -1) k++;
        return k;
    }

    // number of words lexicographically < s
    int count_less(const string &s) {
        int v = size() ? 0 : -1, r = 0;
        for (char ch : s) {
            if (v == -1) break;
            r += t[v].end;                                   // proper prefix of s is smaller
            for (int c = 0; c < ch - C; c++) if (t[v].nxt[c] != -1) r += t[t[v].nxt[c]].cnt;
            v = go(v, ch - C);
        }
        return r;
    }
    int count_leq(const string &s) { return count_less(s) + count_word(s); }
    int count_greater(const string &s) { return size() - count_leq(s); }

    // k-th word (0-indexed, with duplicates) in lexicographic order. "" if k invalid.
    string kth(int k) {
        string r; int v = 0;
        if (k < 0 || k >= size()) return r;
        while (k >= t[v].end) {
            k -= t[v].end;
            for (int c = 0; c < A; c++) {
                int u = go(v, c), s = u == -1 ? 0 : t[u].cnt;
                if (k < s) { r += char(C + c); v = u; break; }
                k -= s;
            }
        }
        return r;
    }

    // autocomplete: distinct words with prefix p in lexicographic order
    void dfs(int v, string &s, vector<string> &out) {
        if (t[v].end) out.push_back(s);
        for (int c = 0; c < A; c++) if (go(v, c) != -1) { s += char(C + c); dfs(go(v, c), s, out); s.pop_back(); }
    }
    vector<string> collect(string p) { vector<string> out; int v = find(p); if (v != -1) dfs(v, p, out); return out; }

    // phone list: would inserting s break prefix-freeness?
    // (a word is a prefix of s, s is a prefix of a word, or s already exists)
    bool conflict(const string &s) {
        int v = size() ? 0 : -1;
        for (char ch : s) { if (v == -1) return 0; if (t[v].end) return 1; v = go(v, ch - C); }
        return v != -1;
    }
    // whole stored set is prefix-free (no duplicates, no word is a prefix of another)
    bool is_prefix_free() {
        for (auto &x : t) if (x.end > 1 || (x.end && x.cnt > x.end)) return 0;
        return 1;
    }

    // number of distinct non-empty prefixes (suffix insert -> distinct substrings)
    int distinct_prefixes() { int r = 0; for (int v = 1; v < (int)t.size(); v++) r += t[v].cnt > 0; return r; }

    // sum of LCP over all pairs of words = sum over non-root nodes of C(cnt, 2)
    long long sum_lcp() { long long r = 0; for (int v = 1; v < (int)t.size(); v++) r += 1LL * t[v].cnt * (t[v].cnt - 1) / 2; return r; }
};

/* NOTES
 - Memory: (1 + total chars) * A ints; 1e6 chars * 26 = 104 MB -> use a static int nxt[N][26] if tight.
 - Digit strings: lexicographic == numeric only for equal lengths ("10" < "2").
 - Distinct substrings (small n, O(n^2) nodes): for i: insert(s, i); answer = distinct_prefixes().
 - Insert numbers: insert(to_string(x)).  clear: t = Trie();  empty: size() == 0.
 - Sum of LCP(s, every word): walk s and add cnt of each node passed.
 - Large/sparse alphabet: replace nxt[A] with map<int,int>.
*/