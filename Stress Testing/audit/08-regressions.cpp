#include <bits/stdc++.h>
using namespace std;
#define int long long
#define vi vector<int>
#define ll long long
#define ln "\n"
template<class T> istream& operator>>(istream& in, vector<T>& a) {
    for (auto& x : a) in >> x;
    return in;
}
#define f(i,a,b) for(int i=(a); i<(b); ++i)
namespace merge_sort {
#include "segement tree/merge.cpp"
}
namespace max_sub {
#include "segement tree/max subarray.cpp"
}
namespace iter_sub {
#include "Iterative Segment Tree/maxsub.cpp"
}
namespace sqrt_max {
#include "SQRT Decomposition/SQRT Decomposition.cpp"
}
namespace extrema {
#include "segement tree/max min.cpp"
}
namespace iter_extrema {
#include "segement tree/iterative.cpp"
}
namespace prefix {
#include "2d_prefix.cpp"
}
namespace mo {
#include "SQRT Decomposition/Mo Algoritm.cpp"
}
namespace lazy {
#include "segement tree/lazy.cpp"
}
namespace lazy_sub {
#include "segement tree/lazy iterative.cpp"
}
namespace lifting {
#include "Binary Lifting/lifting.cpp"
}
namespace ordered {
#include "BIT/Ordered Sum.cpp"
}

namespace lazy_min {
#ifdef AUDIT_BASELINE
// Let the old DP example compile so the tree itself can be exercised.
using std::max;
long long max(signed a, long long b) { return std::max((long long)a, b); }
#endif
#include "Iterative Segment Tree/lazy.cpp"
}
namespace ap {
#include "segement tree/AP Seg Tree.cpp"
}
namespace affine {
#include "segement tree/Affine seg tree.cpp"
}
namespace split_tree {
#include "Iterative Segment Tree/mx mn.cpp"
}
namespace sparse {
#define main cli
#include "segement tree/sparse.cpp"
#undef main
}

signed main(signed argc, char** argv) {
    assert(argc == 2);
    string t = argv[1];
    if (t == "merge") {
        vi a{1, 2, 3};
        merge_sort::SegmentTree s(3);
        s.build(a);
        assert(s.query(2, 2, 0) == 1);
    } else if (t == "max-sub") {
        vi a{-5, -10};
        max_sub::SegmentTree s(2);
        s.build(a);
        assert(s.query(0, 0).sum == -5);
    } else if (t == "iter-sub") {
        vi a{-5};
        iter_sub::SegmentTree s(1);
        s.build(a);
        assert(s.query(0, 0).ans == -5);
    } else if (t == "sqrt-stale") {
        vi a(601, 0);
        a[301] = 5;
        sqrt_max::SQRT s(a);
        s.update(301, 3);
        assert(s.query(0, 600).first == 3);
    } else if (t == "sqrt-negative") {
        vi a{-5};
        sqrt_max::SQRT s(a);
        assert(s.query(0, 0) == make_pair(-5LL, 0LL));
    } else if (t == "min-search") {
        vi a{3, 1};
        extrema::SegmentTree s(2, false);
        s.build(a);
        assert(s.query2(0, 1, 2) == make_pair(1LL, 1LL));
    } else if (t == "search-negative-one") {
        vi a{-1, 0};
        extrema::SegmentTree s(2, true);
        s.build(a);
        assert(s.query2(0, 1, -1) == make_pair(-1LL, 0LL));
    } else if (t == "extrema-update") {
        vi a{1, 2};
        extrema::SegmentTree s(2, true);
        s.build(a);
        s.update(1, 3);
        assert(s.query(0, 1).idx == 1);
    } else if (t == "iter-extrema-identity") {
        vi a{-3000000000LL};
        iter_extrema::IterativeSegmentTree s(1, true);
        s.build(a);
        assert(s.query1(0, 0).idx == 0);
    } else if (t == "rect") {
        prefix::n = prefix::m = 1;
        prefix::v[1][1] = 'g';
        prefix::init();
        assert(prefix::query(-4, 1, -2, 1) == 0);
    } else if (t == "mo-repeat") {
        vi a{2};
        vector<mo::Query> q{{0, 0, 0}};
        assert(mo::MO(q, a)[0] == 2 && mo::MO(q, a)[0] == 2);
    } else if (t == "lazy-rebuild") {
        vi a(4, 0);
        lazy::SegmentTree s(4);
        s.build(a);
        s.update(0, 3, 7);
        s.build(a);
        assert(s.query(0, 0).val == 0);
    } else if (t == "lazy-sub-rebuild") {
        vi a(2, 0);
        lazy_sub::SegmentTree s(2);
        s.build(a);
        s.update_range(0, 1, -7);
        s.build(a);
        assert(s.query(0, 0).ans == 0);
    } else if (t == "lifting-dummy") {
        lifting::BinaryLifting s(2, {0, 2, 0}, 0);
        assert(s.count_jumps_to_target(1, 2) == 1);
    } else if (t == "ordered-overlarge") {
        ordered::OrderedSum s({7});
        s.add(1, 1);
        assert(s.first_k_sum(2) == 7);
    } else if (t == "lazy-min-identity") {
        lazy_min::SegTree s(1);
        s.build();
        s.update(0, 0, 10000000000000001LL);
        assert(s.query(0, 0) == 10000000000000001LL);
    } else if (t == "lazy-min-rebuild") {
        lazy_min::SegTree s(4);
        s.build();
        s.update(0, 3, 5);
        s.build();
        assert(s.query(0, 0) == 0);
    } else if (t == "ap-overflow") {
        assert(ap::get_ap_sum(0, 0, 4000000000LL) == 0);
    } else if (t == "ap-offset-overflow") {
        vi a(4, 0);
        ap::SegmentTree s(4);
        s.build(a);
        s.update(0, 0, 3, 0, 2, -LLONG_MAX, LLONG_MAX);
        assert(s.query(2, 2) == LLONG_MAX && s.query(0, 2) == 0);
    } else if (t == "ap-rebuild") {
        vi a(2, 0);
        ap::SegmentTree s(2);
        s.build(a);
        s.update(0, 1);
        s.build(a);
        assert(s.query(0, 0) == 0);
    } else if (t == "affine-rebuild") {
        vi a(2, 0);
        affine::SegmentTree s(2);
        s.build(a);
        s.range_add(0, 1, 7);
        s.build(a);
        assert(s.query(0, 0) == 0);
    } else if (t == "dyadic-identity") {
        vi a{10};
        split_tree::SegmentTree s(1);
        s.build(a);
        auto node = s.query(0, 0);
        assert(node.len == 1 && node.mx == 10 && node.need == 0);
    } else if (t == "sparse-assign-zero") {
        sparse::SparseSegtree s(3);
        s.range_set(0, 2, 1);
        s.range_set(1, 1, 0);
        assert(s.range_sum(0, 2) == 2);
    } else {
        assert(false);
    }
}
