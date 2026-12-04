#include <bits/stdc++.h>

namespace generator {
#define main generator_cli
#include "../lib/various/gen.cpp"
#undef main
}
namespace reference {
#define main inversion_cli
#include "../lib/various/brute.cpp"
#undef main
#undef all
}
namespace ranges {
#define main ranges_cli
#include "../lib/data-structures/brute.cpp"
#undef main
#undef all
}

#include "09-preamble.hpp"
#include "../../templates/09- Searching and Sorting/binary_search.cpp"
#include "../../templates/09- Searching and Sorting/count inversions.cpp"
#include "../../templates/09- Searching and Sorting/count sort.cpp"
#include "../../templates/09- Searching and Sorting/custom_sort.cpp"
#include "../../templates/09- Searching and Sorting/parallel binary search.cpp"
#include "../../templates/09- Searching and Sorting/ternary_search.cpp"
#include "../../templates/09- Searching and Sorting/two_pointers.cpp"

using generator::rnd;
long long checks = 0, seed = 0;
#define CHECK(expr) do { if (!(expr)) { cerr << "seed " << seed << " line " << __LINE__ << '\n'; exit(1); } ++checks; } while (false)

void test_binary_and_inversions(const vector<int32_t> &small) {
    int n = small.size();
    vector<int> a(small.begin(), small.end());
    int l = rnd(0,n), r = rnd(l,n);
    vector<int32_t> part(small.begin()+l, small.begin()+r);
    auto expected = a;
    sort(expected.begin()+l, expected.begin()+r);
    CHECK(countInversions(a,l,r-1) == reference::inversions(part));
    CHECK(a == expected);

    for (int value = -8; value <= 8; ++value) {
        int lower = l, upper = l;
        while (lower < r && a[lower] < value) ++lower;
        while (upper < r && a[upper] <= value) ++upper;
        CHECK(lower_bound(a,l,r,value) == lower);
        CHECK(upper_bound(a,l,r,value) == upper);
    }

    const int lo = numeric_limits<int>::min(), hi = numeric_limits<int>::max();
    int pivot = rnd(-10000,10000);
    int answer;
    CHECK(first_true(lo,hi,[&](int x) { return x >= pivot; },answer) && answer == pivot);
    CHECK(first_true(lo,hi,[&](int x) { return x == hi; },answer) && answer == hi);
    CHECK(first_true(lo,hi,[&](int x) { return x != lo; },answer) && answer == lo+1);
    CHECK(!first_true(lo,hi,[](int) { return false; },answer) && answer == lo+1);
    CHECK(!first_true(1,0,[](int) { return true; },answer) && answer == lo+1);
}

void test_ordering(int n) {
    string s = generator::randStr(n,'a','z');
    auto wanted = s;
    sort(all(wanted));
    CHECK(count_sort(s) == wanted);
    vector<pair<int,int>> keys;
    for (int i = 0; i < n; ++i) keys.emplace_back(rnd(-4,4),rnd(-3,3));
    auto sorted = keys;
    sort(all(sorted));
    set<pair<int,int>,PairMapAsc> ascending;
    set<pair<int,int>,PairMapDesc> descending;
    priority_queue<pair<int,int>, vector<pair<int,int>>, PairPQMax> high;
    priority_queue<pair<int,int>, vector<pair<int,int>>, PairPQMin> low;
    priority_queue<node> dist;
    for (auto [x,y] : keys) {
        ascending.insert({x,y});
        descending.insert({x,y});
        high.push({x,y});
        low.push({x,y});
        dist.emplace(x,y,x);
    }
    for (int i = 0; i < n; ++i) {
        CHECK(high.top() == sorted[n-1-i]);
        CHECK(low.top() == sorted[i]);
        CHECK(dist.top().d == sorted[i].first);
        high.pop();
        low.pop();
        dist.pop();
    }
    sorted.erase(unique(all(sorted)),sorted.end());
    CHECK(equal(all(sorted), all(ascending)));
    CHECK(equal(rall(sorted), all(descending)));
}

void test_windows_and_pbs(const vector<int32_t> &small) {
    int n = small.size();
    vector<int32_t> one_based{0};
    one_based.insert(one_based.end(),small.begin(),small.end());
    vector<int> a(small.begin(), small.end());
    int k = rnd(-2,10);
    long long count = 0;
    for (int l = 1; l <= n; ++l) {
        for (int r = l; r <= n; ++r) count += ranges::countDistinct(one_based,l,r) <= k;
    }
    CHECK(atMostK(a,k) == count);

    vector<int> ring(n+1);
    for (int i = 1; i <= n; ++i) ring[i] = rnd(0,8);
    int need = rnd(-2,8*n+1);
    int best = need <= 0 ? 0 : -1;
    for (int len = 1; best == -1 && len <= n; ++len) {
        for (int start = 0; start < n; ++start) {
            int sum = 0;
            for (int j = 0; j < len; ++j) sum += ring[(start+j)%n+1];
            if (sum >= need) best = len;
        }
    }
    CHECK(circular_two_pointer(ring,n,need) == best);

    vector<array<int,3>> queries;
    vector<pair<bool,int>> wanted;
    for (int i = 0; i < 24; ++i) {
        int l = rnd(-1,n), r = rnd(l,n), k = rnd(0,r-l+2);
        queries.push_back({l,r,k});
        if (l >= 0 && r < n && 1 <= k && k <= r-l+1)
            wanted.emplace_back(true,ranges::kthInRange(one_based,l+1,r+1,r-l+2-k));
        else wanted.emplace_back(false,0);
    }
    queries.push_back({1,0,1});
    wanted.emplace_back(false,0);
    auto matches = [](const KthLargestResult& got, const pair<bool,int>& expected) {
        return got.found == expected.first && (!got.found || got.value == expected.second);
    };
    auto actual = parallel_kth_largest(a,queries);
    CHECK(equal(all(actual),all(wanted),matches));
    reverse(all(queries));
    reverse(all(wanted));
    actual = parallel_kth_largest(a,queries);
    CHECK(equal(all(actual),all(wanted),matches));
}

void test_ternary() {
    int l = rnd(-50,10), r = rnd(l,50);
    int a = rnd(-60,60), b = rnd(a,65);
    auto eval = [&](int x) { return -max({a-x, x-b, (int)0}); };
    int best = ternary_argmax_int(l,r,eval);
    CHECK(l <= best && best <= r);
    for (int i = l; i <= r; ++i) CHECK(eval(best) >= eval(i));
    CHECK(ternary_search(l,r) == r);

    double x = rnd(-300,300) / 7.0;
    auto real = [&](double t) { return -abs(t-x); };
    double opt = clamp(x,double(l),double(r));
    double got = ternary_argmax_real(l,r,real);
    CHECK(got >= l && got <= r && abs(got-opt) <= 1e-9);
    CHECK(abs(ternary_search(double(l),double(r)) - 2.0*r) <= 1e-9);
}

void capacity_cases() {
    const int n = 200000;
    vector<int> v(n), ones(n,1);
    for (int i = 0; i < n; ++i) v[i] = n-i;
    CHECK(countInversions(v,0,n-1) == 1LL*n*(n-1)/2);
    CHECK(is_sorted(all(v)));
    CHECK(atMostK(ones,1) == 1LL*n*(n+1)/2);
    CHECK(atMostK(ones,-1) == 0);
    string alphabet = "zyxwvutsrqponmlkjihgfedcba";
    string letters;
    while (letters.size() < n) letters += alphabet;
    letters.resize(n);
    auto ordered = count_sort(letters);
    CHECK(is_sorted(all(ordered)));
    CHECK(is_permutation(all(letters),ordered.begin()));

    reverse(all(v));
    vector<array<int,3>> queries;
    for (int i = 0; i < n; ++i) queries.push_back({i/2,n-1-i/2,1+i%(n-i/2*2)});
    auto results = parallel_kth_largest(v,queries);
    for (int i = 0; i < n; ++i)
        CHECK(results[i].found && results[i].value == v[queries[i][0]+queries[i][2]-1]);

    const int lo = numeric_limits<int>::min(), hi = numeric_limits<int>::max();
    CHECK(ternary_search(lo,hi) == hi);
    CHECK(ternary_argmax_int(lo,hi,[](int x) { return -(__int128)x*x; }) == 0);
    vector<int> ring{0,hi-2,hi-2};
    CHECK(circular_two_pointer(ring,2,hi) == 2);
    CHECK(circular_two_pointer(ring,2,0) == 0);
    CHECK(circular_two_pointer(ring,1,hi) == -1);
    const double large = 1e30, neighbor = nextafter(large,DBL_MAX);
    CHECK(ternary_search(large,neighbor) >= 2*large);
    const double tiny = numeric_limits<double>::denorm_min();
    CHECK(ternary_argmax_real(tiny,tiny,[](double x) { return x; }) == tiny);
}

signed main(int32_t argc, char **argv) {
    long long loops = argc > 1 ? stoll(argv[1]) : 4000;
    long long start = argc > 2 ? stoll(argv[2]) : 1;
    for (seed = start; seed < start+loops; ++seed) {
        generator::rng.seed(seed);
        auto values = generator::randVec(rnd(0,23),-6,6);
        test_binary_and_inversions(values);
        test_ordering(values.size());
        test_windows_and_pbs(values);
        test_ternary();
    }
    seed = -1;
    capacity_cases();
    cout << "PASS " << loops << " seeds, " << checks << " assertions" << ln;
}
