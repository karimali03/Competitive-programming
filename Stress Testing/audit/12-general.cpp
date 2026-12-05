#include <bits/stdc++.h>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#define main generator_example
namespace gen {
#include "../lib/various/gen.cpp"
}
#undef main
#define main various_brute_example
namespace various {
#include "../lib/various/brute.cpp"
}
#undef main
#define main graph_brute_example
namespace graph {
#include "../lib/graph/brute.cpp"
}
#undef main
#pragma GCC diagnostic pop
#undef all

#include "acpc-preamble.hpp"
#include "../../templates/12- general ideas/chain partition.cpp"
#include "../../templates/12- general ideas/directional adjustment.cpp"

long long seed = 0, assertions = 0;

void check(bool ok, const char *statement) {
    ++assertions;
    if (!ok) {
        cerr << "seed=" << seed << " failed " << statement << '\n';
        exit(1);
    }
}
#define CHECK(test) check((test), #test)

int brute_chain_count(const vector<int> &a, bool strict) {
    int n = a.size(), masks = 1 << n;
    vector<int> dp(masks, n + 1);
    dp[0] = 0;
    for (int mask = 1; mask < masks; mask++) {
        for (int part = mask; part; part = (part - 1) & mask) {
            if (!(part & (mask & -mask))) continue;
            int last = -1;
            bool ok = true;
            for (int i = 0; i < n; i++) if (part >> i & 1) {
                if (last != -1 && (strict ? a[last] >= a[i] : a[last] > a[i])) ok = false;
                last = i;
            }
            if (ok) dp[mask] = min(dp[mask], 1 + dp[mask ^ part]);
        }
    }
    return dp.back();
}

void check_partition(const vector<int> &a, bool strict, int expected) {
    auto chains = chain_partition(a, strict);
    CHECK(chains.size() == size_t(expected));
    vector<bool> seen(a.size(), false);
    for (const auto &chain : chains) {
        CHECK(!chain.empty());
        for (size_t k = 0; k < chain.size(); k++) {
            int i = chain[k];
            CHECK(0 <= i && i < (int)a.size() && !seen[i]);
            seen[i] = true;
            if (k > 0) {
                int j = chain[k - 1];
                CHECK(j < i && (strict ? a[j] < a[i] : a[j] <= a[i]));
            }
        }
    }
    CHECK(find(seen.begin(), seen.end(), false) == seen.end());
}

// Bounded small-instance oracle. Enumerate each possible adjacent value pair.
long long brute_adjustment(const vector<long long> &a, long long step, bool up) {
    if (a.empty()) return 0;
    long long slack = (long long)a.size() * abs(step);
    long long lo = *min_element(all(a)) - slack;
    long long hi = *max_element(all(a)) + slack;
    const long long INF = LLONG_MAX / 2;
    vector<long long> dp(hi - lo + 1, INF);
    for (long long x = lo; x <= hi; x++)
        if (up ? x >= a[0] : x <= a[0]) dp[x - lo] = abs(x - a[0]);
    for (size_t i = 1; i < a.size(); i++) {
        vector<long long> next(hi - lo + 1, INF);
        for (long long x = lo; x <= hi; x++) {
            if (up ? x < a[i] : x > a[i]) continue;
            for (long long y = lo; y <= hi; y++) {
                if (up ? x < y + step : x > y + step) continue;
                if (dp[y - lo] < INF)
                    next[x - lo] = min(next[x - lo], dp[y - lo] + abs(x - a[i]));
            }
        }
        dp.swap(next);
    }
    return *min_element(all(dp));
}

void check_adjustment(const vector<long long> &a, long long step, bool up) {
    DirectionalAdjustment got;
    CHECK(up ? increase_for_min_rise(a, step, got) : decrease_for_max_rise(a, step, got));
    CHECK(got.values.size() == a.size());
    CHECK(got.cost == brute_adjustment(a, step, up));
    __int128 sum = 0;
    for (size_t i = 0; i < a.size(); i++) {
        long long x = got.values[i];
        CHECK(up ? x >= a[i] : x <= a[i]);
        sum += abs(x - a[i]);
        if (i) CHECK(up ? x >= got.values[i-1] + step : x <= got.values[i-1] + step);
    }
    CHECK(sum == got.cost);
}

void check_grid() {
    vector<pair<int,int>> points;
    for (int n = gen::rnd(0, 8); n--;)
        points.push_back({gen::rnd(-2, 2), gen::rnd(-2, 2)});
    sort(all(points), [](auto a, auto b) {
        if (a.first != b.first) return a.first < b.first;
        return a.second > b.second;
    });
    int width = 0, n = points.size();
    for (int mask = 0; mask < (1 << n); mask++) {
        bool incomparable = true;
        for (int i = 0; i < n; i++) if (mask >> i & 1) {
            for (int j = i + 1; j < n; j++) if (mask >> j & 1) {
                if (points[i].first < points[j].first && points[i].second < points[j].second)
                    incomparable = false;
            }
        }
        if (incomparable) width = max(width, (int)__builtin_popcountll(mask));
    }
    vector<int> y;
    for (auto p : points) y.push_back(p.second);
    check_partition(y, true, width);
    for (const auto &chain : chain_partition(y))
        for (size_t i = 1; i < chain.size(); i++)
            CHECK(points[chain[i-1]].first < points[chain[i]].first);
}

void check_boundary_cases() {
    check_partition({numeric_limits<int>::min(), numeric_limits<int>::min(),
                     numeric_limits<int>::max()}, true, 2);
    check_partition({numeric_limits<int>::min(), numeric_limits<int>::min(),
                     numeric_limits<int>::max()}, false, 1);
    DirectionalAdjustment result;
    CHECK(decrease_for_max_rise({LLONG_MAX, LLONG_MAX}, 1, result) && result.cost == 0);
    CHECK(increase_for_min_rise({LLONG_MIN, LLONG_MIN}, -1, result) && result.cost == 0);
    CHECK(!decrease_for_max_rise({LLONG_MIN, 0}, -1, result) && result.cost == 0);
    CHECK(!increase_for_min_rise({LLONG_MAX, 0}, 1, result) && result.values.back() == LLONG_MIN);
    CHECK(decrease_for_max_rise({LLONG_MIN, LLONG_MAX}, 0, result) && result.values[1] == LLONG_MIN);
    CHECK(result.cost == (__int128)LLONG_MAX - LLONG_MIN);
    CHECK(increase_for_min_rise({LLONG_MAX, LLONG_MIN}, 0, result) && result.values[1] == LLONG_MAX);
    CHECK(result.cost == (__int128)LLONG_MAX - LLONG_MIN);

    using P = pair<int32_t,int32_t>;
    vector<P> edges{{1,3},{2,3},{3,4},{3,5}}, direct, closure;
    auto reach = graph::reach(5, edges);
    for (auto [u,v] : edges) direct.push_back({u,5+v});
    for (int32_t u = 1; u <= 5; u++)
        for (int32_t v = 1; v <= 5; v++)
            if (u != v && reach[u][v]) closure.push_back({u,5+v});
    CHECK(5 - graph::maxMatching(10, direct) == 3);
    CHECK(5 - graph::maxMatching(10, closure) == 2);

    int n = 200000;
    vector<int> a(n);
    iota(a.rbegin(), a.rend(), 0);
    check_partition(a, true, n);
    vector<long long> flat(n, 2000000);
    CHECK(decrease_for_max_rise(flat, -10, result) &&
          result.values.back() == 10 && result.cost == (__int128)5*n*(n-1));
}

signed main() {
    check_boundary_cases();
    for (seed = 1; seed <= 4000; seed++) {
        gen::rng.seed(seed);
        auto v = gen::randSeq(gen::rnd(0, 8), 5);
        vector<int> a(all(v));
        for (bool strict : {false, true}) {
            int optimum = brute_chain_count(a, strict);
            reverse(all(v));
            CHECK(optimum == various::lisBrute(v, strict));
            reverse(all(v));
            check_partition(a, strict, optimum);
        }
        auto small = gen::randVec(gen::rnd(0, 7), -4, 4);
        vector<long long> values(all(small));
        long long step = gen::rnd(-2, 2);
        check_adjustment(values, step, false);
        check_adjustment(values, step, true);
        check_grid();
    }
    cout << "PASS 4000 seeds and capacity cases, " << assertions << " assertions\n";
}
