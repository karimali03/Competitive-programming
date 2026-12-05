#include "preamble.hpp"

#if CASE == 1 || CASE == 2 || CASE == 3
#include "AhoCorasick.cpp"
#elif CASE == 4 || CASE == 5 || CASE == 6
#include "SAM.cpp"
#elif CASE == 7
#include "kmp.cpp"
#elif CASE == 8
#include "Mansher.cpp"
#elif CASE == 9
#include "Hashing/hash.cpp"
#elif CASE == 10 || CASE == 12
#include "Hashing/string hash.cpp"
#elif CASE == 11 || CASE == 13
#include "Hashing/double hash.cpp"
#endif

signed main() {
#if CASE == 1
    AhoCorasick aho;
    string aa = "aa";
    aho.insert(aa, 0);
    aho.build();
    aho.build();
    return aho.bfs_order.size() != 3;
#elif CASE == 2
    AhoCorasick aho;
    string aa = "aa";
    aho.insert(aa, 0);
    aho.build();
    aho.build_failTree();
    return aho.g[1] != vi{2};
#elif CASE == 3
    AhoCorasick aho;
    string empty, text = "a";
    vi len{0};
    vii ans(1);
    aho.insert(empty, 0);
    aho.build();
    aho.search(text, len, ans);
    return ans != vii{{0, 1}};
#elif CASE == 4
    SuffixAutomaton sam("aa");
    sam.build_topology_and_counts();
    return sam.count_occurrences("a") != 2;
#elif CASE == 5
    SuffixAutomaton sam("a");
    sam.extend('a');
    return sam.count_occurrences("a") != 2;
#elif CASE == 6
    SuffixAutomaton sam("a");
    return sam.count_occurrences("") != 2;
#elif CASE == 7
    return prefix_substr("") != vi{1};
#elif CASE == 8
    Manacher m("abba");
    m.s.clear();
    m.build();
    return !m.cnt_start().empty();
#elif CASE == 9
    volatile size_t answer = HASH{}({4, -1});
    (void)answer;
#elif CASE == 10
    INIT();
    return StringHasher("aaaaaaa").get_hash(0, 6) != 868856811;
#elif CASE == 11
    INIT();
    auto hash = DoubleHasher("aaaaaaa").get_hash(0, 6);
    return hash != make_pair(262739636LL, 636996569LL);
#elif CASE == 12
    string s(16, 'z');
    p_pow[0] = inv_p_pow[0] = 1;
    long long expected = 26;
    for (int i = 1; i < (int)s.size(); ++i) {
        p_pow[i] = 1LL * p_pow[i - 1] * P % M;
        expected = (expected + 26LL * p_pow[i]) % M;
    }
    return StringHasher(s).get_hash(0, s.size() - 1) != expected;
#elif CASE == 13
    string s(16, 'z');
    p_pow1[0] = p_pow2[0] = inv_p_pow1[0] = inv_p_pow2[0] = 1;
    pair<long long, long long> expected{26, 26};
    for (int i = 1; i < (int)s.size(); ++i) {
        p_pow1[i] = 1LL * p_pow1[i - 1] * P1 % M1;
        p_pow2[i] = 1LL * p_pow2[i - 1] * P2 % M2;
        expected.first = (expected.first + 26LL * p_pow1[i]) % M1;
        expected.second = (expected.second + 26LL * p_pow2[i]) % M2;
    }
    return DoubleHasher(s).get_hash(0, s.size() - 1) != expected;
#endif
}
