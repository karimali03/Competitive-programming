// Persistent string trie: version r holds words w[0..r-1].
// Queries on words w[l..r] (0-indexed) use count(version r+1) - count(version l).
// Alphabet as in String_Trie: lowercase A=26 C='a' | uppercase A=26 C='A' | digits A=10 C='0'.
// Every char must be in [C, C+A).
struct PerStrTrie {
    static const int A = 26;
    static const char C = 'a';
    struct node { int nxt[A] = {}, cnt = 0, end = 0; };   // cnt = words through node, end = words ending here
    vector<node> t{node()};                              // t[0] = null node (all nxt = 0, cnt = 0)
    vector<int> root{0};
    PerStrTrie(int chars = 0, int words = 0) { t.reserve(1 + chars + words); }  // total chars, #words

    int clone(int p) { node x = t[p]; x.cnt++; t.push_back(x); return t.size() - 1; }
    void push(const string &s) {         // append s as the next word
        int p = root.back(), v = clone(p);
        root.push_back(v);
        for (char ch : s) {
            int c = ch - C, u = clone(t[p].nxt[c]);
            t[v].nxt[c] = u; v = u; p = t[p].nxt[c];
        }
        t[v].end++;
    }

    // words in w[l..r] starting with p / equal to s
    int count_prefix(int l, int r, const string &p) {
        int u = root[r + 1], v = root[l];
        for (char ch : p) u = t[u].nxt[ch - C], v = t[v].nxt[ch - C];
        return t[u].cnt - t[v].cnt;
    }
    int count_word(int l, int r, const string &s) {
        int u = root[r + 1], v = root[l];
        for (char ch : s) u = t[u].nxt[ch - C], v = t[v].nxt[ch - C];
        return t[u].end - t[v].end;
    }

    // words in w[l..r] lexicographically < s
    int count_less(int l, int r, const string &s) {
        int u = root[r + 1], v = root[l], res = 0;
        for (char ch : s) {
            res += t[u].end - t[v].end;                                  // proper prefix of s
            for (int c = 0; c < ch - C; c++) res += t[t[u].nxt[c]].cnt - t[t[v].nxt[c]].cnt;
            u = t[u].nxt[ch - C], v = t[v].nxt[ch - C];
        }
        return res;
    }

    // k-th (0-indexed, with duplicates) lexicographically smallest word in w[l..r]. "" if k invalid.
    string kth(int l, int r, int k) {
        string res;
        if (k < 0 || k > r - l) return res;
        int u = root[r + 1], v = root[l];
        while (k >= t[u].end - t[v].end) {
            k -= t[u].end - t[v].end;
            for (int c = 0; c < A; c++) {
                int s = t[t[u].nxt[c]].cnt - t[t[v].nxt[c]].cnt;
                if (k < s) { res += char(C + c); u = t[u].nxt[c]; v = t[v].nxt[c]; break; }
                k -= s;
            }
        }
        return res;
    }

    // longest prefix of s that is a prefix of some word in w[l..r]
    int lcp_with(int l, int r, const string &s) {
        int u = root[r + 1], v = root[l], k = 0;
        while (k < (int)s.size()) {
            int c = s[k] - C;
            if (t[t[u].nxt[c]].cnt - t[t[v].nxt[c]].cnt == 0) break;
            u = t[u].nxt[c], v = t[v].nxt[c], k++;
        }
        return k;
    }
};

/* NOTES
 - Requires 0 <= l <= r < number of pushed words. Prefix of the list = l = 0.
 - Memory: 1 + total chars + #words nodes, each (A + 2) ints.
   1e6 chars with A = 26 -> ~120 MB: check the memory limit (digits A = 10 -> ~50 MB).
 - Digit strings: set A = 10, C = '0'; lexicographic == numeric only for equal lengths.
 - If queries are offline and memory is tight: answer = f(r) - f(l-1), where f(i) = query on
   a normal Trie holding w[0..i]; sort the query endpoints and insert words in order.
*/