#ifndef int
#include <bits/stdc++.h>
#endif
using namespace std;
#ifndef ll
using ll = long long;
#endif

mt19937_64 rng(1);
// Inclusive bounds, including the full signed long-long interval.
ll rand_range(ll l, ll r) {
    assert(l <= r);
    return uniform_int_distribution<ll>(l, r)(rng);
}
void shuffle(vector<int> &v) { std::shuffle(v.begin(), v.end(), rng); }
char rand_char() { return 'a' + rand_range(0, 25); }

string rand_string(int len) {
    string s;
    for (int i = 0; i < len; ++i)
        s += rand_char();
    return s;
}

vector<int> rand_permutation(int n) {
    vector<int> v(n);
    iota(v.begin(), v.end(), (int)1);
    shuffle(v);
    return v;
}

vector<int> rand_vector(int n, int l, int r) {
    vector<int> v(n);
    for (int i = 0; i < n; ++i)
        v[i] = rand_range(l, r);
    return v;
}

vector<pair<int, int>> rand_graph(int n, int m, bool directed = false) {
    if (n < 0 || m < 0 || m > (__int128)n * (n - 1) / (directed ? 1 : 2))
        throw invalid_argument("impossible simple graph size");
    set<pair<int, int>> edges;
    while ((int)edges.size() < m) {
        int u = rand_range(1, n);
        int v = rand_range(1, n);
        if (u == v) continue;
        if (!directed && u > v) swap(u, v);
        edges.emplace(u, v);
    }
    return vector<pair<int, int>>(edges.begin(), edges.end());
}

struct TestCase {
    vector<int> a;
};

TestCase generate_input() {
    return {rand_vector(rand_range(1, 100), -1000, 1000)};
}

// Example: maximum nonempty subarray sum in O(n). Empty array gives LLONG_MIN.
ll my_solution(const TestCase& tc) {
    ll best = LLONG_MIN, ending = 0;
    for (int x : tc.a) {
        ending = max(0LL, ending) + x;
        best = max(best, ending);
    }
    return best;
}

// Independent enumeration of subarray endpoints, O(n^2).
ll correct_solution(const TestCase& tc) {
    ll best = LLONG_MIN;
    for (size_t l = 0; l < tc.a.size(); ++l) {
        ll sum = 0;
        for (size_t r = l; r < tc.a.size(); ++r) {
            sum += tc.a[r];
            best = max(best, sum);
        }
    }
    return best;
}

// Run as ./stress [seed] [trials]. Replace the input type, generator and solvers.
signed main(signed argc, char **argv) {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    uint64_t seed = 1, trials = 1000;
    auto read_arg = [](const char *arg, uint64_t &value) {
        const char *end = arg + strlen(arg);
        auto [ptr, ec] = from_chars(arg, end, value);
        return ptr == end && ec == errc{};
    };
    if (argc > 3 || (argc > 1 && !read_arg(argv[1], seed)) ||
        (argc > 2 && (!read_arg(argv[2], trials) || trials == 0))) {
        cerr << "Usage: stress [unsigned seed] [positive trial count]\n";
        return 2;
    }
    rng.seed(seed);
    for (uint64_t t = 0; t < trials; ++t) {
        TestCase tc = generate_input();
        ll res1 = my_solution(tc);
        ll res2 = correct_solution(tc);
        if (res1 != res2) {
            cout << "Seed " << seed << ", test " << t + 1 << " failed.\n";
            cout << "Input:\n";
            cout << tc.a.size() << '\n';
            for (int x : tc.a) cout << x << ' ';
            cout << "\nMy output: " << res1 << "\nExpected: " << res2 << "\n";
            return 1;
        }
    }
    cout << "Passed " << trials << " tests with seed " << seed << ".\n";
    return 0;
}
