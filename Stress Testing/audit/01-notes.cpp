#include <bits/stdc++.h>

namespace reference_generator {
#define main various_generator_entry
#include "../lib/various/gen.cpp"
#undef main
}
namespace reference_brute {
#define main various_brute_entry
#include "../lib/various/brute.cpp"
#undef main
#undef all
}

#define main contest_entry
#include "../../templates/01- Notes/main.cpp"
#undef main
#ifdef NATIVE_INT
#undef int
#endif
#define main stress_entry
#include "../../templates/01- Notes/testing.cpp"
#undef main

long long checks = 0;

void check(bool ok, const char *name) {
    ++checks;
    if (!ok) {
        cerr << "FAIL " << name << " at check " << checks << '\n';
        exit(1);
    }
}

void check_bits(ull x) {
    int first = 64, last = -1, count = 0;
    for (int b = 0; b < 64; ++b) {
        if ((x >> b) & 1) {
            first = min(first, b);
            last = b;
            ++count;
        }
    }
    check(ctz(x) == first && clz(x) == 63 - last && co(x) == count, "bit counts");
}

void check_graph(int n, int m, bool directed) {
    auto edges = rand_graph(n, m, directed);
    check(edges.size() == (size_t)m, "edge count");
    set<pair<int, int>> unique;
    for (auto [u, v] : edges) {
        check(1 <= u && u <= n && 1 <= v && v <= n && u != v, "simple edge");
        check((directed || u < v) && unique.emplace(u, v).second, "canonical edge");
    }
}

signed main() {
    constexpr ull seed = 1196873;
    rng.seed(seed);
    reference_generator::rng.seed(seed);
    static_assert(ctz(0ULL) == 64 && clz(0ULL) == 64);
    check_bits(0);
    check_bits(ULLONG_MAX);
    for (int bit = 0; bit < 64; ++bit) check_bits(1ULL << bit);
    int calls = 0;
    check(ctz(++calls) == 0 && calls == 1, "ctz evaluates once");
    check(clz(++calls) == 62 && calls == 2, "clz evaluates once");

    bool saw_negative = false, saw_positive = false;
    for (int trial = 0; trial < 4000; ++trial) {
        const ull word = reference_generator::rng();
        check_bits(word);

        const ll value = rand_range(LLONG_MIN, LLONG_MAX);
        saw_negative |= value < 0;
        saw_positive |= value > 0;
        const ll low = rand_range(LLONG_MIN, LLONG_MIN + 1);
        check(low == LLONG_MIN || low == LLONG_MIN + 1, "low RNG boundary");
        check(rand_range(LLONG_MAX, LLONG_MAX) == LLONG_MAX, "high singleton");

        auto input = reference_generator::randVec(trial % 65, -1000, 1000);
        TestCase tc{{input.begin(), input.end()}};
        ll expected = reference_brute::maxSubarray(input);
        check(my_solution(tc) == expected && correct_solution(tc) == expected, "maximum subarray");

        const int n = trial % 10;
        const bool directed = word & 1;
        const int possible = n * (n - 1) / (directed ? 1 : 2);
        check_graph(n, word % (possible + 1), directed);
    }
    check(saw_negative && saw_positive, "full-width RNG varies across signs");
    check_graph(150, 150 * 149, true);
    check_graph(150, 150 * 149 / 2, false);
    for (auto [n, m, directed] : vector<tuple<int, int, bool>>{{2, 2, false}, {1, 1, true}, {-1, 0, false}, {1, -1, true}}) {
        bool rejected = false;
        try { rand_graph(n, m, directed); }
        catch (const invalid_argument &) { rejected = true; }
        check(rejected, "invalid graph rejected");
    }

    TestCase empty, zeros{{0, 0}}, negative{{-5, -2, -9}}, large{vector<int>(500000, 1)};
    check(my_solution(empty) == LLONG_MIN && my_solution(zeros) == 0 && my_solution(negative) == -2, "subarray boundaries");
    check(my_solution(large) == 500000, "large subarray input");
    auto permutation = rand_permutation(200000);
    sort(all(permutation));
    check(permutation.size() == 200000, "permutation size");
    for (size_t i = 0; i < permutation.size(); ++i)
        check(permutation[i] == (int)i + 1, "permutation witness");
    auto s = rand_string(4096);
    check(s.size() == 4096 && all_of(all(s), [](char c) { return 'a' <= c && c <= 'z'; }), "string alphabet");

    cout << "PASS 4000 deterministic trials, " << checks << " checks\n";
}
