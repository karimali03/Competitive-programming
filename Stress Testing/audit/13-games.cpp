#include <bits/stdc++.h>
using namespace std;

namespace game_gen {
#define main generator_main
#include "../lib/game-theory/gen.cpp"
#undef main
}

namespace game_brute {
#define main brute_main
#include "../lib/game-theory/brute.cpp"
#undef main
}

using SmallGameVector = game_gen::vi;
#include "preamble.hpp"
#include "../../templates/13 - Game Theory/Sprague-Grundy.cpp"
#include "../../templates/13 - Game Theory/Nim.cpp"
#include "../../templates/13 - Game Theory/Strategy-Stealing Argument.cpp"

uint64_t seed;
long long checks;

void check(bool ok, const char* label) {
    ++checks;
    if (!ok) {
        cerr << "FAIL seed=" << seed << " check=" << label << '\n';
        exit(1);
    }
}

// Explore the product game directly. Each move changes only one token.
bool brute_tokens(const vector<vector<int>>& adj, vector<int> state,
                  map<vector<int>,bool>& memo) {
    sort(state.begin(), state.end());
    auto found = memo.find(state);
    if (found != memo.end()) return found->second;
    for (int i = 0; i < (int)state.size(); ++i) {
        auto next = state;
        for (int v : adj[state[i]]) {
            next[i] = v;
            if (!brute_tokens(adj, next, memo)) return memo[state] = true;
        }
    }
    return memo[state] = false;
}

void check_nim(const SmallGameVector& small, bool misere) {
    auto sorted = small;
    sort(sorted.begin(), sorted.end());
    game_brute::misere = misere;
    game_brute::memoV.clear();
    vector<uint64_t> piles(small.begin(), small.end());
    auto result = nim(piles, misere);
    check(result.winning == game_brute::winV(sorted), "Nim result");
    bool terminal = sorted.empty() || sorted.back() == 0;
    check(result.has_move == (result.winning && !terminal), "Nim witness presence");
    if (result.has_move) {
        auto [i, next] = result.move;
        check(0 <= i && i < (int)small.size(), "Nim witness pile");
        check(next < piles[i], "Nim witness legality");
        auto after = small;
        after[i] = next;
        sort(after.begin(), after.end());
        check(!game_brute::winV(after), "Nim witness successor loses");
    }
}

void run_seed() {
    using game_gen::rnd;
    int n = rnd(0, 10);
    auto edges = game_gen::randDAG(n, rnd(0, n * (n - 1) / 2));
    if (!edges.empty()) edges.push_back(edges.front());
    vector<vector<int>> adj(n);
    for (auto [u, v] : edges) adj[u - 1].push_back(v - 1);
    vector<int> g;
    check(dag_grundy(adj, g) && g.size() == adj.size(), "DAG result shape");
    auto expected_g = game_brute::dagGrundy(n, edges);
    auto expected_w = game_brute::dagWin(n, edges);
    for (int u = 0; u < n; ++u) {
        check(g[u] == expected_g[u + 1], "DAG Grundy");
        check((g[u] != 0) == expected_w[u + 1], "DAG outcome");
    }

    vector<int> tokens(n ? rnd(0, 4) : 0);
    for (int& u : tokens) u = rnd(0, n - 1);
    map<vector<int>,bool> memo;
    pair<int,int> move{-1, -1};
    bool found = dag_grundy_move(adj, g, tokens, move);
    check(found == brute_tokens(adj, tokens, memo) && (found || move.first == -1), "token product outcome");
    if (found) {
        auto [i, to] = move;
        check(0 <= i && i < (int)tokens.size(), "token witness index");
        const auto& out = adj[tokens[i]];
        check(find(out.begin(), out.end(), to) != out.end(), "token witness edge");
        tokens[i] = to;
        check(!brute_tokens(adj, tokens, memo), "token witness successor loses");
    }

    game_brute::S = game_gen::randMoveSet(rnd(0, 6), 9);
    if (!game_brute::S.empty() && game_gen::randBool())
        game_brute::S.push_back(game_brute::S.front());
    game_brute::memoG.clear();
    game_brute::memoWin.clear();
    game_brute::misere = false;
    vector<int> take(game_brute::S.begin(), game_brute::S.end());
    int heap = rnd(0, 35);
    auto subtraction = subtraction_grundy(heap, take);
    for (int x = 0; x <= heap; ++x) {
        check(subtraction[x] == game_brute::grundy(x), "subtraction Grundy");
        check((subtraction[x] != 0) == game_brute::win(x), "subtraction outcome");
    }

    auto piles = game_gen::randPiles(rnd(0, 4), 4);
    check_nim(piles, false);
    check_nim(piles, true);
}

void boundaries() {
    vector<int> g{17};
    check(!dag_grundy({{}, {1}}, g) && g == vector<int>{17}, "disconnected self-loop");
    check(!dag_grundy({{1}, {2}, {0}}, g), "cycle replay");
    check(dag_grundy({}, g) && g.empty(), "empty DAG");
    check(dag_grundy({{1, 1}, {}}, g) && g == vector<int>({1, 0}), "repeat after cycle");

    vector<vector<int>> chain(200000);
    for (int i = 1; i < (int)chain.size(); ++i) chain[i].push_back(i - 1);
    check(dag_grundy(chain, g), "large chain found");
    for (int i = 0; i < (int)chain.size(); ++i)
        check(g[i] == i % 2, "large chain Grundy");
    pair<int,int> witness;
    check(dag_grundy_move(chain, g, {199999}, witness) &&
          witness == pair<int,int>{0, 199998}, "large chain witness");

    vector<vector<int>> dense(800);
    for (int u = 0; u < (int)dense.size(); ++u)
        for (int v = 0; v < u; ++v) dense[u].push_back(v);
    check(dag_grundy(dense, g), "dense DAG found");
    for (int u = 0; u < (int)dense.size(); ++u)
        check(g[u] == u, "dense DAG mex");

    auto s = subtraction_grundy(200000, {1, 2, 3, 4, 5});
    for (int i = 0; i < (int)s.size(); ++i) check(s[i] == i % 6, "large subtraction");
    check(subtraction_grundy(5, {}) == vector<int>(6), "empty subtraction set");

    uint64_t high = uint64_t{1} << 63, max_value = UINT64_MAX;
    auto result = nim({max_value, high});
    check(result.winning && result.has_move && result.move == pair<int,uint64_t>{0, high}, "full-width Nim");
    check(!nim({high, high}, true).winning, "two large equal Nim piles");
    result = nim({high, 1}, true);
    check(result.has_move && result.move == pair<int,uint64_t>{0, 0}, "misere one large and one singleton");
    result = nim({high, 1, 1}, true);
    check(result.has_move && result.move == pair<int,uint64_t>{0, 1}, "misere one large and two singletons");
    check_nim({}, false);
    check_nim({0, 0}, true);
    check_nim({1, 0, 1}, true);
    check_nim({1, 1, 1}, true);

    game_brute::misere = false;
    game_brute::memoV.clear();
    check(game_brute::winV({1, 2}) && game_brute::winV({0, 1})
          && !game_brute::winV({1, 1}), "arbitrary first move in Nim");
    for (int rows = 1; rows <= 5; ++rows)
        for (int columns = 1; columns <= 5; ++columns)
            check(game_brute::chompBrute(SmallGameVector(columns, rows))
                  == (rows * columns > 1), "Chomp rectangle");
}

signed main(int32_t argc, char** argv) {
    uint64_t first = argc >= 2 ? stoull(argv[1]) : 1;
    int trials = argc >= 3 ? stoll(argv[2]) : 4000;
    for (int i = 0; i < trials; ++i) {
        seed = first + i;
        game_gen::rng.seed(seed);
        run_seed();
    }
    boundaries();
    cout << "PASS Game Theory: " << trials << " seeds, " << checks << " checks\n";
}
