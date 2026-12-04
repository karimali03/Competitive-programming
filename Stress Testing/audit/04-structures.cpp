#include <bits/stdc++.h>
using namespace std;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#define main unused_main
namespace gen {
#include "../lib/data-structures/gen.cpp"
}
namespace brute {
#include "../lib/data-structures/brute.cpp"
}
#undef main
#pragma GCC diagnostic pop
#undef all

#define all(x) (x).begin(), (x).end()
#ifdef WIDE_INT
#define int long long
#endif

namespace basic_binary {
#include "../../templates/04- Data Structures/Trie/Binary Trie.cpp"
}
namespace ranked_binary {
#include "../../templates/04- Data Structures/Trie/Binary Trie 2.cpp"
}
namespace lower {
#include "../../templates/04- Data Structures/Trie/String Trie.cpp"
}
namespace decimal {
#include "../../templates/04- Data Structures/Trie/Digit Trie.cpp"
}
namespace pointer_words {
#include "../../templates/04- Data Structures/Trie/trie.cpp"
}
namespace sparse_words {
#include "../../templates/04- Data Structures/Trie/trie vector version.cpp"
}
#include "../../templates/04- Data Structures/Persistent Trie/Binary Trie.cpp"
#include "../../templates/04- Data Structures/Persistent Trie/Trie Digits.cpp"
#include "../../templates/04- Data Structures/Persistent Trie/Trie String.cpp"
#include "../../templates/04- Data Structures/STLs/ordered set.cpp"
#include "../../templates/04- Data Structures/STLs/rope.cpp"
#include "../../templates/04- Data Structures/STLs/set.cpp"
#include "../../templates/04- Data Structures/coordinate compression.cpp"
#include "../../templates/04- Data Structures/Li Chao Tree.cpp"

int seed, assertions;
#define CHECK(cond) do { ++assertions; if (!(cond)) { cerr << "seed=" << seed << ": " << #cond << " at line " << __LINE__ << '\n'; abort(); } } while (false)

int rnd(int lo, int hi) { return gen::rnd(lo, hi); }

void binary_tests() {
    basic_binary::Trie b;
    ranked_binary::Trie t;
    vector<int> a;
    for (int i = 0; i < 64; ++i) {
        int x = rnd(0, 31);
        if (rnd(0, 3) == 0) x += (1LL << 30);
        if (i == 32) {
            t.clear();
            b = basic_binary::Trie();
            a.clear();
        }
        if (rnd(0, 1)) {
            a.push_back(x);
            b.insert(x);
            t.insert(x);
        } else {
            auto it = find(all(a), x);
            CHECK(t.erase(x) == (it != a.end()));
            b.rm(x);
            if (it != a.end()) a.erase(it);
        }
        CHECK(b.count(x) == count(all(a), x));
        CHECK(t.count(x) == count(all(a), x));
        CHECK(b.search(x) == (count(all(a), x) != 0));
        CHECK(t.size() == (int)a.size());
        CHECK(t.empty() == a.empty());

        int q = rnd(0, 63);
        if (rnd(0, 2) == 0) q += (1LL << 30);
        int limit = rnd(-2, 65);
        if (rnd(0, 2) == 0) limit += (1LL << 30);
        vector<int> z;
        for (int v : a) z.push_back(v ^ q);
        sort(all(z));
        int mex = 0;
        for (int v : z) if (v == mex) ++mex;
        CHECK(b.mex(q) == mex);
        CHECK(t.mex(q) == mex);
        CHECK(b.calc(q, limit) == lower_bound(all(z), limit) - z.begin());
        CHECK(t.count_xor_less_than(q, limit) == lower_bound(all(z), limit) - z.begin());
        CHECK(t.count_xor_leq(q, limit) == upper_bound(all(z), limit) - z.begin());
        CHECK(t.count_xor_leq(q, LLONG_MAX) == (int)z.size());
        CHECK(t.count_xor_range(q, limit, LLONG_MAX) == z.end() - lower_bound(all(z), limit));
        CHECK(t.count_xor_range(q, 3, 2) == 0);
        CHECK(t.kth_xor(q, -1) == -1 && t.kth_xor(q, z.size()) == -1);
        CHECK(t.max_xor(q) == (z.empty() ? 0 : z.back()));
        CHECK(b.find_max_xor(q) == (z.empty() ? 0 : z.back()));
        CHECK(t.min_xor(q) == (z.empty() ? 0 : z.front()));
        if (!z.empty()) {
            int k = rnd(0, z.size()-1);
            CHECK(t.kth_xor(q, k) == z[k]);
            CHECK(t.search(t.max_xor_element(q)) && (t.max_xor_element(q) ^ q) == z.back());
            CHECK(t.search(t.min_xor_element(q)) && (t.min_xor_element(q) ^ q) == z.front());
        }
    }
}

bool starts(const string& s, const string& prefix) { return s.compare(0, prefix.size(), prefix) == 0; }

template<class Trie>
void mutable_words(char base) {
    Trie t;
    vector<string> a;
    for (int i = 0; i < 40; ++i) {
        string s = gen::randStr(rnd(0, 5), base, base+2);
        if (i == 20) {
            t.clear();
            a.clear();
        }
        if (rnd(0, 1)) {
            t.insert(s);
            a.push_back(s);
            sort(all(a));
        } else {
            auto it = find(all(a), s);
            CHECK(t.erase(s) == (it != a.end()));
            if (it != a.end()) a.erase(it);
        }
        CHECK(t.size() == (int)a.size());
        CHECK(t.empty() == a.empty());
        CHECK(t.count_word(s) == count(all(a), s));
        CHECK(t.word_exist(s) == (count(all(a), s) > 0));
        CHECK(t.count_less(s) == lower_bound(all(a), s)-a.begin());
        if (!a.empty()) {
            int k = rnd(0, a.size()-1);
            CHECK(t.kth_word(k) == a[k]);
        }
        CHECK(t.kth_word(-1).empty() && t.kth_word(a.size()).empty());
        int n = 0, total = 0;
        for (auto& w : a) if (starts(w, s)) { ++n; total += w.size(); }
        CHECK(t.count_prefix(s) == n);
        CHECK(t.prefix_exist(s) == (n > 0));
        CHECK((t.prefix_stats(s) == pair<int,int>{n,total}));
        if constexpr (is_same_v<Trie, lower::Trie>) {
            string expected;
            if (!a.empty()) {
                expected = a.front();
                while (!starts(a.back(), expected)) expected.pop_back();
            }
            CHECK(t.lcp_all() == expected);
        } else {
            bool prefix_conflict = false, prefix_free = true;
            for (auto& w : a) prefix_conflict |= starts(w,s) || starts(s,w);
            for (size_t j = 1; j < a.size(); ++j) prefix_free &= !starts(a[j],a[j-1]);
            CHECK(t.prefix_conflict(s) == prefix_conflict);
            CHECK(t.is_prefix_free() == prefix_free);
        }
    }
}

void simple_words() {
    pointer_words::Trie t;
    sparse_words::Trie v;
    set<string> a;
    for (int i = 0; i < 24; ++i) {
        string s = gen::randStr(rnd(0, 6), 'a', 'c');
        t.insert(s);
        v.insert(s);
        a.insert(s);
        string q = gen::randStr(rnd(0, 3), 'a', 'c');
        vector<string> got = {"existing"}, want = {"existing"};
        t.auto_complete(q, got);
        for (auto& w : a) if (starts(w, q)) want.push_back(w);
        CHECK(got == want);
        CHECK(t.word_exist(q) == bool(a.count(q)));
        CHECK(v.word_exist(q) == bool(a.count(q)));
        CHECK(t.prefix_exist(q) == (want.size() != 1));
        CHECK(v.prefix_exist(q) == (want.size() != 1));
    }
}

void persistent_tests() {
    int n = rnd(1, 22);
    vector<int> a(n+1);
    vector<string> words(n+1), digits(n+1);
    PersistentTrie t(n);
    PersistentStringTrie w(n);
    PersistentDecimalTrie d(n);
    for (int i = 1; i <= n; ++i) {
        a[i] = rnd(0, 31) + (rnd(0, 1) ? (1LL << 30) : 0);
        words[i] = gen::randStr(rnd(0, 4), 'a', 'c');
        digits[i] = gen::randStr(rnd(0, 4), '0', '2');
        t.add(i,a[i]); w.add(i,words[i]); d.add(i,digits[i]);
    }
    int old = t.root[n];
    int unrelated = t.insert(old, 777);
    CHECK(t.tr[old].cnt == n && t.tr[unrelated].cnt == n+1);

    for (int j = 0; j < 12; ++j) {
        auto [l,r] = gen::randRange(n);
        int q = rnd(0, 31) + (rnd(0, 1) ? (1LL << 30) : 0);
        vector<int> z;
        int wc = 0, wp = 0, dc = 0, dp = 0;
        string ws = words[rnd(1,n)], ds = digits[rnd(1,n)];
        for (int i = l; i <= r; ++i) {
            z.push_back(a[i]^q);
            wc += words[i] == ws;
            wp += starts(words[i],ws);
            dc += digits[i] == ds;
            dp += starts(digits[i],ds);
        }
        sort(all(z));
        CHECK(t.min_xor(l,r,q) == z.front() && t.max_xor(l,r,q) == z.back());
        int k = rnd(0,z.size()-1);
        CHECK(t.kth_xor(l,r,q,k) == z[k]);
        CHECK(t.kth_xor(l,r,q,r-l+1) == -1);
        CHECK(t.min_xor_element(l,r,q) == (q^z.front()));
        CHECK(t.max_xor_element(l,r,q) == (q^z.back()));
        CHECK(w.count_word(l,r,ws) == wc && w.count_prefix(l,r,ws) == wp);
        CHECK(d.count_number(l,r,ds) == dc && d.count_prefix(l,r,ds) == dp);
    }

    string s = "abc", z = "012";
    int old_w = w.root[n], old_d = d.root[n];
    int fresh_w = w.insert(old_w,s), fresh_d = d.insert(old_d,z);
    CHECK(w.tr[old_w].cnt == n && w.tr[fresh_w].cnt == n+1);
    CHECK(d.tr[old_d].cnt == n && d.tr[fresh_d].cnt == n+1);
}

void order_and_compression() {
    ordered_multiset t;
    brute::vi a;
    ordered_set unique;
    set<int> keys;
    for (auto [op,x] : gen::setOps(70, 15)) {
        if (op == 1) {
            t.insert(x-8);
            brute::msInsert(a,x-8);
            unique.insert(x-8);
            keys.insert(x-8);
        }
        if (op == 2) {
            CHECK(t.erase(x-8) == (find(all(a),x-8) != a.end()));
            brute::msErase(a,x-8);
            unique.erase(x-8);
            keys.erase(x-8);
        }
        if (op == 3) {
            CHECK(t.find_by_order(x-1) == brute::msKth(a,x));
            int value = 17;
            bool valid = 1 <= x && (size_t)x <= a.size();
            CHECK(t.kth(x-1, value) == valid && value == (valid ? brute::msKth(a,x) : 17));
        }
        if (op == 4) {
            CHECK(t.order_of_key(x-8) == brute::msCountLess(a,x-8));
            CHECK(unique.order_of_key(x-8) == distance(keys.begin(),keys.lower_bound(x-8)));
        }
        CHECK(t.size() == (int)a.size());
        int invalid = 17;
        CHECK(!t.kth(-1, invalid) && !t.kth(t.size(), invalid) && invalid == 17);
        CHECK((vector<int>(all(unique)) == vector<int>(all(keys))));
    }
    t.clear();
    CHECK(t.size() == 0 && t.timer == 0);

    vector<int> values;
    for (int x : gen::randVec(rnd(0,24),-10,10)) values.push_back(x);
    compress c(values);
    sort(all(values));
    values.erase(std::unique(all(values)),values.end());
    CHECK(c.sz == (int)values.size());
    for (int x = -11; x <= 11; ++x) {
        auto it = lower_bound(all(values), x);
        int rank = it-values.begin();
        CHECK(c.lower_idx(x) == rank);
        CHECK(c.upper_idx(x) == upper_bound(all(values), x)-values.begin());
        int exact = it != values.end() && *it == x ? rank : -1;
        CHECK(c.idx(x) == exact);
        if (exact != -1) CHECK(c.val(exact) == x);
    }
    CHECK(c.mp.size() == values.size());

    multiset<int> items(all(a));
    set<int> unique_items(all(a));
    erase_from_set(items, [](int x) { return x % 2 == 0; });
    erase_from_set(unique_items, [](int x) { return x % 2 == 0; });
    vector<int> odd;
    for (int x : a) if (x % 2) odd.push_back(x);
    CHECK(vector<int>(all(items)) == odd && unique_items == set<int>(all(odd)));
}

void rope_and_lines() {
    string s = gen::randStr(rnd(0, 30));
    rope<char> t(s.c_str());
    for (int i = 0; i < 12; ++i) {
        int pos = rnd(0, s.size());
        int len = rnd(0, s.size()-pos);
        string extra = gen::randStr(rnd(0,6));
        auto part = t.substr(pos,len);
        string sub(part.size(),' ');
        CHECK(part.copy(0,part.size(),sub.data()) == sub.size() && sub == s.substr(pos,len));
        t.erase(pos,len); s.erase(pos,len);
        t.insert(pos,extra.c_str()); s.insert(pos,extra);
        string copy(s.size(),' ');
        CHECK(t.copy(0,t.size(),copy.data()) == s.size() && copy == s);
        if (!s.empty()) {
            int k = rnd(0,s.size()-1);
            CHECK(t[k] == s[k]);
        }
    }
    vector<long long> xs;
    for (int x : gen::randVec(rnd(1,20),-8,8)) xs.push_back(x);
    LiChaoTree tree(xs);
    __int128 value = 17;
    LiChaoTree::Line line{0, 0, -1};
    CHECK(!tree.query(xs[0], value) && value == 17 && !tree.best_line(200, line) && line.id == -1);
    auto lines = gen::randLines(rnd(1,22),-300,300);
    vector<pair<long long,long long>> inserted;
    for (int i = 0; i < (int)lines.size(); ++i) {
        auto [m,b] = lines[i];
        tree.add_line({m,b,i});
        inserted.push_back({m,b});
        long long x = xs[rnd(0,xs.size()-1)];
        CHECK(tree.best_line(x, line) && 0 <= line.id && line.id <= i);
        CHECK((lines[line.id] == pair<long long,long long>{line.m,line.b}));
        CHECK(line.at(x) == brute::maxLineAt(inserted,x));
        CHECK(tree.query(x, value) && value == brute::maxLineAt(inserted,x));
    }
    tree.init({LLONG_MIN,LLONG_MAX});
    tree.add_line({LLONG_MIN,LLONG_MAX,21});
    CHECK(tree.query(LLONG_MIN, value) && value == (__int128(LLONG_MIN)*LLONG_MIN+LLONG_MAX));
    CHECK(tree.query(LLONG_MAX, value) && value == (__int128(LLONG_MIN)*LLONG_MAX+LLONG_MAX));
}

void regressions() {
    basic_binary::Trie binary;
    binary.rm(7);
    binary.insert(5); binary.insert(2); binary.rm(5);
    CHECK(!binary.search(5) && binary.find_max_xor(0) == 2);
    binary.insert(0); binary.insert(0);
    CHECK(binary.mex(0) == 1);
    CHECK(binary.calc(0, -1) == 0);
    int largest_key = (1LL << 31) - 1;
    binary.insert(largest_key);
    CHECK(binary.find_max_xor(0) == largest_key);
    CHECK(binary.calc(0, 1LL << 31) == 4);
    ranked_binary::Trie ranked;
    ranked.insert(1); ranked.insert(0); ranked.insert(0);
    CHECK(ranked.count_xor_leq(0, LLONG_MAX) == 3);
    CHECK(ranked.mex(0) == 2);
    pointer_words::Trie ptr;
    ptr.insert("");
    CHECK(ptr.word_exist(""));
    vector<string> got;
    ptr.auto_complete("{",got);
    CHECK(got.empty());
    ptr.insert("ab{");
    CHECK(!ptr.prefix_exist("ab"));
    ptr.insert("skipdef",4);
    ptr.auto_complete("",got);
    CHECK((got == vector<string>{"","def"}));
    decimal::Trie digits;
    digits.insert_num(-1);
    CHECK(digits.empty());
    digits.insert("001");
    digits.insert_num(1);
    CHECK(digits.count_word("001") == 1 && digits.count_word("1") == 1);
    compress c({8,2,2});
    CHECK(c.idx(5) == -1 && c.mp.size() == 2);
    ostringstream out;
    auto old = cout.rdbuf(out.rdbuf());
    rope_template();
    cout.rdbuf(old);
    CHECK(out.str() == "STHELLOXYZdef\n");
}

void large_tests() {
    int n = 200000;
    vector<long long> xs(n);
    iota(all(xs),0LL);
    LiChaoTree t(xs);
    for (int i = 0; i < n; ++i) t.add_line({2*i,-1LL*i*i,i});
    for (int i = 0; i < n; ++i) {
        LiChaoTree::Line line;
        CHECK(t.best_line(i, line) && line.id == i && line.at(i) == 1LL*i*i);
    }
    t.init(vector<long long>(n, 42));
    CHECK(t.xs.size() == 1 && t.xs.capacity() < 16);
    __int128 absent = 17;
    CHECK(t.tree.size() == 4 && t.tree.capacity() < 32 && !t.query(42, absent) && absent == 17);
    compress ranks(vector<int>(n, 42));
    CHECK(ranks.org.size() == 1 && ranks.org.capacity() < 16 && ranks.idx(42) == 0);

    string word(n, 'a');
    pointer_words::Trie dictionary;
    dictionary.insert(word);
    vector<string> matches;
    dictionary.auto_complete("a", matches);
    CHECK(matches == vector<string>{word});
    auto moved = std::move(dictionary);
    CHECK(moved.word_exist(word));
    moved = pointer_words::Trie();
    CHECK(!moved.prefix_exist("a"));
    dictionary.insert(word);

    PersistentTrie binary(n);
    for (int i = 1; i <= n; ++i) binary.add(i,i);
    CHECK(binary.kth_xor(1,n,0,n-1) == n);
    CHECK(binary.min_xor_element(1,n,n) == n);
}

signed main(signed argc, char** argv) {
    int count = argc > 1 ? atoi(argv[1]) : 3000;
    regressions();
    for (seed = 1; seed <= count; ++seed) {
        gen::rng.seed(seed);
        binary_tests();
        mutable_words<lower::Trie>('a');
        mutable_words<decimal::Trie>('0');
        simple_words();
        persistent_tests();
        order_and_compression();
        rope_and_lines();
    }
    large_tests();
    cout << "PASS " << count << " seeds, " << assertions << " assertions\n";
}
