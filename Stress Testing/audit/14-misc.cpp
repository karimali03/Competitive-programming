#include "../../templates/14- Miscellaneous/functions.cpp"
#include "../../templates/14- Miscellaneous/interactive.cpp"
#include "../../templates/14- Miscellaneous/mex.cpp"
#include "../../templates/14- Miscellaneous/dynamic mex.cpp"
#include "../../templates/14- Miscellaneous/overflow.cpp"
#include "../../templates/14- Miscellaneous/randomizer.cpp"
#include "../../templates/14- Miscellaneous/read line.cpp"
#include "../../templates/14- Miscellaneous/split.cpp"
#include "../../templates/14- Miscellaneous/window.cpp"

int seed, checks;

void check(bool ok, const char *expression, int line) {
    ++checks;
    if (ok) return;
    cerr << "seed=" << seed << " line=" << line << " failed: " << expression << '\n';
    exit(1);
}

#define CHECK(...) check(bool(__VA_ARGS__), #__VA_ARGS__, __LINE__)

void check_cost(ll x, ll c) {
    __uint128_t full = __uint128_t(x - 1) * c;
    ll expected = full <= (unsigned long long) INF ? full : INF;
    CHECK(calculateDirectCostMethod1(x, c) == expected);
    CHECK(calculateDirectCostMethod2(x, c) == expected);
}

void check_array() {
    int n = ds_gen::rnd(0, 80);
    auto original = ds_gen::randArr(n, -5, n + 6);
    vi values(original.begin() + 1, original.end());
    DynamicMex state(values);
    CHECK(state.mex() == game_oracle::mex({original.begin() + 1, original.end()}));
    for (int turn = 0; turn < 30; ++turn) {
        int expected = game_oracle::mex({original.begin() + 1, original.end()});
        CHECK(compute_mex(values) == expected);
        CHECK(state.mex() == expected);
        if (n) {
            int i = ds_gen::rnd(0, n - 1), x = ds_gen::rnd(-5, n + 6);
            values[i] = x;
            original[i + 1] = x;
            state.set_value(i, x);
        }
    }

    int groups = ds_gen::rnd(-1, n + 2);
    auto pieces = split(values, groups);
    CHECK(pieces.size() == (size_t)max<int>(2, groups));
    vector<size_t> used(pieces.size());
    for (size_t i = 0; i < values.size(); ++i) {
        size_t part = i % pieces.size();
        CHECK(used[part] < pieces[part].size());
        CHECK(pieces[part][used[part]++] == values[i]);
    }
    for (size_t i = 0; i < pieces.size(); ++i) CHECK(used[i] == pieces[i].size());

    int l = 0, r = -1;
    ll sum = 0;
    vector<int> active(n);
    for (int turn = 0; turn < 25; ++turn) {
        int a = ds_gen::rnd(0, n);
        int b = a - 1;
        if (n && turn % 4 != 0) {
            auto bounds = ds_gen::randRange(n);
            a = bounds.first - 1;
            b = bounds.second - 1;
        }
        move_window(l, r, a, b, [&](int i) {
            CHECK(0 <= i && i < n && !active[i]);
            active[i] = 1;
            sum += values[i];
        }, [&](int i) {
            CHECK(0 <= i && i < n && active[i]);
            active[i] = 0;
            sum -= values[i];
        });
        CHECK(l == a && r == b);
        CHECK(sum == (l > r ? 0 : ds_oracle::rangeSum(original, l + 1, r + 1)));
        for (int i = 0; i < n; ++i) CHECK(active[i] == (a <= i && i <= b));
    }
}

void check_helpers() {
    ll n = ds_gen::rnd(0, 3000), step = ds_gen::rnd(1, 100);
    ll expected = 0;
    for (ll j = step; j <= n; j += step) expected += j;
    CHECK(sum_all(n, step) == expected);
    check_cost(ds_gen::rnd(1, 1'000'000'000'000LL), ds_gen::rnd(0, 1'000'000'000'000LL));

    auto ab = ds_gen::randRange(60), cd = ds_gen::randRange(60);
    bool overlap = false;
    for (int i = ab.first; i <= ab.second; ++i) overlap |= cd.first <= i && i <= cd.second;
    CHECK(intersect({ab.first, ab.second}, {cd.first, cd.second}) == overlap);

    int length = ds_gen::rnd(0, 120);
    string sample = ds_gen::randStr(length, 'a', 'f');
    string dedup;
    for (char c : sample) if (dedup.empty() || c != dedup.back()) dedup.push_back(c);
    uni(sample);
    CHECK(sample == dedup);
    upper(sample);
    for (size_t i = 0; i < sample.size(); ++i) CHECK(sample[i] == dedup[i] - 'a' + 'A');
    lower(sample);
    CHECK(sample == dedup);

    rng.seed(seed);
    ll left = ds_gen::rnd(-4'000'000'000LL, -3'000'000'000LL);
    ll right = ds_gen::rnd(3'000'000'000LL, 4'000'000'000LL);
    ll pick = rand_range(left, right);
    CHECK(left <= pick && pick <= right);
    rng.seed(seed);
    CHECK(rand_range(left, right) == pick);
    char c = rand_char();
    CHECK('a' <= c && c <= 'z');
    vi permutation(50);
    iota(permutation.begin(), permutation.end(), 1);
    auto before = permutation;
    shuffle(permutation);
    sort(permutation.begin(), permutation.end());
    CHECK(permutation == before);

    vi parsed;
    string line;
    for (int i = 0; i < length; ++i) {
        int value = ds_gen::rnd(-1'000'000'000LL, 1'000'000'000LL);
        parsed.push_back(value);
        line += (i % 2 ? "  " : "\t") + to_string(value);
    }
    istringstream input(line + "\n");
    vi record;
    CHECK(read_integer_line(record, input) && record == parsed);
    CHECK(!read_integer_line(record, input) && record == parsed);
}

void check_boundaries() {
    CHECK(sum_all(LLONG_MAX, LLONG_MAX) == LLONG_MAX);
    CHECK(sum_all(2'000'000'000) == 2'000'000'001'000'000'000LL);
    check_cost(LLONG_MAX, LLONG_MAX);
    check_cost(LLONG_MAX, 0);
    check_cost(1, LLONG_MAX);
    check_cost(INF + 1, 1);
    check_cost(INF, 1);
    CHECK(rand_range(LLONG_MIN, LLONG_MIN) == LLONG_MIN);
    CHECK(rand_range(LLONG_MAX, LLONG_MAX) == LLONG_MAX);
    rng.seed(99);
    set<ll> wide;
    for (int i = 0; i < 100; ++i) wide.insert(rand_range(LLONG_MIN, LLONG_MAX));
    CHECK(wide.size() > 1);
    CHECK(*wide.begin() < 0 && *wide.rbegin() > 0);

    string all_bytes;
    for (int i = 0; i <= UCHAR_MAX; ++i) all_bytes.push_back((char)i);
    auto sample = all_bytes;
    upper(sample);
    for (int i = 0; i <= UCHAR_MAX; ++i)
        CHECK((unsigned char)sample[i] == ('a' <= i && i <= 'z' ? i - 'a' + 'A' : i));
    lower(sample);
    for (int i = 0; i <= UCHAR_MAX; ++i)
        CHECK((unsigned char)sample[i] == ('A' <= i && i <= 'Z' ? i - 'A' + 'a' : i));

    istringstream input("20 header\n\n1 -2 X 7\n12");
    int label;
    input >> label;
    discard_line_remainder(input);
    CHECK(label == 20);
    vi record{17};
    CHECK(read_integer_line(record, input) && record.empty());
    CHECK(read_integer_line(record, input) && record == vi{1, -2});
    CHECK(read_integer_line(record, input) && record == vi{12});
    CHECK(!read_integer_line(record, input) && record == vi{12});

    const int n = 200'000;
    vi values(n);
    iota(values.begin(), values.end(), 0);
    CHECK(compute_mex(values) == n);
    DynamicMex state(values);
    CHECK(state.mex() == n);
    for (int i = 0; i < n; ++i) {
        state.set_value(i, -1);
        CHECK(state.mex() == 0);
    }
    for (int i = 0; i < n; ++i) {
        state.set_value(i, i);
        CHECK(state.mex() == i + 1);
    }
    auto parts = split(values, 71);
    CHECK(parts[70].front() == 70);
    int l = 0, r = -1, count = 0;
    auto add_count = [&](int) { ++count; };
    auto remove_count = [&](int) { --count; };
    move_window(l, r, 0, n - 1, add_count, remove_count);
    CHECK(count == n);
    move_window(l, r, n, n - 1, add_count, remove_count);
    CHECK(count == 0);
    move_window(0, 4);
    CHECK(current_l == 0 && current_r == 4);
}

signed main(int32_t argc, char **argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (argc > 1 && string(argv[1]) == "judge") {
        try {
            int x = ask("alpha");
            int y;
            if (!try_ask("beta", y)) return 3;
            ans(x, y);
        } catch (const runtime_error &) {
            return 2;
        }
        return 0;
    }
    int count = argc > 1 ? stoll(argv[1]) : 3000;
    int first = argc > 2 ? stoll(argv[2]) : 1;
    for (seed = first; seed < first + count; ++seed) {
        ds_gen::rng.seed(seed);
        check_array();
        check_helpers();
    }
    check_boundaries();
    cout << "PASS " << count << " seeds, " << checks << " checks\n";
}
