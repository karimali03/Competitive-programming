// Binary (XOR) trie: multiset of non-negative ints, bits B..0.
// B = 30 -> values < 2^31. For long long: B = 60, int -> long long in values, 1 -> 1LL.
// rm() only lowers cnt (nodes stay); every query checks cnt > 0.
struct BinTrie {
    static const int B = 30;
    struct node { int nxt[2] = {-1, -1}, cnt = 0; };
    vector<node> t;
    BinTrie(int n = 0) { t.reserve(1 + n * (B + 1)); t.emplace_back(); }  // n = #inserts

    int size() { return t[0].cnt; }
    int sub(int v, int b) { return v == -1 || t[v].nxt[b] == -1 ? 0 : t[t[v].nxt[b]].cnt; } // count in child b
    int go(int v, int b) { return v == -1 ? -1 : t[v].nxt[b]; }

    void add(int x, int d) {             // d = +k insert k copies, -k remove k copies (must exist)
        int v = 0; t[v].cnt += d;
        for (int i = B; i >= 0; i--) {
            int b = x >> i & 1;
            if (t[v].nxt[b] == -1) { t[v].nxt[b] = t.size(); t.emplace_back(); }
            v = t[v].nxt[b]; t[v].cnt += d;
        }
    }
    void insert(int x) { add(x, 1); }
    void rm(int x) { add(x, -1); }                       // assumes x exists
    bool erase(int x) { if (!count(x)) return 0; rm(x); return 1; }   // safe remove
    int erase_all(int x) { int c = count(x); if (c) add(x, -c); return c; } // returns #removed
    void insert_unique(int x) { if (!count(x)) insert(x); }            // set semantics (for mex)
    int count(int x) {                                   // copies of x
        int v = 0;
        for (int i = B; i >= 0 && v != -1; i--) v = t[v].nxt[x >> i & 1];
        return v == -1 ? 0 : t[v].cnt;
    }

    // max / min of (x ^ v) over stored v. Trie must be non-empty.
    // The stored v itself = x ^ answer.
    int max_xor(int x) {
        int v = 0, r = 0;
        for (int i = B; i >= 0; i--) {
            int b = x >> i & 1;
            if (sub(v, !b)) r |= 1 << i, v = go(v, !b); else v = go(v, b);
        }
        return r;
    }
    int min_xor(int x) {
        int v = 0, r = 0;
        for (int i = B; i >= 0; i--) {
            int b = x >> i & 1;
            if (sub(v, b)) v = go(v, b); else r |= 1 << i, v = go(v, !b);
        }
        return r;
    }

    // k-th smallest (0-indexed, with duplicates) of (x ^ v). -1 if k invalid.
    // x = 0 -> k-th smallest stored value.
    int kth(int k, int x = 0) {
        if (k < 0 || k >= size()) return -1;
        int v = 0, r = 0;
        for (int i = B; i >= 0; i--) {
            int b = x >> i & 1;
            if (k < sub(v, b)) v = go(v, b);
            else k -= sub(v, b), r |= 1 << i, v = go(v, !b);
        }
        return r;
    }

    // number of stored v with (x ^ v) < lim.  x = 0 -> count of values < lim.
    // <= lim: use lim + 1.  in [L, R]: cnt(x, R + 1) - cnt(x, L).
    int cnt(int x, long long lim) {
        if (lim <= 0) return 0;
        if (lim >> (B + 1)) return size();
        int v = 0, r = 0;
        for (int i = B; i >= 0 && v != -1; i--) {
            int b = x >> i & 1;
            if (lim >> i & 1) r += sub(v, b), v = go(v, !b);   // xor bit 0 < lim bit 1: take all
            else v = go(v, b);                                  // xor bit must be 0
        }
        return r;
    }
    int cnt_geq(int x, long long lim) { return size() - cnt(x, lim); }       // (x ^ v) >= lim
    int lower_bound(int v) { return kth(cnt(0, v)); }                          // min stored >= v, or -1
    int prev_leq(int v) { int c = cnt(0, v + 1LL); return c ? kth(c - 1) : -1; } // max stored <= v, or -1

    // mex of { v ^ x }. Needs SET semantics (each value at most once):
    // a subtree at depth i is full iff cnt == 2^i.
    int mex(int x) {
        int v = 0, r = 0;
        for (int i = B; i >= 0 && v != -1; i--) {
            int b = x >> i & 1;
            if (sub(v, b) == 1LL << i) r |= 1 << i, v = go(v, !b);
            else v = go(v, b);
        }
        return r;
    }
};

/* NOTES
 - Max xor pair:     for each a: if (i) ans = max(ans, t.max_xor(a)); t.insert(a);
 - Max xor subarray: insert prefix xors (start with 0); query max_xor(pre[r]) before inserting it.
   Subarrays with xor < K: same loop with cnt(pre[r], K).
 - Global "xor all by y" + mex: keep G ^= y, answer mex(G). Insert each value once.
 - Sliding window: rm() values leaving the window, or use PerTrie (Persistent_Trie.cpp).
 - Element achieving max/min xor: x ^ max_xor(x).  clear: t = BinTrie();  empty: size() == 0.
 - Memory: <= 1 + n*(B+1) nodes. Lower B if values are small (2^20 -> B = 19).
*/