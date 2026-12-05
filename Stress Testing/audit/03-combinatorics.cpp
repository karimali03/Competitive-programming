#include <bits/stdc++.h>
using namespace std;

namespace generator {
#define main lib_generator_main
#include "../lib/combinatorics/gen.cpp"
#undef main
}

namespace brute {
#define main lib_brute_main
#include "../lib/combinatorics/brute.cpp"
#undef main
}

#define solve notes_solve
#define main notes_main
#include "../../templates/01- Notes/main.cpp"
#undef main
#undef solve
#ifdef PLAIN_INT
#undef int
#endif
#define main motzkin_main
#include "../../templates/03- Combinatorics/motzkin_numbers.cpp"
#undef main

namespace modular {
#include "../../templates/03- Combinatorics/nCr with mod.cpp"
}
namespace derangement {
#include "../../templates/03- Combinatorics/Derangement.cpp"
}
#include "../../templates/03- Combinatorics/nCr.cpp"
#include "../../templates/03- Combinatorics/count groups.cpp"
#include "../../templates/03- Combinatorics/Finding Power of Factorial Divisor.cpp"
#include "../../templates/03- Combinatorics/Lucas.cpp"
#include "../../templates/03- Combinatorics/Probability/Bayesian.cpp"
#include "../../templates/03- Combinatorics/Probability/EV.cpp"
#include "../../templates/03- Combinatorics/combinatorics laws.cpp"

using generator::rnd;
static long long checks = 0, seed = 0;

void check(bool condition, const char *name) {
    ++checks;
    if (!condition) {
        cerr << "FAIL seed=" << seed << " case=" << name << '\n';
        exit(1);
    }
}

vector<vi> pascal_mod(int n, int p) {
    vector<vi> table(n + 1, vi(n + 1));
    table[0][0] = 1;
    for (int i = 1; i <= n; ++i) {
        table[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            table[i][j] = (table[i - 1][j - 1] + table[i - 1][j]) % p;
    }
    return table;
}

// Small k with large n. Strip factors of p before multiplying residues.
long long choose_large_oracle(long long n, int k, int prime) {
    long long upper = 1, lower = 1;
    int valuation = 0;
    for (int i = 1; i <= k; ++i) {
        long long a = n - k + i, b = i;
        while (a % prime == 0) a /= prime, ++valuation;
        while (b % prime == 0) b /= prime, --valuation;
        upper = upper * (a % prime) % prime;
        lower = lower * (b % prime) % prime;
    }
    if (valuation > 0) return 0;
    for (int x = 0; x < prime; ++x)
        if (x * lower % prime == upper) return x;
    abort();
}

long long exact_factorial(int n) {
    long long product = 1;
    for (int i = 2; i <= n; ++i) product *= i;
    return product;
}

void boundaries() {
    modular::INIT();
    derangement::init_derangement();
    check(nCrNoOverFlow(66, 33) == 7219428434016265740LL, "large representable nCr");
    check(nCrNoOverFlow(LLONG_MAX, 1) == LLONG_MAX, "largest n choose 1");
    check(nCrNoOverFlow(-1, 0) == 0 && nCrNoOverFlow(4, -1) == 0, "invalid exact nCr");
    check(modular::nCr(-1, 0) == 0 && modular::nCr(5, -1) == 0 && modular::catalan(-1) == 0,
          "invalid modular inputs");
    check(modular::nCr(modular::N - 1, 1) == modular::N - 1, "factorial table last index");
    check(modular::nCr(modular::N - 1, modular::N - 1) == 1, "factorial table extreme k");
    check(modular::starsAndBarsBounds(9, 36, 0, 1) == 94143280, "native int residue overflow");
    int largest = numeric_limits<int>::max();
    check(modular::starsAndBarsBounds(0, 1, 0, largest) == 1, "upper bound width");
    check(modular::starsAndBarsLowerBound(2, 2, largest) == 0, "lower bound shift");
    check(modular::starsAndBars(0, 0) == 1 && modular::starsAndBarsNoEmpty(0, 0) == 1
          && modular::starsAndBarsBounds(0, 0, 0, 0) == 1, "empty assignment");
    auto factors = factorize(2147483647);
    check(factors.size() == 1 && factors[2147483647] == 1, "trial division near int max");
#ifndef PLAIN_INT
    check(exponent_in_factorial(3000000000LL, 2) == 2999999988LL, "valuation above INT_MAX");
#endif
    check(exponent_in_factorial(12, 1) == -1, "unbounded valuation");
    check(abs(next_prob(largest, largest) - 0.5) < 1e-12, "Bayes integer overflow");
    long double all_successes = 1.0L - 1.0L / (largest + 2.0L);
    check(abs(next_prob_day(largest, largest) - all_successes) < 1e-12, "Bayes day overflow");
    check(abs(Beta(DBL_MAX, DBL_MAX).next_prob() - 0.5) < 1e-12, "wide prior");
    check(LucasBinomial(2).choose(LLONG_MAX, LLONG_MAX / 3) == 1, "binary Lucas at LLONG_MAX");
    check(LucasBinomial(7).choose(100, 3) == 0, "Lucas digit carry");
    check(LucasBinomial(3).choose(4, -1) == 0, "invalid Lucas k");

    derangement::der[2] = -5;
    derangement::init_derangement();
    long long der_ref = 1;
    for (int n = 1; n < derangement::N; ++n) {
        der_ref = (n * der_ref + ((n & 1) ? -1 : 1) + derangement::MOD) % derangement::MOD;
        check(derangement::der[n] == der_ref, "full derangement table and reset");
    }
    modular::fact[5] = -5;
    modular::INIT();
    check(modular::nCr(5, 2) == 10, "factorial table reset");

    const int size = 1000000;
    auto motzkin = motzkin_linear(size);
    long long motzkin_ref = 0;
    for (int pairs = 0; pairs <= size / 2; ++pairs)
        motzkin_ref = (motzkin_ref + 1LL * modular::nCr(size, 2 * pairs)
                     * modular::catalan(pairs)) % modular::MOD;
    check(motzkin.size() == size + 1 && motzkin[size] == motzkin_ref, "million-element Motzkin");
}

void run(const vector<vector<vi>>& pascal) {
    auto [n,k] = generator::randNK(12);
    auto choose = brute::binomB(n, k, 0);
    check(nCrNoOverFlow(n, k) == choose && modular::nCr(n, k) == choose, "binomial masks");
    check(binomialCoeff(n, k)[n][k] == choose, "Pascal masks");
    check(modular::nPr(n, k) == choose * exact_factorial(k) % modular::MOD, "ordered selections");

    int catalan_n = rnd(0, 6), der_n = rnd(0, 7);
    check(modular::catalan(catalan_n) == brute::catalanB(catalan_n), "Catalan brackets");
    check(derangement::der[der_n] == brute::derangeB(der_n), "derangement permutations");
    int motzkin_n = rnd(0, 10);
    auto motzkin_count = brute::motzkinWalksB(motzkin_n);
    check(motzkin_linear(motzkin_n).back() == motzkin_count
          && motzkin_quadratic(motzkin_n).back() == motzkin_count, "Motzkin walks");

    int balls = rnd(0, 12), boxes = rnd(0, 6), lo = rnd(0, 3), hi = rnd(lo, 6);
    check(modular::starsAndBars(balls, boxes) == brute::compositionsB(balls, boxes, 0),
          "empty boxes compositions");
    check(modular::starsAndBarsNoEmpty(balls, boxes) == brute::compositionsB(balls, boxes, 1),
          "nonempty boxes compositions");
    check(modular::starsAndBarsLowerBound(balls, boxes, lo) == brute::compositionsB(balls, boxes, lo),
          "shifted boxes compositions");
    check(modular::starsAndBarsBounds(balls, boxes, lo, hi) == brute::boundedCompositionsB(balls, boxes, lo, hi),
          "bounded boxes compositions");

    auto raw = generator::randVec(rnd(0, 7), 0, 9);
    vi groups(raw.begin(), raw.end());
    vector<long long> counts(groups.size() + 4);
    for (size_t mask = 0; mask < (size_t(1) << groups.size()); ++mask) {
        long long ways = 1;
        for (size_t i = 0; i < groups.size(); ++i)
            if (mask >> i & 1) ways *= groups[i];
        counts[__builtin_popcountll(mask)] += ways;
    }
    check(countPairsAndTriples(groups) == make_pair(counts[2], counts[3]), "group pair/triple masks");
    for (size_t take = 0; take < counts.size(); ++take)
        check(countFromDistinctGroups(groups, take) == counts[take], "group size k masks");

    int factorial_n = rnd(0, 20), base = rnd(2, 80), power = 0;
    long long remaining = exact_factorial(factorial_n);
    while (remaining % base == 0) remaining /= base, ++power;
    check(exponent_in_factorial(factorial_n, base) == power, "factorial direct divisions");

    const vi primes = {2, 3, 5, 7, 11, 13, 17, 19};
    int j = rnd(0, primes.size() - 1);
    LucasBinomial lucas(primes[j]);
    int nn = rnd(0, 200), kk = rnd(0, nn);
    check(lucas.choose(nn, kk) == pascal[j][nn][kk], "Lucas Pascal modulo prime");
    long long big = LLONG_MAX - rnd(0, 1000000);
    int small = rnd(0, 10);
    check(lucas.choose(big, small) == choose_large_oracle(big, small, primes[j]), "Lucas wide valuation");

    int days = rnd(0, 26), success = rnd(0, days);
    double expected = (success + 1.0) / (days + 2.0);
    Beta beta;
    for (int i = 0; i < success; ++i) beta.success();
    for (int i = success; i < days; ++i) beta.failure();
    check(abs(next_prob(success, days - success) - expected) < 1e-12
          && abs(next_prob(1, 1, success, days - success) - expected) < 1e-12
          && abs(giant_prob(days, success) - expected) < 1e-12
          && abs(beta.next_prob() - expected) < 1e-12, "uniform posterior prediction");
    for (double mass : generic_dp(days))
        check(abs(mass - 1.0 / (days + 1)) < 1e-12, "uniform Beta-binomial distribution");
}

signed main(int32_t argc, char **argv) {
    long long tests = argc > 1 ? atoll(argv[1]) : 3000;
    long long first = argc > 2 ? atoll(argv[2]) : 1;
    boundaries();
    vector<vector<vi>> pascal;
    for (int p : {2, 3, 5, 7, 11, 13, 17, 19}) pascal.push_back(pascal_mod(200, p));
    for (seed = first; seed < first + tests; ++seed) {
        generator::rng.seed(seed);
        run(pascal);
    }
    cout << "PASS " << tests << " seeds, " << checks << " assertions\n";
}
