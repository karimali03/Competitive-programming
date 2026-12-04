#include <bits/stdc++.h>
using namespace std;

#ifdef WIDE_INT
#define int long long
#endif

#include "../../templates/06- Graph Theory/Flow/Dinic.cpp"
#include "../../templates/06- Graph Theory/Flow/Lower Bound.cpp"
#include "../../templates/06- Graph Theory/Flow/MCMF.cpp"

bool check(bool ok, const char *name) {
    if (!ok) cerr << "FAIL " << name << '\n';
    return ok;
}

bool check_limits() {
    const auto high = LLONG_MAX;
    LowerBoundFlow lower_max(2), lower_min(2);
    lower_max.add_edge(0, 1, high, high);
    lower_min.add_edge(0, 1, high, high);
    bool ok = check(lower_max.max_flow(0, 1) == make_pair(true, high), "lower-bound max");
    ok &= check(lower_min.min_flow(0, 1) == make_pair(true, high), "lower-bound min");

    MCMF free_flow(2), profitable(2);
    free_flow.add_edge(0, 1, high, 0);
    profitable.add_edge(0, 1, high, -1);
    ok &= check(free_flow.min_cost_flow(0, 1) == make_pair(high, 0LL), "min-cost max flow");
    ok &= check(profitable.min_cost_profitable_flow(0, 1) == make_pair(high, -high),
                "profitable flow");
    return ok;
}

bool check_witness(const string &kind) {
    LowerBoundFlow flow(2);
    flow.add_edge(0, 1, 0, LLONG_MAX);
    flow.add_edge(0, 1, 0, 3);
    flow.add_edge(1, 0, 3, 3);
    if (!check(flow.max_flow(0, 1) == make_pair(true, LLONG_MAX), "net max flow")) return false;
    if (kind == "cut") {
        auto cut = flow.getMinCut(0);
        return check(cut.value == LLONG_MAX && cut.forward == vector<int>{0, 1}
                     && cut.backward == vector<int>{2}, "min-cut witness");
    }
    __int128_t sum = 0;
    for (const auto &[path, amount] : flow.get_flow_paths(0, 1)) {
        if (!check(path == vector<int>{0, 1} && amount > 0, "path witness")) return false;
        sum += amount;
    }
    return check(sum == LLONG_MAX, "net path amount");
}

signed main(int32_t argc, char **argv) {
    string kind = argc > 1 ? argv[1] : "limits";
    bool ok = kind == "limits" ? check_limits() : check_witness(kind);
    if (ok) cout << "PASS wide flow " << kind << '\n';
    return !ok;
}
