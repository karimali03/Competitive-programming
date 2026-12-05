#include <bits/stdc++.h>
using namespace std;

namespace oracle {
#define main generator_demo
#include "../lib/strings/gen.cpp"
#undef main
#define main brute_demo
#include "../lib/strings/brute.cpp"
#undef main
}

#include "preamble.hpp"

#include "../../templates/10- String Processing/AhoCorasick.cpp"
#include "../../templates/10- String Processing/Mansher.cpp"
#include "../../templates/10- String Processing/SAM.cpp"
#include "../../templates/10- String Processing/Suffix Array.cpp"
#include "../../templates/10- String Processing/Z Function.cpp"
#include "../../templates/10- String Processing/kmp.cpp"
#include "../../templates/10- String Processing/perodic string.cpp"
#include "../../templates/10- String Processing/Hashing/gp hash.cpp"

namespace single {
#include "../../templates/10- String Processing/Hashing/string hash.cpp"
}
namespace dual {
#include "../../templates/10- String Processing/Hashing/double hash.cpp"
}
namespace full {
#include "../../templates/10- String Processing/Hashing/hash.cpp"
}
namespace multiset_hash {
#include "../../templates/10- String Processing/Hashing/multiset hashing.cpp"
}
namespace xor_hash {
#include "../../templates/10- String Processing/Hashing/xor hashing.cpp"
}

long long seed, checks;
void check(bool pass, const string &label) {
    ++checks;
    if (!pass) {
        cerr << "seed " << seed << " " << label << '\n';
        exit(1);
    }
}

template<class A, class B>
bool same_vector(const vector<A> &a, const vector<B> &b) {
    return equal(a.begin(), a.end(), b.begin(), b.end());
}

void check_periods(const string &s, const vi &pi) {
    vi periods;
    for (int p = 1; p <= (int)s.size(); ++p)
        if (s.compare(0, s.size() - p, s, p, s.size() - p) == 0) periods.push_back(p);
    auto periodic = find_if(periods.begin(), periods.end(),
                            [&](int p) { return s.size() % p == 0; });
    check(string_periods(pi) == periods, "all periods");
    check(minimum_period(pi) == oracle::smallestPeriod(s), "shortest period");
    check(repeating_block_length(pi) == (periodic == periods.end() ? 0 : *periodic),
          "whole repetitions");
}

void check_matching_and_suffixes(const string &s, const string &p) {
    auto pi = prefix_function(s);
    check(same_vector(pi, oracle::prefixFunc(s)), "prefix function");
    check(same_vector(z_function(s), oracle::zFunc(s)), "Z function");
    check(same_vector(find_substr(p, s), oracle::occurrences(s, p)), "KMP match starts");
    auto counts = prefix_substr(s);
    for (int len = 0; len <= (int)s.size(); ++len)
        check(counts[len] == (int)oracle::occurrences(s, s.substr(0, len)).size(), "prefix counts");
    check(count_different_substrings(s) == oracle::distinctSubstrings(s), "KMP distinct");
    check_periods(s, pi);

    auto sa = build_suffix_array(s);
    auto expected_sa = oracle::suffixArray(s);
    check(same_vector(sa, expected_sa), "suffix starts and order");
    check(same_vector(build_lcp_array(s, sa), oracle::lcpArray(s, expected_sa)), "adjacent LCP");
}

void check_automaton(const string &p) {
    auto transitions = prefix_function_automaton(p);
    for (int state = 0; state <= (int)p.size(); ++state) {
        for (int c = 0; c < 26; ++c) {
            string next = p.substr(0, state) + char('a' + c);
            int len = min((int)p.size(), (int)next.size());
            while (len && next.compare(next.size() - len, len, p, 0, len) != 0) --len;
            check(transitions[state][c] == len, "KMP automaton transition");
        }
    }
}

void check_palindromes(const string &s) {
    Manacher m(s);
    vi starts(s.size()), ends(s.size());
    for (int l = 0; l < (int)s.size(); ++l) {
        check(m.is_pal(l, l - 1), "empty palindrome");
        for (int r = l; r < (int)s.size(); ++r) {
            bool yes = oracle::isPal(s.substr(l, r - l + 1));
            check(m.is_pal(l, r) == yes, "palindrome interval");
            starts[l] += yes;
            ends[r] += yes;
        }
    }
    check(m.is_pal(s.size(), (int)s.size() - 1), "empty palindrome at final boundary");
    check(m.cnt_start() == starts && m.cnt_end() == ends, "palindromes per endpoint");
    check(m.count_palindromes() == oracle::countPals(s), "total palindromes");
    auto best = oracle::longestPal(s);
    auto got = m.longest_palindrome();
    check(got.first == best.first && got.second == best.second, "longest palindrome witness");
    m.s.clear();
    m.build();
    check(m.cnt_start().empty() && m.count_palindromes() == 0, "Manacher rebuild after clear");
}

void check_sam(const string &s, const string &t, const vector<string> &patterns) {
    SuffixAutomaton sam(s.substr(0, s.size()/2));
    for (size_t i = s.size()/2; i < s.size(); ++i) sam.extend(s[i]);
    for (int retry = 0; retry < 2; ++retry) {
        for (const auto &p : patterns) {
            auto expected = oracle::occurrences(s, p);
            int first = expected.empty() ? -1 : expected.front();
            check(sam.contains(p) == !expected.empty(), "SAM containment");
            check(sam.count_occurrences(p) == (int)expected.size(), "SAM occurrences");
            check(sam.first_occurrence_start(p) == first, "SAM occurrence witness");
        }
        sam.build_topology_and_counts();
    }
    check(sam.count_distinct_substrings() == oracle::distinctSubstrings(s), "SAM distinct");
    string common = sam.longest_common_substring(t);
    check(common.size() == (size_t)oracle::longestCommonSubstring(s, t)
          && s.find(common) != string::npos && t.find(common) != string::npos,
          "longest common substring witness");
    string repeated = sam.longest_repeated_substring(s);
    check(repeated.size() == (size_t)oracle::longestRepeated(s)
          && (repeated.empty() || oracle::occurrences(s, repeated).size() >= 2),
          "longest repeated substring witness");
}

void check_aho(const string &s, const string &t, const vector<string> &patterns) {
    AhoCorasick aho;
    vi lengths;
    for (int id = 0; id < (int)patterns.size(); ++id) {
        aho.insert(patterns[id], id);
        lengths.push_back(patterns[id].size());
    }
    aho.build();
    aho.build();
    aho.build_failTree();
    auto first_in = aho.in;
    aho.build_failTree();
    check(first_in == aho.in, "failure tree rebuild");
    for (int v = 0; v < (int)aho.trie.size(); ++v) {
        for (int u = 0; u < (int)aho.trie.size(); ++u) {
            int cur = v;
            while (cur && cur != u) cur = aho.trie[cur].fail;
            bool expect = cur == u;
            check((aho.in[u] <= aho.in[v] && aho.in[v] <= aho.out[u]) == expect,
                  "failure chain Euler interval");
        }
    }
    for (const string *text : {&s, &t, &s}) {
        vii all_pos(patterns.size());
        aho.search(*text, lengths, all_pos);
        auto by_pattern = aho.occurrence_counts(*text, patterns.size());
        long long total = 0;
        for (int i = 0; i < (int)patterns.size(); ++i) {
            auto starts = oracle::occurrences(*text, patterns[i]);
            check(same_vector(all_pos[i], starts), "Aho occurrence witnesses");
            check(by_pattern[i] == (long long)starts.size(), "Aho per-pattern counts");
            total += starts.size();
        }
        check(aho.search(*text) == total, "Aho total");
    }
}

long long naive_hash(const string &s, long long base, long long mod) {
    long long result = 0;
    for (auto it = s.rbegin(); it != s.rend(); ++it)
        result = (result * base + (*it - 'a' + 1)) % mod;
    return result;
}

void check_hashes(const string &s) {
    single::StringHasher single_hash(s);
    dual::DoubleHasher double_hash(s);
    check(full::compute_hash(s) == naive_hash(s, 31, 1000000009), "whole string hash");
    for (int l = 0; l <= (int)s.size(); ++l) {
        for (int r = l - 1; r < (int)s.size(); ++r) {
            string part = s.substr(l, r - l + 1);
            check(single_hash.get_hash(l, r) == naive_hash(part, single::P, single::M), "single hash");
            check(double_hash.get_hash(l, r) == make_pair(naive_hash(part, dual::P1, dual::M1),
                                                          naive_hash(part, dual::P2, dual::M2)),
                  "double hash");
        }
    }

    vi v;
    for (size_t i = 0; i < s.size(); ++i) v.push_back(oracle::rnd(-4, 4));
    multiset_hash::MultisetHashing sum_hash(v);
    xor_hash::XorHashing parity_hash(v);
    for (int l = 0; l <= (int)v.size(); ++l) {
        long long direct_sum = 0, direct_xor = 0;
        for (int r = l - 1; r < (int)v.size(); ++r) {
            if (r >= l) {
                direct_sum = (direct_sum + multiset_hash::get(v[r])) % multiset_hash::MOD;
                direct_xor ^= xor_hash::get(v[r]);
            }
            check(sum_hash.get_hash(l, r) == direct_sum, "sum hash");
            check(parity_hash.get_hash(l, r) == direct_xor, "XOR hash");
        }
    }
    reverse(v.begin(), v.end());
    check(multiset_hash::MultisetHashing(v).get_hash(0, (int)v.size()-1)
          == sum_hash.get_hash(0, (int)v.size()-1), "multiset permutation");
    v.insert(v.end(), {-23, -23});
    check(xor_hash::XorHashing(v).get_hash(0, (int)v.size()-1)
          == parity_hash.get_hash(0, (int)v.size()-3), "parity cancels pairs");
}

void check_hash_tables() {
    gp_hash_table<pair<int,int>, int, PairHash> table;
    unordered_set<pair<int,int>, full::HASH> set;
    map<pair<int,int>, int> expected;
    for (int i = 0; i < 30; ++i) {
        pair<int,int> key{oracle::rnd(-3, 3), oracle::rnd(-3, 3)};
        if (oracle::randBool()) {
            table[key] = expected[key] = i;
            set.insert(key);
        } else {
            table.erase(key);
            expected.erase(key);
            set.erase(key);
        }
        check(table.size() == expected.size() && set.size() == expected.size(), "hash table size");
        for (const auto &kv : expected) {
            auto it = table.find(kv.first);
            check(it != table.end() && it->second == kv.second && set.count(kv.first),
                  "hash table key/value");
        }
    }
    gp_hash_table<uint64_t, int, CustomHash> int_table;
    int_table[0] = int_table[UINT64_MAX] = 1;
    check(int_table.size() == 2 && int_table[0] == 1 && int_table[UINT64_MAX] == 1,
          "custom integer hash");
}

void check_large() {
    const int n = 200000;
    string s(n, 'a');
    {
        AhoCorasick aho;
        aho.insert(s, 0);
        aho.insert("a", 1);
        aho.build();
        aho.build_failTree();
        check(aho.occurrence_counts(s, 2) == vector<long long>{1, n}, "large Aho");
        check(aho.out[1] == n, "deep failure tree");
    }
    {
        SuffixAutomaton sam(s);
        check(sam.count_occurrences("a") == n && sam.count_distinct_substrings() == n, "large SAM");
        check(sam.longest_repeated_substring(s).size() == (size_t)n-1, "large repeated witness");
    }
    auto sa = build_suffix_array(s);
    auto lcp = build_lcp_array(s, sa);
    for (int i = 0; i < n; ++i)
        check(sa[i] == n - 1 - i && lcp[i] == i, "repeated suffix order and LCP");
    Manacher man(s);
    check(man.count_palindromes() == 1LL*n*(n+1)/2, "large palindrome count");
    check(man.longest_palindrome() == make_pair((int)0, n), "large palindrome witness");
    {
        string single_limit(single::MAXN, 'z');
        single::StringHasher hash(single_limit);
        single::INIT();
        check(hash.get_hash(single::MAXN-3, single::MAXN-1) == naive_hash("zzz", single::P, single::M),
              "single hash capacity");
    }
    {
        string double_limit(dual::MAXN, 'z');
        dual::DoubleHasher hash(double_limit);
        dual::INIT();
        check(hash.get_hash(dual::MAXN-3, dual::MAXN-1) == make_pair(naive_hash("zzz", dual::P1, dual::M1),
                                                                  naive_hash("zzz", dual::P2, dual::M2)),
              "double hash capacity");
    }
}

signed main(int32_t argc, char **argv) {
    int trials = argc > 1 ? atoll(argv[1]) : 4000;
    long long first = argc > 2 ? atoll(argv[2]) : 1;
    multiset_hash::BASE = 314'159'269;
    xor_hash::rng.seed(271828);
    for (seed = first; seed < first + trials; ++seed) {
        oracle::rng.seed(seed);
        int n = oracle::rnd(0, 24);
        string s;
        switch (seed % 4) {
            case 0: {
                int block = oracle::rnd(1, 4), mutations = oracle::rnd(0, 2);
                s = oracle::periodicStr(n, block, mutations);
                break;
            }
            case 1: s = oracle::fibStr(n); break;
            case 2: s = oracle::randPalindrome(n, 'a', 'c'); break;
            default: s = oracle::randStr(n, 'a', 'z'); break;
        }
        string t = oracle::randStr(oracle::rnd(0, 24), 'a', 'c');
        string p = seed % 2 ? oracle::randSubstr(s, oracle::rnd(0, n)) : oracle::randStr(oracle::rnd(0, 7));
        auto patterns = oracle::randPatterns(oracle::rnd(0, 5), 5, 'a', 'c');
        patterns.insert(patterns.end(), {p, p, "", s});
        check_matching_and_suffixes(s, p);
        check_automaton(p);
        check_palindromes(s);
        check_sam(s, t, patterns);
        check_aho(s, t, patterns);
        check_hashes(s);
        check_hash_tables();
    }
    string bytes{'\0', char(255), char(128), '\0', '#', 'a', char(255)};
    check_matching_and_suffixes(bytes, string{'\0', char(255)});
    check_palindromes(bytes);
    auto anti = oracle::antiHash64();
    check_matching_and_suffixes(anti.first.substr(0, 30), anti.second.substr(0, 4));
    check_large();
    cout << "PASS " << trials << " random seeds, " << checks << " checks, and large cases\n";
}
