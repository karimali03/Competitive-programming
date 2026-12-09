// 06_string_matching.cpp — bitset string matching (shift-and) with updates
//
// occ[c] bit j = 1 iff text[j] == c. Pattern char i must equal text[j + i], so
//     match &= occ[pat[i]] >> i
// leaves bit j = 1 iff the pattern starts at j. All starts are checked at once.
//
//  Function                    | Time            | Answers
//  ----------------------------+-----------------+--------------------------------------------
//  init(text)                  | O(n + A*MAXT/64)| build occ
//  update(j, c)                | O(1)            | text[j] = c
//  matchMask(pat)              | O(m * MAXT/64)  | bitset of all start positions
//  findAll(pat)                | O(m * MAXT/64)  | list of start positions
//  countAll(pat)               | O(m * MAXT/64)  | number of occurrences
//  countInRange(l, r, pat)     | O(m * MAXT/64)  | occurrences fully inside text[l..r]
//
// n = text length, m = pattern length, A = alphabet size (128).
// Memory: 128 * MAXT / 8 bytes (MAXT = 1e5 -> 1.6 MB).
// All pattern functions take an optional wildcard char that matches anything.
//
// Use when: the text changes between queries, the pattern has wildcards, or many queries
// have total pattern length ~1e5 (e.g. CF 914F). Total cost = (sum of m) * MAXT/64.
// For one fixed text and one pattern, KMP / Z-function (O(n + m)) is better.
//
// Constraints that work. Total word ops ~ (sum of all pattern lengths + 5*q) * MAXT/64,
// about 1e9 word ops per second. Updates are O(1).
//   n      | sum of m | q      | work    | verdict
//   1e5    | 1e5      | 1e5    | ~9e8    | OK (measured 0.85 s)
//   1e5    | 1e6      | 1e5    | ~2e9    | needs 2-3 s
//   2e5    | 2e5      | 2e5    | ~3.7e9  | only with a 4-6 s limit
//   1e5    | 1e5      | 1e6    | ~8e9    | too slow
//   1e6    | 1e6      | 1e6    | ~1e11   | too slow
// Giveaway in the statement: "sum of lengths of all patterns <= 1e5".
// One long pattern is fine; many long patterns with no limit on the total is not.

#include <bits/stdc++.h>
using namespace std;

const int MAXT = 100000;  // max text length

struct BitsetMatcher {
    static const int A = 128;  // ASCII
    bitset<MAXT> occ[A];
    string text;
    int n = 0;

    void init(const string& s) {
        assert((int)s.size() <= MAXT);
        for (auto& b : occ) b.reset();
        text = s;
        n = s.size();
        for (int j = 0; j < n; ++j) occ[id(s[j])][j] = 1;
    }

    void update(int j, char c) {
        assert(0 <= j && j < n);
        occ[id(text[j])][j] = 0;
        text[j] = c;
        occ[id(c)][j] = 1;
    }

    // Bit j = 1 iff pat occurs starting at j (only j <= n - m can be set).
    bitset<MAXT> matchMask(const string& pat, char wildcard = 0) const {
        int m = pat.size();
        assert(m >= 1);
        bitset<MAXT> match;
        if (m > n) return match;
        match.set();
        for (int i = 0; i < m; ++i) {
            if (wildcard && pat[i] == wildcard) continue;
            match &= occ[id(pat[i])] >> i;
        }
        // Keep only valid starts 0..n-m (matters for all-wildcard patterns).
        bitset<MAXT> valid;
        valid.set();
        valid >>= MAXT - (n - m + 1);
        return match & valid;
    }

    vector<int> findAll(const string& pat, char wildcard = 0) const {
        auto match = matchMask(pat, wildcard);
        vector<int> res;
        for (int j = match._Find_first(); j < MAXT; j = match._Find_next(j)) res.push_back(j);
        return res;
    }

    int countAll(const string& pat, char wildcard = 0) const {
        return matchMask(pat, wildcard).count();
    }

    // Occurrences fully inside text[l..r] (0-indexed, inclusive): starts in [l, r - m + 1].
    int countInRange(int l, int r, const string& pat, char wildcard = 0) const {
        int m = pat.size();
        assert(0 <= l && r < n);
        if (r - l + 1 < m) return 0;
        auto match = matchMask(pat, wildcard);
        return (match >> l).count() - (match >> (r - m + 2)).count();
    }

private:
    static int id(char c) { return (unsigned char)c & 127; }
};

BitsetMatcher bm;  // ~1.6 MB: keep global, not on the stack

int main() {
    bm.init("abababa");
    assert((bm.findAll("aba") == vector<int>{0, 2, 4}));
    assert(bm.countAll("aba") == 3);
    assert(bm.countInRange(1, 5, "aba") == 1);  // "babab": only start 2
    assert(bm.countInRange(0, 1, "aba") == 0);
    assert(bm.findAll("abababab").empty());
    assert(bm.findAll("???").empty());  // no wildcard given: '?' is a normal char
    assert((bm.findAll("???", '?') == vector<int>{0, 1, 2, 3, 4}));
    assert((bm.findAll("a?a", '?') == vector<int>{0, 2, 4}));

    bm.update(3, 'a');  // "abaaaba"
    assert((bm.findAll("aba") == vector<int>{0, 4}));
    assert((bm.findAll("aa") == vector<int>{2, 3}));

    // Random tests against brute force, with updates
    mt19937 rng(1);
    auto brute = [](const string& t, const string& p, char w, int l, int r) {
        int cnt = 0, m = p.size();
        for (int j = l; j + m - 1 <= r; ++j) {
            bool ok = true;
            for (int i = 0; i < m && ok; ++i) ok = (w && p[i] == w) || t[j + i] == p[i];
            cnt += ok;
        }
        return cnt;
    };
    for (int iter = 0; iter < 200; ++iter) {
        int n = 1 + rng() % 60;
        string t(n, 'a');
        for (auto& c : t) c = 'a' + rng() % 3;
        bm.init(t);
        for (int q = 0; q < 50; ++q) {
            if (rng() % 3 == 0) {
                int j = rng() % n;
                char c = 'a' + rng() % 3;
                bm.update(j, c);
                t[j] = c;
            }
            int m = 1 + rng() % 5;
            string p(m, 'a');
            for (auto& c : p) c = (rng() % 4 == 0) ? '?' : 'a' + rng() % 3;
            char w = (rng() % 2) ? '?' : 0;
            int l = rng() % n, r = l + rng() % (n - l);
            assert(bm.countInRange(l, r, p, w) == brute(t, p, w, l, r));
            assert(bm.countAll(p, w) == brute(t, p, w, 0, n - 1));
            auto all = bm.findAll(p, w);
            assert((int)all.size() == brute(t, p, w, 0, n - 1));
        }
    }

    cout << "06_string_matching: all tests passed.\n";
}