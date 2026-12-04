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

void check_random_tree() {
    int n = gen::rnd(1, 22);
    auto edges = gen::randTree(n);
    if (seed % 5 == 0) edges = gen::relabel(gen::pathTree(n));
    if (seed % 5 == 1) edges = gen::relabel(gen::starTree(n));
    auto weights = gen::randVec(n - 1, 0, 12);
    auto hops = brute::distAll(n, edges);
    auto distance = brute::distAll(n, edges, weights);
    auto [parent, depth] = brute::parentDepth(n, edges);

    CentroidDecomposition tree(n);
    for (size_t i = 0; i < edges.size(); ++i) {
        auto [u, v] = edges[i];
        tree.add_edge(u - 1, v - 1, weights[i]);
    }

    int centers = 0;
    vector<CentroidDecomposition::Visit> branch;
    tree.build([&](int c) {
        ++centers;
        check(!tree.removed[c], "callback sees active centroid");
        for (auto e : tree.graph[c]) {
            tree.collect(c, e, branch);
            check(branch.size() <= tree.component.size() / 2, "centroid balances component");
            for (auto v : branch) {
                check(v.depth == hops[c + 1][v.vertex + 1] &&
                      v.distance == distance[c + 1][v.vertex + 1], "collected distances");
            }
        }
    });
    check(centers == n, "one centroid callback per vertex");

    CentroidPathCounts counts(tree);
    int k = gen::rnd(0, n + 1), lo = gen::rnd(-2, n + 1), hi = gen::rnd(lo, n + 1);
    int max_edges = gen::rnd(0, n + 1);
    long long max_weight = gen::rnd(0, 50);
    long long exact = 0, ranged = 0, close = 0;
    for (int u = 1; u <= n; ++u) for (int v = u + 1; v <= n; ++v) {
        exact += hops[u][v] == k;
        ranged += lo <= hops[u][v] && hops[u][v] <= hi;
        close += hops[u][v] <= max_edges && distance[u][v] <= max_weight;
    }
    check(counts.count_exact(k) == exact, "exact path lengths");
    check(counts.count_range(lo, hi) == ranged, "range path lengths");
    check(counts.count_close(max_edges, max_weight) == close, "two path limits");
    check(counts.count_range(k, k) == exact, "range agrees with exact");
    check(counts.count_exact(k) == exact, "repeat after rebuilding");

    string labels = gen::randStr(n, 'a', seed % 2 ? 'd' : 't');
    vector<long long> pal(n);
    for (int u = 1; u <= n; ++u) for (int v = u; v <= n; ++v) {
        auto path = brute::pathVertices(parent, depth, u, v);
        int mask = 0;
        for (int x : path) mask ^= 1 << (labels[x - 1] - 'a');
        if (__builtin_popcountll(mask) <= 1)
            for (int x : path) ++pal[x - 1];
    }
    CentroidPalindromePaths palindrome(tree);
    check(palindrome.count_through(labels) == pal, "palindromic paths per vertex");

    CentroidNearestMarked nearest(tree);
    CentroidRadiusPaint painter(tree, -3);
    vector<char> marked(n);
    vector<int> color(n, -3);
    for (int u = 0; u < n; ++u) {
        check(!nearest.paths[u].empty() && nearest.paths[u].back().first == u &&
              nearest.paths[u].back().second == 0, "centroid path ends at itself");
        for (auto [c, d] : nearest.paths[u])
            check(d == distance[u + 1][c + 1], "precomputed centroid distance");
    }
    for (int op = 0; op < 35; ++op) {
        int u = gen::rnd(0, n - 1), v = gen::rnd(0, n - 1);
        if (op % 3 == 0) {
            bool on = gen::randBool();
            marked[u] = on;
            nearest.set_marked(u, on);
        } else if (op % 3 == 1) {
            marked[u] ^= 1;
            nearest.toggle(u);
        }
        long long want = -1;
        for (int i = 0; i < n; ++i) if (marked[i]) {
            long long d = distance[v + 1][i + 1];
            want = want == -1 ? d : min(want, d);
        }
        long long got = -2;
        bool found = nearest.nearest(v, got);
        check(found == (want >= 0) && got == (found ? want : -2), "nearest after toggles");

        if (op % 3 != 2) {
            long long radius = gen::rnd(0, 50);
            int c = gen::rnd(0, 7);
            painter.paint(u, radius, c);
            for (int i = 0; i < n; ++i) if (distance[u + 1][i + 1] <= radius) color[i] = c;
        }
        for (int i = 0; i < n; ++i) check(painter.color_at(i) == color[i], "latest radius paint");
    }
}

void samples() {
    CentroidDecomposition fixed_paths(5);
    fixed_paths.add_edge(0, 1);
    fixed_paths.add_edge(1, 2);
    fixed_paths.add_edge(2, 3);
    fixed_paths.add_edge(2, 4);
    CentroidPathCounts paths(fixed_paths);
    check(paths.count_exact(2) == 4, "CSES 2080 sample");
    check(paths.count_range(2, 3) == 6, "CSES 2081 sample");

    CentroidDecomposition marked_tree(10);
    for (auto [u, v] : vector<pair<int,int>>{{1,2}, {1,3}, {2,4}, {1,5},
                                             {1,6}, {4,7}, {7,8}, {5,9}, {1,10}})
        marked_tree.add_edge(u - 1, v - 1);
    CentroidNearestMarked white(marked_tree);
    vector<long long> outputs;
    for (auto [op, v] : vector<pair<int,int>>{{0,6}, {0,6}, {0,6}, {1,3}, {0,1},
                                              {0,1}, {1,3}, {1,10}, {1,4}, {1,6}}) {
        if (op == 0) white.toggle(v - 1);
        else {
            long long distance = -1;
            white.nearest(v - 1, distance);
            outputs.push_back(distance);
        }
    }
    check(outputs == vector<long long>{2, 2, 2, 3, 0}, "SPOJ QTREE5 sample");

    check(CentroidPalindromePaths(fixed_paths).count_through("abcbb") ==
          vector<long long>{1, 3, 4, 3, 3}, "CF 914E first sample");

    CentroidDecomposition paint_tree(5);
    paint_tree.add_edge(0, 1, 30);
    paint_tree.add_edge(0, 2, 50);
    paint_tree.add_edge(2, 3, 70);
    paint_tree.add_edge(2, 4, 60);
    CentroidRadiusPaint paint(paint_tree);
    paint.paint(2, 72, 6);
    check(paint.color_at(4) == 6, "CF Gym 100633D first query");
    paint.paint(3, 60, 5);
    check(paint.color_at(2) == 6 && paint.color_at(1) == 0, "CF Gym 100633D middle queries");
    paint.paint(1, 144, 7);
    check(paint.color_at(3) == 5 && paint.color_at(4) == 7, "CF Gym 100633D last queries");

    CentroidDecomposition close_tree(4);
    close_tree.add_edge(0, 1, 3);
    close_tree.add_edge(0, 2, 4);
    close_tree.add_edge(0, 3, 3);
    check(CentroidPathCounts(close_tree).count_close(4, 6) == 4, "CF 293E first sample");
}

void boundaries() {
    CentroidDecomposition empty(0);
    CentroidPathCounts empty_counts(empty);
    check(empty_counts.count_exact(1) == 0 && empty_counts.count_range(0, 4) == 0 &&
          empty_counts.count_close(2, 0) == 0, "empty tree");
    check(CentroidPalindromePaths(empty).count_through("").empty(), "empty palindrome counts");

    CentroidDecomposition big_weight(3);
    big_weight.add_edge(0, 1, LLONG_MAX);
    big_weight.add_edge(1, 2, 0);
    check(CentroidPathCounts(big_weight).count_close(2, LLONG_MAX) == 3, "max weight cap");
    CentroidNearestMarked near(big_weight);
    near.toggle(0);
    long long d = -1;
    check(near.nearest(0, d) && d == 0, "ignore overflowing detour");
    check(near.nearest(2, d) && d == LLONG_MAX, "max representable distance");
    CentroidRadiusPaint paint(big_weight);
    paint.paint(0, LLONG_MAX, 1);
    paint.paint(2, 0, 2);
    check(paint.color_at(0) == 1 && paint.color_at(1) == 2 && paint.color_at(2) == 2,
          "zero and maximal radius");

    CentroidDecomposition equal(4);
    for (int i = 1; i < 4; ++i) equal.add_edge(0, i);
    CentroidNearestMarked marks(equal);
    marks.toggle(1);
    marks.toggle(2);
    marks.toggle(1);
    check(marks.nearest(0, d) && d == 1, "erase only one equal distance");
    marks.toggle(2);
    check(!marks.nearest(0, d) && d == 1, "empty marks leave output alone");

    const int n = 200000;
    CentroidDecomposition chain(n);
    for (int i = 1; i < n; ++i) chain.add_edge(i - 1, i);
    CentroidPathCounts chain_counts(chain);
    check(chain_counts.count_exact(n / 2) == n / 2, "large chain exact");
    check(chain_counts.count_range(1, n) == 1LL * n * (n - 1) / 2, "large chain range");
    check(chain_counts.count_close(n, n) == 1LL * n * (n - 1) / 2, "large chain two limits");
    auto answers = CentroidPalindromePaths(chain).count_through(string(n, 'a'));
    for (int i = 0; i < n; ++i)
        check(answers[i] == 1LL * (i + 1) * (n - i), "large chain palindrome count");

    CentroidDecomposition star(n);
    for (int i = 1; i < n; ++i) star.add_edge(0, i);
    check(CentroidPathCounts(star).count_range(2, 2) == 1LL * (n - 1) * (n - 2) / 2,
          "large star pairs");

    const int online_n = 100000;
    CentroidDecomposition online(online_n);
    for (int i = 1; i < online_n; ++i) online.add_edge(i - 1, i);
    {
        CentroidNearestMarked marks(online);
        for (int i = 0; i < online_n; i += 7) marks.toggle(i);
        for (int i = 0; i < online_n; i += 997) {
            int expected = i % 7;
            if (i + (7 - i % 7) < online_n) expected = min(expected, 7 - i % 7);
            check(marks.nearest(i, d) && d == expected, "large chain nearest");
        }
    }
    {
        CentroidRadiusPaint paint(online);
        for (int i = 1; i <= online_n; ++i) paint.paint(0, 2 * online_n - i, i);
        check(paint.color_at(online_n - 1) == online_n, "large paint history");
        paint.paint(0, 2 * online_n, -7);
        check(paint.color_at(online_n - 1) == -7, "large history dominance");
    }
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
