#include <bits/stdc++.h>
using namespace std;

namespace generate {
#define main generator_main
#include "../lib/various/gen.cpp"
#undef main
}
namespace brute {
#define main various_brute_main
#include "../lib/various/brute.cpp"
#undef main
#undef all
}
namespace bitwise_brute {
#define main bitwise_brute_main
#include "../lib/bitwise/brute.cpp"
#undef main
#undef all
}

#include "preamble.hpp"

namespace two_dimensional {
#include "../../templates/05- DP/2d.cpp"
}
namespace divide_conquer {
#include "../../templates/05- DP/D&C.cpp"
}
namespace knuth_dp {
#include "../../templates/05- DP/Knuth.cpp"
}
namespace lcs_dp {
#include "../../templates/05- DP/LCS.cpp"
}
namespace lis_dp {
#include "../../templates/05- DP/LIS.cpp"
}
namespace sos_dp {
#include "../../templates/05- DP/SOS.cpp"
}
namespace bit_dp {
#include "../../templates/05- DP/dp bits.cpp"
}
namespace digit_dp {
#include "../../templates/05- DP/dp digits.cpp"
}
namespace dag_dp {
#include "../../templates/05- DP/dp_dag.cpp"
}
namespace knapsack_dp {
#include "../../templates/05- DP/knapsack trick.cpp"
}
namespace subarray_dp {
#include "../../templates/05- DP/max subarray.cpp"
}
namespace permutation_dp {
#include "../../templates/05- DP/permutation.cpp"
}
namespace multi_sos_dp {
#include "../../templates/05- DP/sos b-base.cpp"
}
namespace bounded_dp {
#include "../../templates/05- DP/Bounded Knapsack.cpp"
}

using generate::rnd;
uint64_t seed;
long long checks;
void check(bool ok, const char* expression) {
    ++checks;
    if (ok) return;
    cerr << "seed=" << seed << " failed: " << expression << '\n';
    exit(1);
}
#define CHECK(expr) check((expr), #expr)

void subsequences() {
    auto raw = generate::randVec(rnd(0, 11), -5, 5);
    vi v(all(raw));
    for (bool weak : {false, true}) {
        vi w = weak ? lis_dp::lis_indices(v, true) : lis_dp::calcLIS(v);
        CHECK((int)w.size() == brute::lisBrute(raw, weak));
        int prev = -1;
        for (int i : w) {
            CHECK(prev < i && i < (int)v.size());
            if (prev >= 0) CHECK(weak ? v[prev] <= v[i] : v[prev] < v[i]);
            prev = i;
        }
    }
    CHECK(lis_dp::lengthOfLIS(v) == brute::lisBrute(raw, false));
    CHECK(equal(all(v), raw.begin(), raw.end()));
    CHECK(subarray_dp::max_subarray_sum(v) == (raw.empty() ? 0 : brute::maxSubarray(raw)));
    string a = generate::randStr(rnd(0, 7), 'a', 'c');
    string b = generate::randStr(rnd(0, 7), 'a', 'c');
    auto table = lcs_dp::LCS(a,b);
    string w = lcs_dp::reconstructLCS(a,b,table);
    CHECK((int)w.size() == brute::lcsRec(a,b));
    for (const string& s : {a,b}) {
        int j = 0;
        for (char c : s)
            if (j < (int)w.size() && w[j] == c) ++j;
        CHECK(j == (int)w.size());
    }
}

void partitions() {
    int n = rnd(1, 18), groups = rnd(1, n);
    auto raw = generate::randSeq(n, rnd(1, 7));
    vi labels;
    for (int x : raw) labels.push_back(numeric_limits<int>::min()+x);
    vii cost(n,vi(n));
    for (int l = 0; l < n; ++l) {
        map<int,int> first, last;
        for (int r = l; r < n; ++r) {
            first.emplace(labels[r], r);
            last[labels[r]] = r;
            for (auto [x, i] : first) cost[l][r] += last[x]-i;
        }
    }
    vii ans(groups+1, vi(n+1, 1000000));
    ans[0][0] = 0;
    for (int g = 1; g <= groups; ++g)
        for (int r = 1; r <= n; ++r)
            for (int l = 0; l < r; ++l)
                ans[g][r] = min(ans[g][r], ans[g-1][l]+cost[l][r-1]);
    CHECK(divide_conquer::dnc_partition_cost(labels,groups) == ans[groups][n]);

    auto a = generate::randVec(n, 0, 30);
    vector<long long> pref(n+1);
    partial_sum(all(a), pref.begin()+1);
    auto merge_cost = [&](int l, int r) { return pref[r+1]-pref[l]; };
    vector<vector<long long>> exact(n,vector<long long>(n));
    for (int d = 1; d < n; ++d) {
        for (int l = 0; l+d < n; ++l) {
            int r = l+d;
            exact[l][r] = LLONG_MAX;
            for (int k = l; k < r; ++k)
                exact[l][r] = min(exact[l][r], exact[l][k]+exact[k+1][r]+merge_cost(l,r));
        }
    }
    CHECK(knuth_dp::knuth(n,merge_cost) == exact[0][n-1]);
    for (int l = 0; l < n; ++l) {
        for (int r = l+1; r < n; ++r) {
            int k = knuth_dp::opt[l][r];
            CHECK(l <= k && k < r);
            CHECK(exact[l][r] == exact[l][k]+exact[k+1][r]+merge_cost(l,r));
            CHECK(knuth_dp::dp[l][r] == exact[l][r]);
        }
    }
}

void masks() {
    int digits = rnd(0, 3), base = rnd(2, 4), states = 1;
    for (int i = 0; i < digits; ++i) states *= base;
    auto weights = generate::randVec(states,-10,10);
    const vector<long long> v(all(weights));
    for (bool supersets : {false, true}) {
        vector<long long> want(states), got=v;
        for (int i = 0; i < states; ++i) for (int j = 0; j < states; ++j) {
            bool ok = true;
            for (int x = i, y = j; x > 0 || y > 0; x /= base, y /= base)
                if (supersets ? x%base > y%base : x%base < y%base) ok = false;
            if (ok) want[i] += v[j];
        }
        multi_sos_dp::digit_sos_transform(got,base,supersets);
        CHECK(got == want);
        multi_sos_dp::digit_sos_transform(got,base,supersets,true);
        CHECK(got == v);

        long long modulus = seed % 2 ? 7 : LLONG_MAX;
        auto reduce = [=](long long x) {
            x %= modulus;
            return x < 0 ? x + modulus : x;
        };
        transform(all(v), got.begin(), reduce);
        transform(all(want), want.begin(), reduce);
        multi_sos_dp::digit_sos_transform(got,base,supersets,false,modulus);
        CHECK(got == want);
        multi_sos_dp::digit_sos_transform(got,base,supersets,true,modulus);
        CHECK(equal(all(got), v.begin(), [&](long long a, long long b) { return a == reduce(b); }));
    }

    int bits = rnd(0, 6);
    weights = generate::randVec(1<<bits,-10,10);
    const vector<long long> b(all(weights));
    for (bool supersets : {false, true}) {
        auto got = b;
        vector<long long> want(b.size());
        if (supersets) {
            for (int i = 0; i < (int)b.size(); ++i)
                for (int j = 0; j < (int)b.size(); ++j)
                    if ((i&j) == i) want[i] += b[j];
        } else want = bitwise_brute::sosB(b,bits);
        sos_dp::sos_transform(got,supersets);
        CHECK(got == want);
        sos_dp::sos_transform(got,supersets,true);
        CHECK(got == b);
    }
}

void bounded_digits() {
    uint64_t top = (seed%2 ? 1ULL<<63 : 0);
    uint64_t ax=top+rnd(0,20), bx=top+rnd(0,20), cx=rnd(0,20);
    uint64_t na=rnd(0,7), nb=rnd(0,7), nc=rnd(0,7);
    long long ways = 0;
    for (uint64_t a = ax; a <= ax+na; ++a)
        for (uint64_t b = bx; b <= bx+nb; ++b)
            for (uint64_t c = cx; c <= cx+nc; ++c) ways += (a^b^c) == 0;
    CHECK(bit_dp::count_xor_zero_triples(ax,ax+na,bx,bx+nb,cx,cx+nc) == ways);
    if (!top) CHECK(bit_dp::calc(ax,ax+na,bx,bx+nb,cx,cx+nc) == ways);

    int l = rnd(0, 20000), r = l+rnd(0,150);
    int best = 10, witness = -1;
    for (int i = l; i <= r; ++i) {
        string s = to_string(i);
        auto [mn,mx] = minmax_element(all(s));
        if (*mx-*mn < best) best = *mx-*mn, witness = i;
    }
    CHECK(digit_dp::dp_digit(l,r) == best);
    CHECK(digit_dp::res == to_string(witness));
}

void graphs_and_ranks() {
    int n = rnd(0, 12);
    auto order = generate::randPerm(n);
    vii graph(n);
    for (int i = 0; i < n; ++i)
        for (int j = i+1; j < n; ++j)
            if (rnd(0,2) == 0) graph[order[i]-1].push_back(order[j]-1);
    function<int(int)> enumerate = [&](int u) {
        int best = 1;
        for (int v : graph[u]) best = max(best, 1+enumerate(v));
        return best;
    };
    int best = 0;
    for (int u = 0; u < n; ++u) best = max(best, enumerate(u));
    auto path = dag_dp::DAG(n,graph);
    CHECK((int)path.size() == best);
    for (int i = 1; i < (int)path.size(); ++i)
        CHECK(find(all(graph[path[i-1]]), path[i]) != graph[path[i-1]].end());

    n = rnd(1, 7);
    string relation(n-1, '<');
    for (char& c : relation) if (generate::randBool()) c = '>';
    vi v(n);
    iota(all(v),1);
    int count = 0;
    do {
        bool ok = true;
        for (int i = 0; i+1 < n; ++i)
            if ((relation[i] == '<') != (v[i] < v[i+1])) ok = false;
        count += ok;
    } while (next_permutation(all(v)));
    CHECK(permutation_dp::count_inequality_permutations(relation) == count);
}

vi weight_counts(const vi& w, int capacity) {
    vi cnt(capacity+1);
    for (int mask = 0; mask < (1 << w.size()); ++mask) {
        int weight = 0;
        for (int i = 0; i < (int)w.size(); ++i) if (mask>>i&1) weight += w[i];
        if (weight <= capacity) ++cnt[weight];
    }
    return cnt;
}

void knapsacks() {
    int c = rnd(0, 26);
    auto weights = generate::randVec(rnd(0, 11), 0, 12);
    vi v(all(weights));
    auto got = knapsack_dp::knapsack_trick(c,v);
    CHECK(got == weight_counts(v,c));
    if (!v.empty()) {
        int w = v.back();
        v.pop_back();
        knapsack_dp::knapsack_remove_one(got,w);
        CHECK(got == weight_counts(v,c));
        knapsack_dp::knapsack_add_one(got,w);
        v.push_back(w);
        CHECK(got == weight_counts(v,c));
    }

    vector<array<int,3>> types;
    vector<pair<int32_t,int32_t>> items;
    for (auto [weight, raw_value] : generate::randItems(rnd(0,4), 10, 15)) {
        int count = rnd(0,3), value = raw_value-5;
        types.push_back({weight,value,count});
        for (int i = 0; i < count; ++i) items.push_back({weight,value});
    }
    auto dp = bounded_dp::bounded_knapsack(c,types);
    for (int w = 0; w <= c; ++w) CHECK(dp[w] == brute::knapsack01(items,w));
}

string run_example(const string& input, const function<void()>& solve) {
    istringstream in(input);
    ostringstream out;
    auto old_in = cin.rdbuf(in.rdbuf()), old_out = cout.rdbuf(out.rdbuf());
    solve();
    cin.rdbuf(old_in);
    cout.rdbuf(old_out);
    return out.str();
}

void boundary_cases() {
    CHECK(divide_conquer::dnc_partition_cost({},0) == 0);
    CHECK(divide_conquer::dnc_partition_cost({1},2) == -1);
    CHECK(knuth_dp::knuth(0, [](int, int) { return 0LL; }) == 0);
    CHECK(knuth_dp::knuth(2, [](int, int) { return LLONG_MAX; }) == LLONG_MAX);
    CHECK(lis_dp::lis_indices({numeric_limits<int>::min(), INT_MIN, INT_MAX,
                              numeric_limits<int>::max()}).size() == (sizeof(int) == 8 ? 4 : 2));
    vi equal_max = {INT_MAX, INT_MAX};
    CHECK(lis_dp::calcLIS(equal_max).size() == 1);
    CHECK(lis_dp::lengthOfLIS(equal_max) == 1);
    vi min_value = {INT_MIN};
    CHECK(lis_dp::lengthOfLIS(min_value) == 1 && min_value.size() == 1);
    vi zeros(2501);
    CHECK(lis_dp::lengthOfLIS(zeros) == 1);
    CHECK(subarray_dp::max_subarray_sum({numeric_limits<int>::min(), -1}) == -1);
    CHECK(digit_dp::dp_digit(0,0) == 0 && digit_dp::res == "0");
    CHECK(digit_dp::dp_digit(0,9) == 0 && digit_dp::res == "0");
    auto last = numeric_limits<int>::max();
    digit_dp::dp_digit(last,last);
    CHECK(digit_dp::res == to_string(last));
    CHECK(bit_dp::count_xor_zero_triples(1ULL<<63,1ULL<<63,0,0,0,0) == 0);
    CHECK(bit_dp::count_xor_zero_triples(1ULL<<32,1ULL<<32,0,0,0,0) == 0);
    CHECK(bit_dp::count_xor_zero_triples(1ULL<<63,1ULL<<63,0,0,1ULL<<63,1ULL<<63) == 1);
    CHECK(bit_dp::count_xor_zero_triples(2,1,0,0,0,0) == 0);
    long long ways = 1;
    for (int i = 0; i < 128; ++i) ways = 2*ways % bit_dp::MOD;
    CHECK(bit_dp::count_xor_zero_triples(0,UINT64_MAX,0,UINT64_MAX,0,UINT64_MAX) == ways);
    vii cyclic={{1},{0}};
    CHECK(dag_dp::DAG(2,cyclic).empty());
    CHECK(knapsack_dp::knapsack_trick(3,{1,1,1,1,1,1}) == (vi{1,6,15,20}));
    CHECK(knapsack_dp::knapsack_trick(0,{1}) == vi{1});
    CHECK(knapsack_dp::knapsack_trick(0,vi(100,0))[0] == 976371285);
    CHECK(run_example("5 1\n0 0 10 0 10\n2 1\n10 20\n", [] {
        divide_conquer::solve(); divide_conquer::solve();
    }) == "5\n0\n");
    CHECK(run_example("2\n1 2\n1\n-5\n", [] {
        subarray_dp::solve(1); subarray_dp::solve(2);
    }) == "3\n-5\n");
    CHECK(run_example("1\n3\n<>\n", [] {
        permutation_dp::solve(1); permutation_dp::solve(2);
    }) == "1\n2\n");
    CHECK(run_example("", [] { knuth_dp::solve(0); }) == "Minimum Cost: 0\n");

    two_dimensional::init();
    two_dimensional::init();
    vector<vector<__int128>> ref(64,vector<__int128>(64,(__int128)1<<100));
    ref[0][0]=0;
    for (int v = 1; v <= 62; ++v) {
        auto next = ref;
        for (int x = 0; x < 64; ++x) for (int y = 0; y < 64; ++y) {
            if (x >= v) next[x][y] = min(next[x][y],ref[x-v][y]+((__int128)1<<v));
            if (y >= v) next[x][y] = min(next[x][y],ref[x][y-v]+((__int128)1<<v));
        }
        ref.swap(next);
    }
    for (int x = 0; x < 64; ++x) for (int y = 0; y < 64; ++y)
        CHECK(two_dimensional::dp[x][y] == min<__int128>(LLONG_MAX,ref[x][y]));
}

void large_cases() {
    int n = 200000;
    vi v(n);
    vii graph(n);
    for (int i = 0; i+1 < n; ++i) graph[i].push_back(i+1);
    auto path = dag_dp::DAG(n,graph);
    CHECK((int)path.size() == n && path.front() == 0 && path.back() == n-1);
    iota(all(v),-100000);
    CHECK((int)lis_dp::calcLIS(v).size() == n);
    CHECK(subarray_dp::max_subarray_sum(v) == 4999950000LL);

    vi values(divide_conquer::N,7);
    CHECK(divide_conquer::dnc_partition_cost(values,4) == divide_conquer::N-4);
    n = knuth_dp::MAXN;
    int k = 0;
    while ((1<<(k+1)) <= n) ++k;
    CHECK(knuth_dp::knuth(n, [](int l, int r) { return r-l+1; }) == n*k+2*(n-(1<<k)));
    CHECK(permutation_dp::count_inequality_permutations(string(3000,'<')) == 1);

    fill(begin(sos_dp::dp1), end(sos_dp::dp1), 1);
    sos_dp::SOS1();
    CHECK(sos_dp::dp1[sos_dp::MX-1] == sos_dp::MX);
    sos_dp::REV1();
    CHECK(all_of(begin(sos_dp::dp1), end(sos_dp::dp1), [](int x) { return x == 1; }));
    fill(begin(sos_dp::dp2), end(sos_dp::dp2), 1);
    sos_dp::SOS2();
    CHECK(sos_dp::dp2[0] == sos_dp::MX);
    sos_dp::REV2();
    CHECK(all_of(begin(sos_dp::dp2), end(sos_dp::dp2), [](int x) { return x == 1; }));

    vector<long long> table(multi_sos_dp::MX,1);
    multi_sos_dp::SOS_subsets(table);
    CHECK(table.back() == multi_sos_dp::MX);
    multi_sos_dp::Inverse_SOS_subsets(table);
    CHECK(all_of(all(table), [](long long x) { return x == 1; }));
    multi_sos_dp::SOS_supersets(table);
    CHECK(table.front() == multi_sos_dp::MX);
    multi_sos_dp::Inverse_SOS_supersets(table);
    CHECK(all_of(all(table), [](long long x) { return x == 1; }));

    fill(all(table), 0);
    table[0] = table[1] = 6;
    const auto original = table;
    multi_sos_dp::SOS_subsets(table, 7);
    CHECK(table[1] == 5);
    multi_sos_dp::Inverse_SOS_subsets(table, 7);
    CHECK(table == original);
    multi_sos_dp::SOS_supersets(table, 7);
    CHECK(table[0] == 5);
    multi_sos_dp::Inverse_SOS_supersets(table, 7);
    CHECK(table == original);

    auto dp = bounded_dp::bounded_knapsack(200000,{{1,2,100000},{2,3,100000}});
    CHECK(dp[200000] == 350000);
}

signed main(signed argc, char** argv) {
    uint64_t count = argc > 1 ? stoull(argv[1]) : 3000;
    uint64_t first = argc > 2 ? stoull(argv[2]) : 1;
    boundary_cases();
    large_cases();
    for (uint64_t i = 0; i < count; ++i) {
        seed = first + i;
        generate::rng.seed(seed);
        subsequences();
        partitions();
        masks();
        bounded_digits();
        graphs_and_ranks();
        knapsacks();
    }
    cout << "PASS: " << count << " seeds, " << checks << " checks, boundaries and large cases\n";
}
