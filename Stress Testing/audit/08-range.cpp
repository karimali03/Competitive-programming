#include <bits/stdc++.h>
using namespace std;

namespace gen {
#define main generator_cli
#include "../lib/data-structures/gen.cpp"
#undef main
}
namespace brute {
#define main brute_cli
#include "../lib/data-structures/brute.cpp"
#undef main
#undef all
}
#ifndef PLAIN_INT
#define int long long
#endif
#define ll long long
#define vi vector<int>
#define ln "\n"

namespace bit {
#include "BIT/BIT.cpp"
}
namespace bit_point {
#include "BIT/range.cpp"
}
namespace bit_range {
#include "BIT/Range Add and Sum.cpp"
}
namespace ordered {
#include "BIT/Ordered Sum.cpp"
}
namespace rollback {
#include "BIT/rollback BIT.cpp"
}
namespace sparse_table {
#include "Binary Lifting/Sparse Table.cpp"
}
namespace index_table {
int a[200005];
#include "Binary Lifting/Sparse Table2.cpp"
}
namespace groups {
#include "Binary Lifting/find_distinct.cpp"
}
namespace lifting {
#include "Binary Lifting/lifting.cpp"
}
namespace mono {
#include "Mono Stack/mono stack.cpp"
#include "Mono Stack/monotonic_stack_small_to_large_note.cpp"
}
namespace prefix {
#include "2d_prefix.cpp"
}
namespace sqrt_max {
#include "SQRT Decomposition/SQRT Decomposition.cpp"
}
namespace sqrt_lazy {
#include "SQRT Decomposition/Lazy SQRT.cpp"
}
namespace mo {
#include "SQRT Decomposition/Mo Algoritm.cpp"
}
namespace mo_time {
#define main example_cli
#include "SQRT Decomposition/3D MO.cpp"
#undef main
}
namespace mo_sweep {
#include "SQRT Decomposition/MO Sweep.cpp"
}
namespace merge_tree {
#include "segement tree/merge.cpp"
}
namespace extrema {
#include "segement tree/max min.cpp"
}
namespace iter_extrema {
#include "segement tree/iterative.cpp"
}
namespace max_sub {
#include "segement tree/max subarray.cpp"
}
namespace iter_sub {
#include "Iterative Segment Tree/maxsub.cpp"
}
namespace sorted_tree {
#include "Iterative Segment Tree/mx mn.cpp"
}
namespace order_tree {
#include "segement tree/order key.cpp"
}
namespace lazy {
#include "segement tree/lazy.cpp"
}
namespace lazy_sub {
#include "segement tree/lazy iterative.cpp"
}
namespace lazy_min {
#include "Iterative Segment Tree/lazy.cpp"
}
namespace affine {
#include "segement tree/Affine seg tree.cpp"
}
namespace ap {
#include "segement tree/AP Seg Tree.cpp"
}
namespace sparse {
#define main example_cli
#include "segement tree/sparse.cpp"
#undef main
}

using gen::rnd;

vi generate_values(int n, int lo, int hi, int seed) {
    auto a = gen::edgeArr(n, seed % 4, lo, hi);
    return vi(a.begin() + 1, a.end());
}

void test_fenwick(int n) {
    bit::BIT point(n);
    bit_point::BIT range(n);
    bit_range::RangeBIT both(n);
    rollback::BIT undo(n);
    ordered::OrderedSum set({-5, -2, 0, 7});
    vector<signed> values(n + 1), updates(n + 1);
    int token = 0;
    vector<signed> undo_values = values, snapshot = values;
    vi sorted;

    for (int step = 0; step < 24; ++step) {
        auto [l, r] = gen::randRange(n);
        int delta = rnd(-9, 9);
        int add = rnd(0, 3);
        point.add(l, add);
        undo.add(l, add);
        brute::pointAdd(values, l, add);
        brute::pointAdd(undo_values, l, add);
        range.range_add(l, r, delta);
        both.range_add(l, r, delta);
        brute::rangeAdd(updates, l, r, delta);
        assert(range.point_query(r) == updates[r]);
        assert(both.range_sum(l, r) == brute::rangeSum(updates, l, r));
        assert(point.sum(l, r) == brute::rangeSum(values, l, r));
        assert(undo.query(l, r) == brute::rangeSum(undo_values, l, r));
        int k = rnd(1, brute::rangeSum(values, 1, n) + 1);
        assert(point.kth(k) == brute::fenwickLowerBound(values, k));
        if (step == 7) {
            token = undo.snapshot();
            snapshot = undo_values;
        }
        if (step == 15) {
            undo.rollback(token);
            undo_values = snapshot;
            for (int i = 1; i <= n; ++i) assert(undo.query(i, i) == snapshot[i]);
        }

        int pos = rnd(1, set.n), val = set.val[pos];
        auto it = lower_bound(sorted.begin(), sorted.end(), val);
        if (it == sorted.end() || *it != val || gen::randBool()) {
            set.add(pos, 1);
            sorted.insert(it, val);
        } else {
            set.add(pos, -1);
            sorted.erase(it);
        }
        k = rnd(-2, sorted.size() + 2);
        int take = clamp(k, (int)0, (int)sorted.size());
        assert(set.size() == (int)sorted.size());
        assert(set.first_k_sum(k) == accumulate(sorted.begin(), sorted.begin() + take, 0LL));
        assert(set.last_k_sum(k) == accumulate(sorted.end() - take, sorted.end(), 0LL));
    }
}

array<long long, 4> subarray(const vi& a, int l, int r) {
    long long sum = 0, pref = LLONG_MIN, suff = LLONG_MIN, best = LLONG_MIN;
    for (int i = l; i <= r; ++i) {
        sum += a[i];
        pref = max(pref, sum);
        long long cur = 0;
        for (int j = i; j <= r; ++j) {
            cur += a[j];
            best = max(best, cur);
        }
        suff = max(suff, cur);
    }
    return {sum, pref, suff, best};
}

int bad_split(const vi& a, int l, int r) {
    if (l == r) return 0;
    int m = (l + r) / 2;
    if (*max_element(a.begin() + l, a.begin() + m + 1) > *min_element(a.begin() + m + 1, a.begin() + r + 1)) {
        return (r - l + 1) / 2;
    }
    return max(bad_split(a, l, m), bad_split(a, m + 1, r));
}

void test_point_trees(vi a, int seed) {
    int n = a.size();
    extrema::SegmentTree rec(n, seed % 2);
    iter_extrema::IterativeSegmentTree iter(n, seed % 2);
    max_sub::SegmentTree rec_sub(n);
    iter_sub::SegmentTree it_sub(n);
    merge_tree::SegmentTree count(n);
    sorted_tree::SegmentTree split(n);
    static order_tree::SegmentTree first;
    rec.build(a);
    iter.build(a);
    rec_sub.build(a);
    it_sub.build(a);
    count.build(a);
    split.build(a);
    first.build(a, 0, 0, n - 1);
    vi original = a;
    for (auto [kind, x, y, ignored] : gen::pointOps(n, 24, -30, 30)) {
        if (kind == 1) {
            first.update(0, 0, n - 1, x - 1, y - a[x - 1]);
            a[x - 1] = y;
            rec.update(x - 1, y);
            iter.update(x - 1, y);
            rec_sub.update(x - 1, y);
            it_sub.update(x - 1, y);
            split.update(x - 1, y);
        } else {
            int l = x - 1, r = y - 1, threshold = rnd(-31, 31);
            int winner = l, all_first = -1, larger = 0;
            pair<int,int> found{-1, -1};
            for (int i = l; i <= r; ++i) {
                if (rec.mx ? a[i] >= a[winner] : a[i] <= a[winner]) winner = i;
                if (found.second == -1 && (rec.mx ? a[i] >= threshold : a[i] <= threshold)) found = {a[i], i};
                if (original[i] > threshold) ++larger;
            }
            for (int i = 0; i < n; ++i) if (a[i] > threshold) { all_first = i; break; }
            auto p = rec.query(l, r), q = rec.query(winner, winner);
            auto u = iter.query1(l, r);
            assert(p.idx == winner && p.val == a[winner] && q.idx == winner);
            assert(u.idx == winner && u.val == a[winner]);
            assert(rec.query2(l, r, threshold) == found);
            assert(iter.query2(l, r, threshold) == found);
            assert(first.order_of_key(0, 0, n - 1, threshold) == all_first);
            assert(count.query(l, r, threshold) == larger && count.count_le(l, r, threshold) == r - l + 1 - larger);
            auto [sum, pref, suff, best] = subarray(a, l, r);
            auto v = rec_sub.query(l, r);
            auto w = it_sub.query(l, r);
            assert(v.sum == sum && v.pre == pref && v.suf == suff && v.mx == best);
            assert(w.sum == sum && w.pref == pref && w.suf == suff && w.ans == best);
            assert(split.query(l, r).mx == *max_element(a.begin() + l, a.begin() + r + 1));
            int len = 1 << rnd(0, __lg(n));
            int left = rnd(0, n / len - 1) * len;
            assert(split.query(left, left + len - 1).need == bad_split(a, left, left + len - 1));
        }
    }
}

void test_lazy_trees(vi a) {
    int n = a.size();
    lazy::SegmentTree assign(n);
    lazy_sub::SegmentTree asub(n);
    lazy_min::SegTree amin(n);
    affine::SegmentTree mod(n);
    ap::SegmentTree prog(n);
    for (int cycle = 0; cycle < 2; ++cycle) {
        vi b = a, m = a, p = a;
        vector<long long> mins(n);
        vector<signed> binary(n + 1);
        sparse::SparseSegtree bits(n);
        for (int& x : m) x += 30;
        assign.build(b);
        asub.build(vector<long long>(b.begin(), b.end()));
        amin.build();
        mod.build(m);
        prog.build(p);
        auto ops = gen::rangeOps(n, 25, -20, 20);
        for (auto [kind, x, y, delta] : ops) {
            int l = x - 1, r = y - 1;
            if (kind == 1) {
                assign.update(l, r, delta);
                asub.update_range(l, r, delta);
                amin.update(l, r, delta);
                int mul = rnd(0, 3), add = rnd(0, 20);
                int update = rnd(0, 2);
                if (update == 0) { mod.range_assign(l, r, add); mul = 0; }
                if (update == 1) { mod.range_add(l, r, add); mul = 1; }
                if (update == 2) { mod.range_mul(l, r, mul); add = 0; }
                int first = rnd(-7, 10), diff = rnd(-4, 4), value = rnd(0, 1);
                prog.update(l, r, first, diff);
                bits.range_set(l, r, value);
                brute::rangeAssign(binary, x, y, value);
                for (int i = l; i <= r; ++i) {
                    b[i] = delta;
                    mins[i] += delta;
                    p[i] += first + diff * (i - l);
                    m[i] = (1LL * m[i] * mul + add) % affine::MOD;
                }
            } else {
                auto [sum, pref, suff, best] = subarray(b, l, r);
                auto result = asub.query(l, r);
                assert(assign.query(l, r).val == sum);
                assert(result.sum == sum && result.pref == pref && result.suff == suff && result.ans == best);
                assert(amin.query(l, r) == *min_element(mins.begin() + l, mins.begin() + r + 1));
                assert(prog.query(l, r) == accumulate(p.begin() + l, p.begin() + r + 1, 0LL));
                assert(mod.query(l, r) == accumulate(m.begin() + l, m.begin() + r + 1, 0LL) % affine::MOD);
                assert(bits.range_sum(l, r) == brute::rangeSum(binary, x, y));
            }
        }
    }
}

void test_blocks() {
    int n = rnd(1, 920);
    vi a = generate_values(n, -20, 20, rnd(0, 3));
    sqrt_max::SQRT mx(a);
    int cap = rnd(0, 5);
    sqrt_lazy::SQRT counter(n, cap);
    vi counts(n);
    for (int step = 0; step < 18; ++step) {
        auto [x, y] = gen::randRange(n);
        int l = x - 1, r = y - 1, next = rnd(-25, 25);
        mx.update(l, next);
        a[l] = next;
        pair<int,int> expected{numeric_limits<int>::lowest(), -1};
        for (int i = l; i <= r; ++i) expected = max(expected, make_pair(a[i], i));
        assert(mx.query(l, r) == expected);
        bool fits = *max_element(counts.begin() + l, counts.begin() + r + 1) < cap;
        assert(counter.chk(l, r) == fits);
        assert(counter.update(l, r) == fits);
        if (fits) for (int i = l; i <= r; ++i) ++counts[i];
    }
}

struct DirectOr {
    vi& a;
    int query(int l, int r) {
        int answer = 0;
        for (int j = l; j <= r; ++j) answer |= a[j];
        return answer;
    }
};

void test_static(vi a) {
    int n = a.size();
    sparse_table::sparse s(a);
    for (int i = 1; i <= n; ++i) index_table::a[i] = a[i - 1];
    index_table::build_rmq(n);
    for (int j = 0; j < 10; ++j) {
        auto [x, y] = gen::randRange(n);
        assert(s.query_min(x - 1, y - 1) == *min_element(a.begin() + x - 1, a.begin() + y));
        auto it = max_element(a.begin() + x - 1, a.begin() + y);
        assert(s.query_max(x - 1, y - 1) == *it);
        assert(index_table::query(x, y) == it - a.begin() + 1);
    }

    vi successors(n + 1);
    int dummy = gen::randBool() ? 0 : n + 1;
    for (int i = 1; i <= n; ++i) successors[i] = i == n ? dummy : rnd(i + 1, n);
    lifting::BinaryLifting lift(n, successors, dummy, 130);
    int start = rnd(1, n), target = rnd(start, n), next = start, jumps = 0;
    while (next != dummy && successors[next] != dummy && successors[next] <= target) {
        next = successors[next];
        ++jumps;
    }
    assert(lift.count_jumps_to_target(start, target) == jumps);
    int k = rnd(0, 130);
    next = start;
    for (int i = 0; i < k && next != dummy; ++i) next = successors[next];
    assert(lift.jump_exactly(start, k) == next);

    auto greater = mono::NGE(a), previous = mono::PGE(a);
    k = rnd(1, n + 2);
    auto kth = mono::kth_NGE(a, k), kth_prev = mono::kth_PGE(a, k);
    vector<signed> one(1, 0);
    one.insert(one.end(), a.begin(), a.end());
    auto expected = brute::nextGreater(one);
    for (int i = 0; i < n; ++i) {
        assert(greater[i] == expected[i + 1] - 1);
        int first = -1, kp = -1, kr = n, count = 0;
        for (int j = i - 1; j >= 0; --j) if (a[j] > a[i]) {
            if (++count == 1) first = j;
            if (count == k) kp = j;
        }
        count = 0;
        for (int j = i + 1; j < n; ++j) if (a[j] > a[i] && ++count == k) { kr = j; break; }
        assert(previous[i] == first && kth[i] == kr && kth_prev[i] == kp);
    }
    int mult = rnd(-2, 2), limit = rnd(-5, 5);
    long long good = 0;
    for (int l = 0; l < n; ++l) for (int r = l; r < n; ++r) {
        good += *min_element(a.begin() + l, a.begin() + r + 1) >= limit
             && mult * *max_element(a.begin() + l, a.begin() + r + 1) == r - l + 1;
    }
    assert(mono::count_max_scaled_length(a, mult, limit) == good);

    DirectOr table{a};
    vector<tuple<int,int,int,int>> actual, reference;
    groups::calc(n, [&](int l, int r) { return table.query(l, r); },
                 [&](int i, int l, int r, int value) { actual.emplace_back(i, l, r, value); });
    for (int i = 0; i < n; ++i) {
        int value = 0;
        for (int r = i; r < n; ++r) {
            value |= a[r];
            if (r == i || get<3>(reference.back()) != value) reference.emplace_back(i, r, r, value);
            else get<2>(reference.back()) = r;
        }
    }
    assert(actual == reference);
}

void test_rect() {
    int n = rnd(1, 10), m = rnd(1, 10);
    auto grid = gen::randGrid(n, m, 0, 1);
    prefix::n = n;
    prefix::m = m;
    for (int i = 1; i <= n; ++i) for(int j = 1; j <= m; ++j) prefix::v[i][j] = grid[i][j] ? 'g' : '.';
    prefix::init();
    for (int k = 0; k < 8; ++k) {
        auto [l, c, r, d] = gen::randRect(n, m);
        assert(prefix::query(l, c, r, d) == brute::rectSum(grid, l, c, r, d));
    }
    assert(prefix::query(-2, -2, n + 3, m + 5) == brute::rectSum(grid, 1, 1, n, m));
    assert(prefix::query(n + 1, 0, n + 8, 2) == 0);
}

void test_mo(int n, int seed) {
    vi a = generate_values(n, 0, 7, seed);
    vector<mo::Query> queries;
    vi expected;
    ostringstream input;
    int q = rnd(0, 14);
    input << n << ' ' << q << '\n';
    for (int x : a) input << x << ' ';
    input << '\n';
    vi sweep_ref;
    for (int id = 0; id < q; ++id) {
        auto [l, r] = gen::randRange(n);
        queries.push_back({l - 1, r - 1, id});
        input << l << ' ' << r << '\n';
        vi freq(8);
        int pairs = 0, weighted = 0;
        for (int j = l - 1; j < r; ++j) pairs += freq[a[j]]++;
        for (int value = 0; value < 8; ++value) weighted += value * freq[value] * freq[value];
        sweep_ref.push_back(pairs);
        expected.push_back(weighted);
    }
    assert(mo::MO(queries, a) == expected && mo::MO(queries, a) == expected);
    istringstream in(input.str());
    ostringstream out;
    auto* oldin = cin.rdbuf(in.rdbuf());
    auto* oldout = cout.rdbuf(out.rdbuf());
    mo_sweep::solve();
    cin.rdbuf(oldin);
    cout.rdbuf(oldout);
    istringstream answers(out.str());
    for (auto want : sweep_ref) {
        int got;
        assert(answers >> got);
        assert(got == want);
    }
    int extra;
    assert(!(answers >> extra));

    // Span several 3D Mo blocks to exercise time going forward and backward.
    int size = 2 * mo_time::BLK + 3;
    mo_time::queries.clear();
    mo_time::updates.clear();
    vi live(size + 1);
    for (int j = 1; j <= size; ++j) mo_time::a[j] = live[j] = a[(j - 1) % n];
    vector<long long> ref;
    for (int step = 0; step < 20; ++step) {
        if (gen::randBool()) {
            int pos = rnd(1, size), value = rnd(-7, 9);
            mo_time::updates.push_back({pos, live[pos], value});
            live[pos] = value;
        } else {
            auto [l, r] = gen::randRange(size);
            mo_time::queries.push_back({l, r, (int)mo_time::updates.size(), (int)ref.size()});
            ref.push_back(accumulate(live.begin() + l, live.begin() + r + 1, 0LL));
        }
    }
    for (int pass = 0; pass < 2; ++pass) {
        mo_time::run_mos();
        assert(equal(ref.begin(), ref.end(), mo_time::answers));
        for (int j = 1; j <= size; ++j) assert(mo_time::a[j] == a[(j - 1) % n]);
    }
}

void test_large() {
    const int n = 200000;
    vi a(n, 0);
    merge_tree::SegmentTree count(n);
    count.build(a);
    assert(count.query(0, n - 1, -1) == n);
    bit_range::RangeBIT fenwick(n);
    fenwick.range_add(1, n, 1000000000LL);
    assert(fenwick.range_sum(1, n) == 1000000000LL * n);
    bit_range::RangeBIT wide(2);
    wide.range_add(1, 1, -1);
    wide.range_add(2, 2, 1);
    wide.range_add(1, 1, LLONG_MAX);
    assert(wide.range_sum(1, 1) == LLONG_MAX - 1 && wide.range_sum(1, 2) == LLONG_MAX);
    wide.range_add(1, 1, LLONG_MIN);
    assert(wide.prefix_sum(1) == -2 && wide.prefix_sum(2) == -1);
    wide.range_add(1, 2, LLONG_MAX);
    assert(wide.range_sum(1, 1) == LLONG_MAX - 2);
    wide.range_add(2, 2, -1);
    assert(wide.range_sum(2, 2) == LLONG_MAX);
    const int largest = numeric_limits<int>::max();
    ap::SegmentTree progression(2);
    vi negative(2, -1);
    progression.build(negative);
    progression.update(0, 1, largest / 2 + 1, 0);
    assert(progression.query(0, 1) == largest - 1);
    ap::SegmentTree cancelling(8);
    vi values = {-largest, largest, largest, 0, -largest, 0, 0, 0};
    cancelling.build(values);
    assert(cancelling.query(1, 4) == largest);
    sparse::SparseSegtree huge(1000000001);
    huge.range_set(0, 1000000000, 1);
    huge.range_set(1, 999999999, 0);
    assert(huge.range_sum(0, 1000000000) == 2);
    assert(huge.range_sum(1000000000, 1000000000) == 1);

    vi empty;
    sparse_table::sparse s(empty);
    ordered::OrderedSum os({});
    assert(os.first_k_sum(3) == 0 && os.last_k_sum(3) == 0);
    bit::BIT b(0);
    assert(b.kth(1) == 1);
}

signed main(signed argc, char** argv) {
    int start = argc > 1 ? atoll(argv[1]) : 0;
    int stop = argc > 1 ? start + 1 : 3000;
    for (int seed = start; seed < stop; ++seed) {
        gen::rng.seed(seed);
        int n = rnd(1, 36);
        vi a = generate_values(n, -30, 30, seed);
        test_fenwick(n);
        test_point_trees(a, seed);
        test_lazy_trees(a);
        test_blocks();
        test_static(a);
        test_rect();
        test_mo(n, seed);
    }
    test_large();
    cout << (stop - start) << " range-query seeds and large boundary cases passed\n";
}
