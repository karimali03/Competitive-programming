#include <bits/stdc++.h>
using namespace std;

namespace gen {
#define main tree_generator_main
#include "../lib/trees/gen.cpp"
#undef main
}
namespace brute {
#define main tree_brute_main
#include "../lib/trees/brute.cpp"
#undef main
}

#include "centroid-preamble.hpp"
#include "../../templates/11- Trees/Centroid/Path Counts.cpp"
#include "../../templates/11- Trees/Centroid/Nearest Marked.cpp"
#include "../../templates/11- Trees/Centroid/Radius Paint.cpp"
#include "../../templates/11- Trees/Centroid/Palindrome Paths.cpp"

long long seed = 0, checks = 0;

void check(bool ok, const char* name) {
    ++checks;
    if (ok) return;
    cerr << "FAIL seed=" << seed << " check=" << name << '\n';
    exit(1);
}

int centers;
vector<vector<long long>> hops, distance_by_weight;

void check_centroid(int c) {
    ++centers;
    check(!removed[c], "callback sees active centroid");
    for (auto [v, w] : centroid_adj[c]) {
        collect_branch(c, v, w);
        check(branch_size <= component_size / 2, "centroid balances component");
        for (int i = 0; i < branch_size; ++i) {
            int u = branch_vertex[i];
            check(branch_depth[i] == hops[c + 1][u + 1] &&
                  branch_distance[i] == distance_by_weight[c + 1][u + 1], "collected distances");
        }
    }
}

void check_random_tree() {
    int n = gen::rnd(1, 22);
    auto edges = gen::randTree(n);
    if (seed % 5 == 0) edges = gen::relabel(gen::pathTree(n));
    if (seed % 5 == 1) edges = gen::relabel(gen::starTree(n));
    auto weights = gen::randVec(n - 1, 0, 12);
    hops = brute::distAll(n, edges);
    distance_by_weight = brute::distAll(n, edges, weights);
    auto [parent, depth] = brute::parentDepth(n, edges);

    init_centroid(n);
    for (size_t i = 0; i < edges.size(); ++i) {
        auto [u, v] = edges[i];
        add_centroid_edge(u - 1, v - 1, weights[i]);
    }

    centers = 0;
    build_centroid(check_centroid);
    check(centers == n, "one centroid callback per vertex");

    int k = gen::rnd(0, n + 1), lo = gen::rnd(-2, n + 1), hi = gen::rnd(lo, n + 1);
    int max_edges = gen::rnd(0, n + 1);
    long long max_weight = gen::rnd(0, 50);
    long long exact = 0, ranged = 0, close = 0;
    for (int u = 1; u <= n; ++u) for (int v = u + 1; v <= n; ++v) {
        exact += hops[u][v] == k;
        ranged += lo <= hops[u][v] && hops[u][v] <= hi;
        close += hops[u][v] <= max_edges && distance_by_weight[u][v] <= max_weight;
    }
    check(count_exact(k) == exact, "exact path lengths");
    check(count_range(lo, hi) == ranged, "range path lengths");
    check(count_close(max_edges, max_weight) == close, "two path limits");
    check(count_range(k, k) == exact, "range agrees with exact");
    check(count_exact(k) == exact, "repeat after rebuilding");

    string labels = gen::randStr(n, 'a', seed % 2 ? 'd' : 't');
    vector<long long> pal(n);
    for (int u = 1; u <= n; ++u) for (int v = u; v <= n; ++v) {
        auto path = brute::pathVertices(parent, depth, u, v);
        int mask = 0;
        for (int x : path) mask ^= 1 << (labels[x - 1] - 'a');
        if (__builtin_popcountll(mask) <= 1)
            for (int x : path) ++pal[x - 1];
    }
    check(count_through(labels) == pal, "palindromic paths per vertex");

    build_centroid_paths();
    init_nearest_marked();
    init_radius_paint(-3);
    vector<char> marked(n);
    vector<int> color(n, -3);
    for (int u = 0; u < n; ++u) {
        check(!centroid_paths[u].empty() && centroid_paths[u].back().first == u &&
              centroid_paths[u].back().second == 0, "centroid path ends at itself");
        for (auto [c, d] : centroid_paths[u])
            check(d == distance_by_weight[u + 1][c + 1], "precomputed centroid distance");
    }
    for (int op = 0; op < 35; ++op) {
        int u = gen::rnd(0, n - 1), v = gen::rnd(0, n - 1);
        if (op % 3 == 0) {
            bool on = gen::randBool();
            marked[u] = on;
            set_marked(u, on);
        } else if (op % 3 == 1) {
            marked[u] ^= 1;
            toggle_marked(u);
        }
        long long want = -1;
        for (int i = 0; i < n; ++i) if (marked[i]) {
            long long d = distance_by_weight[v + 1][i + 1];
            want = want == -1 ? d : min(want, d);
        }
        long long got = -2;
        bool found = nearest_marked(v, got);
        check(found == (want >= 0) && got == (found ? want : -2), "nearest after toggles");

        if (op % 3 != 2) {
            long long radius = gen::rnd(0, 50);
            int c = gen::rnd(0, 7);
            paint_ball(u, radius, c);
            for (int i = 0; i < n; ++i) if (distance_by_weight[u + 1][i + 1] <= radius) color[i] = c;
        }
        for (int i = 0; i < n; ++i) check(color_at(i) == color[i], "latest radius paint");
    }
}

void samples() {
    init_centroid(5);
    add_centroid_edge(0, 1);
    add_centroid_edge(1, 2);
    add_centroid_edge(2, 3);
    add_centroid_edge(2, 4);
    check(count_exact(2) == 4, "CSES 2080 sample");
    check(count_range(2, 3) == 6, "CSES 2081 sample");

    check(count_through("abcbb") ==
          vector<long long>{1, 3, 4, 3, 3}, "CF 914E first sample");

    init_centroid(10);
    for (auto [u, v] : vector<pair<int,int>>{{1,2}, {1,3}, {2,4}, {1,5},
                                             {1,6}, {4,7}, {7,8}, {5,9}, {1,10}})
        add_centroid_edge(u - 1, v - 1);
    build_centroid_paths();
    init_nearest_marked();
    vector<long long> outputs;
    for (auto [op, v] : vector<pair<int,int>>{{0,6}, {0,6}, {0,6}, {1,3}, {0,1},
                                              {0,1}, {1,3}, {1,10}, {1,4}, {1,6}}) {
        if (op == 0) toggle_marked(v - 1);
        else {
            long long distance = -1;
            nearest_marked(v - 1, distance);
            outputs.push_back(distance);
        }
    }
    check(outputs == vector<long long>{2, 2, 2, 3, 0}, "SPOJ QTREE5 sample");

    init_centroid(5);
    add_centroid_edge(0, 1, 30);
    add_centroid_edge(0, 2, 50);
    add_centroid_edge(2, 3, 70);
    add_centroid_edge(2, 4, 60);
    build_centroid_paths();
    init_radius_paint();
    paint_ball(2, 72, 6);
    check(color_at(4) == 6, "CF Gym 100633D first query");
    paint_ball(3, 60, 5);
    check(color_at(2) == 6 && color_at(1) == 0, "CF Gym 100633D middle queries");
    paint_ball(1, 144, 7);
    check(color_at(3) == 5 && color_at(4) == 7, "CF Gym 100633D last queries");

    init_centroid(4);
    add_centroid_edge(0, 1, 3);
    add_centroid_edge(0, 2, 4);
    add_centroid_edge(0, 3, 3);
    check(count_close(4, 6) == 4, "CF 293E first sample");
}

void boundaries() {
    init_centroid(0);
    check(count_exact(1) == 0 && count_range(0, 4) == 0 &&
          count_close(2, 0) == 0, "empty tree");
    check(count_through("").empty(), "empty palindrome counts");

    init_centroid(3);
    add_centroid_edge(0, 1, LLONG_MAX);
    add_centroid_edge(1, 2, 0);
    check(count_close(2, LLONG_MAX) == 3, "max weight cap");
    build_centroid_paths();
    init_nearest_marked();
    toggle_marked(0);
    long long d = -1;
    check(nearest_marked(0, d) && d == 0, "ignore overflowing detour");
    check(nearest_marked(2, d) && d == LLONG_MAX, "max representable distance");
    init_radius_paint();
    paint_ball(0, LLONG_MAX, 1);
    paint_ball(2, 0, 2);
    check(color_at(0) == 1 && color_at(1) == 2 && color_at(2) == 2,
          "zero and maximal radius");

    init_centroid(4);
    for (int i = 1; i < 4; ++i) add_centroid_edge(0, i);
    build_centroid_paths();
    init_nearest_marked();
    toggle_marked(1);
    toggle_marked(2);
    toggle_marked(1);
    check(nearest_marked(0, d) && d == 1, "erase only one equal distance");
    toggle_marked(2);
    check(!nearest_marked(0, d) && d == 1, "empty marks leave output alone");

    const int n = 200000;
    init_centroid(n);
    for (int i = 1; i < n; ++i) add_centroid_edge(i - 1, i);
    check(count_exact(n / 2) == n / 2, "large chain exact");
    check(count_range(1, n) == 1LL * n * (n - 1) / 2, "large chain range");
    check(count_close(n, n) == 1LL * n * (n - 1) / 2, "large chain two limits");
    auto answers = count_through(string(n, 'a'));
    for (int i = 0; i < n; ++i)
        check(answers[i] == 1LL * (i + 1) * (n - i), "large chain palindrome count");

    init_centroid(n);
    for (int i = 1; i < n; ++i) add_centroid_edge(0, i);
    check(count_range(2, 2) == 1LL * (n - 1) * (n - 2) / 2,
          "large star pairs");

    const int online_n = 100000;
    init_centroid(online_n);
    for (int i = 1; i < online_n; ++i) add_centroid_edge(i - 1, i);
    build_centroid_paths();
    init_nearest_marked();
    for (int i = 0; i < online_n; i += 7) toggle_marked(i);
    for (int i = 0; i < online_n; i += 997) {
        int expected = i % 7;
        if (i + (7 - i % 7) < online_n) expected = min(expected, 7 - i % 7);
        check(nearest_marked(i, d) && d == expected, "large chain nearest");
    }

    init_radius_paint();
    for (int i = 1; i <= online_n; ++i) paint_ball(0, 2 * online_n - i, i);
    check(color_at(online_n - 1) == online_n, "large paint history");
    paint_ball(0, 2 * online_n, -7);
    check(color_at(online_n - 1) == -7, "large history dominance");
}

signed main(signed argc, char** argv) {
    int seeds = argc > 1 ? stoi(argv[1]) : 2000;
    samples();
    boundaries();
    for (seed = 1; seed <= seeds; ++seed) {
        gen::rng.seed(seed);
        check_random_tree();
    }
    cout << "PASS " << seeds << " seeds, " << checks << " checks, samples and large cases\n";
}
