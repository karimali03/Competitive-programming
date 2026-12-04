namespace ng = Numbergen;
namespace nb = Numberbrute;
namespace vg = Numericalgen;
namespace vb = Numericalbrute;

namespace wide_fwht {
long long mod;
#include "../../templates/07- Number Theory/Polynomials/FWHT.cpp"
}

// Each count is the number of independent deterministic inputs for the group.
const int cases = 3000;
const unsigned long long seed = 0xACFC07;
#define CHECK(condition) do { if (!(condition)) { \
    cerr << __func__ << " failed at line " << __LINE__ << ": " << #condition << endl; \
    abort(); \
} } while (false)

int canonical(__int128_t x, int mod) {
    int y = x % mod;
    return y < 0 ? y + mod : y;
}

void test_gcd() {
    CHECK(gcd::bin_gcd(1LL << 45, 1LL << 46) == (1LL << 45));
    CHECK(gcd::LCM(0, 0) == 0);
    CHECK(gcd::gcd(-2, -4) == 2);
    CHECK(gcd::gcd(LLONG_MIN, -1) == 1);
    CHECK(gcd::bin_gcd(LLONG_MIN, 2) == 2);
    for (int i = 0; i < cases; ++i) {
        int a = ng::rnd(-1000, 1000), b = ng::rnd(-1000, 1000);
        int want = nb::gcdB(abs(a), abs(b));
        CHECK(gcd::gcd(a, b) == want && gcd::bin_gcd(a, b) == want);
        CHECK(gcd::LCM(a, b) == (!a || !b ? 0 : nb::lcmB(abs(a), abs(b))));
    }
}

void test_bezout() {
    CHECK(bezout::find_all_solutions(0, 0, 0, -2, 2, -1, 1) == 15);
    CHECK(bezout::find_all_solutions(0, 2, 4, 0, 3, 0, 4) == 4);
    CHECK(bezout::find_all_solutions(2, 0, 4, 0, 3, 0, 4) == 5);
    CHECK(bezout::find_all_solutions(LLONG_MIN, 1, 1, 0, 0, 1, 1) == 1);
    for (int i = 0; i < cases; ++i) {
        int a = ng::rnd(-12, 12), b = ng::rnd(-12, 12), c = ng::rnd(-50, 50);
        int x, y, g;
        g = bezout::EEA(a, b, x, y);
        CHECK(g == nb::gcdB(abs(a), abs(b)) && a*x + b*y == g);
        bool found = bezout::find_any_solution(a, b, c, x, y, g);
        CHECK(found == (g ? c % g == 0 : c == 0));
        if (found) CHECK(a*x + b*y == c);
        int lx = ng::rnd(-8, 3), rx = ng::rnd(-3, 8);
        int ly = ng::rnd(-8, 3), ry = ng::rnd(-3, 8);
        int want = 0;
        for (int u = lx; u <= rx; ++u) for (int v = ly; v <= ry; ++v) want += a*u + b*v == c;
        CHECK(want == bezout::find_all_solutions(a, b, c, lx, rx, ly, ry));
    }
}

void test_inverse() {
    CHECK(inverse::modInverse(-3, 7) == 2);
    CHECK(inverse::modInverse(-1, LLONG_MAX) == LLONG_MAX - 1);
    CHECK((inverse::solveCongruence(4, 2, 6) == pair<int,int>{2,3}));
    for (int i = 0; i < cases; ++i) {
        int a = ng::rnd(-500, 500), b = ng::rnd(-500, 500), m = ng::rnd(1, 140);
        CHECK(inverse::modInverse(a, m) == nb::modInvB(canonical(a, m), m));
        vector<int> solutions;
        for (int x = 0; x < m; ++x) if (canonical(a*x, m) == canonical(b, m)) solutions.push_back(x);
        auto [x, period] = inverse::solveCongruence(a, b, m);
        if (solutions.empty()) CHECK(x == -1 && period == -1);
        else {
            CHECK(x == solutions.front() && period == m / (int)solutions.size());
            for (int k = 0; k < (int)solutions.size(); ++k) CHECK(x + period*k == solutions[k]);
        }
    }
}

void test_crt() {
    CHECK((crt64::crt({-1}, {7}) == pair<int,int>{6,7}));
    CHECK((crt64::crt({}, {}) == pair<int,int>{0,1}));
    CHECK((crt64::crt({-2, 0}, {LLONG_MAX, 2}) == pair<int,int>{-1,0}));
    CHECK((crt64::crt({LLONG_MAX, LLONG_MIN}, {LLONG_MAX, LLONG_MAX}) == pair<int,int>{-1,-1}));
    CHECK(crt64::modular_multiply(LLONG_MAX - 1, LLONG_MAX - 1, LLONG_MAX) == 1);
    auto [wide_x, wide_period] = crt_wide::crt128({-2, -2, -2}, {LLONG_MAX, 2, 3});
    CHECK(wide_period == (__int128_t)LLONG_MAX*6 && wide_x == wide_period - 2);
    auto overflow = crt_wide::crt128({0,0,0}, {LLONG_MAX, LLONG_MAX - 1, LLONG_MAX - 2});
    CHECK(overflow.first == -1 && overflow.second == 0);
    ostringstream stream;
    crt_wide::operator<<(stream, numeric_limits<__int128_t>::min());
    CHECK(stream.str() == "-170141183460469231731687303715884105728");
    for (int i = 0; i < cases; ++i) {
        int m = ng::rnd(1, 70), n = ng::rnd(1, 70);
        int a = ng::rnd(-500, 500), b = ng::rnd(-500, 500);
        if (i % 2 == 0) {
            auto c = ng::randCRT(70);
            a = c[0], m = c[1], b = c[2], n = c[3];
        }
        int x = nb::crtB(a, m, b, n);
        pair<int,int> expected = x == -1 ? make_pair(-1LL, -1LL) : make_pair(x, std::lcm(m, n));
        CHECK(crt64::crt({a,b},{m,n}) == expected);
        CHECK(crt_wide::crt({a,b},{m,n}) == expected);
    }
}

void test_mod_ops() {
    int p = mod_ops::mod;
    CHECK(mod_ops::sub(-p + 1, p - 1) == 2);
    CHECK(mod_ops::modinv(3, 7) == 5);
    CHECK(mod_ops::fp(LLONG_MAX, 0, 1) == 0);
    for (int i = 0; i < cases; ++i) {
        int a = ng::rnd(-3*p, 3*p), b = ng::rnd(-3*p, 3*p), e = ng::rnd(0, 80);
        CHECK(mod_ops::add(a, b) == canonical(a+b, p));
        CHECK(mod_ops::sub(a, b) == canonical(a-b, p));
        CHECK(mod_ops::mul(a, b) == canonical((__int128_t)a*b, p));
        CHECK(mod_ops::fp(a, e) == nb::modpowB(canonical(a,p), e, p));
        if (b % p) CHECK(mod_ops::mul(mod_ops::divison(a,b), b) == canonical(a,p));
    }
}

void test_quotients_and_floor_sum() {
    CHECK(quotients::maximize_modulo(20, 5) == 2);
    CHECK(quotients::maximize_modulo(LLONG_MAX, 2) == 1);
    CHECK(floor_sum_case::floor_sum(4, 3, 2, 1) == 4);
    CHECK(floor_sum_case::floor_sum(LLONG_MAX, LLONG_MAX, LLONG_MAX, LLONG_MAX) ==
          (__int128_t)LLONG_MAX * ((__int128_t)LLONG_MAX + 1) / 2);
    for (int i = 0; i < cases; ++i) {
        int y = ng::rnd(0, 5000), m = ng::rnd(0, 200);
        int best = -1;
        for (int k = 2; k <= m; ++k) best = max(best, y % k);
        CHECK(quotients::maximize_modulo(y, m) == best);
        int n = ng::rnd(0, 100), a = ng::rnd(0, 500), b = ng::rnd(0, 500);
        ++m;
        CHECK(floor_sum_case::floor_sum(n,m,a,b) == nb::divsumB(n,b,a,m));
        int count = 0, rem = ng::rnd(0, m - 1);
        for (int k = 0; k <= y; ++k) count += k % m == rem;
        CHECK(quotients::count(m, rem, y) == count);
    }
}

void test_primes_and_divisors() {
    using namespace primes_case;
    CHECK(totient::phi_1_to_n(0) == vector<int>{0});
    auto phi = totient::phi_1_to_n(900);
    auto divisors_table = divisors_case::divisors_up_to(900);
    primes_case::sieve();
    size_t size = primes.size();
    primes_case::sieve();
    CHECK(primes.size() == size && is_sorted(primes.begin(), primes.end()));
    SPF();
    LPF();
    CHECK(prime[N - 1] == nb::isPrimeB(N - 1));
    CHECK(fact_list(N - 1) == nb::factorB(N - 1));
    divisors_case::v = {{2,62}};
    divisors_case::divisors.clear();
    divisors_case::get_divisors(0);
    CHECK(divisors_case::divisors.size() == 63 && divisors_case::divisors.back() == (1LL << 62));
    for (int i = 0; i < cases; ++i) {
        int n = ng::rnd(1, 900);
        CHECK((bool)prime[n] == nb::isPrimeB(n) && isprime(n) == nb::isPrimeB(n));
        auto factors = nb::factorB(n);
        map<int,int> counts;
        for (int p : factors) ++counts[p];
        CHECK(fact(n) == counts && fast_fact(n) == counts && fact_list(n) == factors);
        CHECK(primes_case::p[n] == (int)factors.size());
        if (!factors.empty()) CHECK(spf[n] == factors.front() && lpf[n] == factors.back());
        auto expected = nb::divisorsB(n);
        auto trial = divisors_case::divisiors(n);
        sort(trial.begin(), trial.end());
        CHECK(trial == expected && divisors_table[n] == expected);
        divisors_case::v.assign(counts.begin(), counts.end());
        divisors_case::divisors.clear();
        divisors_case::get_divisors(0);
        sort(divisors_case::divisors.begin(), divisors_case::divisors.end());
        CHECK(divisors_case::divisors == expected);
        CHECK(totient::phi(n) == nb::phiB(n) && phi[n] == nb::phiB(n));
    }
}

void test_sums_and_bases() {
    CHECK(sums::sum1ToN(4000000000LL) == 8000000002000000000LL);
    CHECK(sums::sumGP(1, 2, 63) == LLONG_MAX);
    CHECK(sums::sumGP(1, 2, 55) == (1LL << 55) - 1);
    CHECK(sums::logFactorial(0) == 0);
    CHECK(sums::harmonicSum(1000) > 7.48 && sums::harmonicSum(1000) < 7.49);
    for (int i = 0; i < cases; ++i) {
        int n = ng::rnd(0, 16), a = ng::rnd(-30, 30), d = ng::rnd(-30, 30), r = ng::rnd(-4, 4);
        int s1 = 0, s2 = 0, s3 = 0, so = 0, se = 0, ap = 0, gp = 0, cur = a;
        for (int j = 1; j <= n; ++j) {
            s1 += j, s2 += j*j, s3 += j*j*j;
            so += 2*j - 1, se += 2*j, ap += a + (j - 1)*d;
            gp += cur, cur *= r;
        }
        CHECK(sums::sum1ToN(n) == s1 && sums::sumSquares(n) == s2 && sums::sumCubes(n) == s3);
        CHECK(sums::sumOdd(n) == so && sums::sumEven(n) == se);
        CHECK(sums::sumAP(a,d,n) == ap && sums::sumGP(a,r,n) == gp);
        int base = ng::rnd(2,16), x = ng::rnd(0, 1000000000);
        string s = bases::fromDecimal(x, base);
        CHECK(stoll(s, nullptr, base) == x && bases::toDecimal(s, base) == x);
    }
    CHECK(bases::toDecimal(bases::fromDecimal(LLONG_MAX, 2), 2) == LLONG_MAX);
}

void test_manhattan() {
    CHECK(manhattan::maxManhattanDistance({}) == 0);
    CHECK(manhattan::maxManhattanDistance({{LLONG_MAX, LLONG_MAX},{LLONG_MAX - 1, LLONG_MAX - 2}}) == 3);
    for (int i = 0; i < cases; ++i) {
        vector<pair<int,int>> points;
        for (int n = ng::rnd(0, 15); n--;)
            points.emplace_back(ng::rnd(-400,400), ng::rnd(-400,400));
        int expected = 0;
        for (auto [x,y] : points) for (auto [u,v] : points)
            expected = max(expected, abs(x-u) + abs(y-v));
        CHECK(manhattan::maxManhattanDistance(points) == expected);
    }
}

void test_matrix() {
    for (int i = 0; i < cases; ++i) {
        int n = vg::rnd(1,5), k = vg::rnd(0,12);
        auto input = vg::randMat(n,n,0,25);
        matrix::Matrix a(n,n);
        a.a = input;
        CHECK(matrix::expo(a, k).a == vb::matPowB(input,k,matrix::MOD));
        CHECK(a.a == input && matrix::expo(a, 1).a == input);
        auto transpose = input;
        matrix::trans(transpose,n);
        for (int j = 0; j < n; ++j) for (int c = 0; c < n; ++c)
            CHECK(input[j][c] == transpose[c][j]);

        vector<int> perm(n), seq = vg::randVL(n, -300, 300);
        iota(perm.begin(), perm.end(), 0);
        vg::shuf(perm);
        vector<int> current = seq;
        for (int j = 0; j < k; ++j) {
            auto previous = current;
            for (int c = 0; c < n; ++c) current[c] = previous[perm[c]];
        }
        CHECK(matrix::permute(seq, perm, k) == current);
        CHECK(matrix::permute_cycles(seq, perm, k) == current);
    }
    CHECK(matrix::permute_cycles({10,20,30}, {1,2,0}, LLONG_MAX) == (vector<int>{20,30,10}));
    matrix::Matrix a(1,1);
    a.a[0][0] = LLONG_MIN;
    CHECK(matrix::expo(a, 1).a[0][0] == canonical(LLONG_MIN, matrix::MOD));
}

void test_fft_and_polynomials() {
    CHECK(fft::mul_two_big_int("000", "009") == "0");
    CHECK(fft::power_of_big_int("99", 0) == "1");
    CHECK(polynomial::multiply({}, {1, 2}, 100).empty());
    CHECK(polynomial::multiply({1}, {1}, -1).empty());
    CHECK(polynomial::multiply({1}, {1}, LLONG_MAX) == vector<int>{1});
    for (int i = 0; i < cases; ++i) {
        auto a = vg::randVL(vg::rnd(0,24), -500, 500), b = vg::randVL(vg::rnd(0,24), -500, 500);
        auto expected = vb::polyMulB(a, b);
        auto actual = fft::multiply(a, b);
        CHECK(actual.size() >= expected.size());
        CHECK(equal(expected.begin(), expected.end(), actual.begin()));
        CHECK(all_of(actual.begin() + expected.size(), actual.end(), [](int x){return x == 0;}));
        int limit = vg::rnd(-1,30);
        if ((int)expected.size() > limit + 1) expected.resize(limit + 1);
        CHECK(polynomial::multiply(a, b, limit) == expected);

        int u = vg::rnd(0,100000000), v = vg::rnd(0,100000000);
        CHECK(fft::mul_two_big_int("00" + to_string(u), to_string(v)) == to_string(u*v));
        int p = vg::rnd(0,7), w = vg::rnd(0,30), power = 1;
        for (int e = 0; e < p; ++e) power *= w;
        CHECK(fft::power_of_big_int(to_string(w), p) == to_string(power));

        vector<complex<double>> z(1 << vg::rnd(0,4));
        for (auto& x : z) x = {double(vg::rnd(-20,20)), double(vg::rnd(-20,20))};
        auto dft = vb::dftB(z);
        auto recursive = z, iterative = z;
        fft::fft_recursive(recursive, false), fft::fft(iterative, false);
        for (size_t j = 0; j < z.size(); ++j) {
            CHECK(abs(recursive[j] - dft[j]) < 1e-9);
            CHECK(abs(iterative[j] - dft[j]) < 1e-9);
        }
        fft::fft_recursive(recursive, true), fft::fft(iterative, true);
        for (size_t j = 0; j < z.size(); ++j) {
            CHECK(abs(recursive[j] - z[j]) < 1e-9);
            CHECK(abs(iterative[j] - z[j]) < 1e-9);
        }
    }
}

void test_modular_convolutions() {
    constexpr int p = 998244353, q = 1000000007;
    CHECK(ntt::conv({}, 0LL) == vector<int>{1});
    CHECK(ntt::conv({5,6}, 0LL) == vector<int>{1});
    CHECK(ntt::poly_pow({2,3}, 1) == (vector<int>{2,3}));
    CHECK(ntt::poly_pow({2,3}, 4, -1).empty());
    CHECK(ntt::poly_pow({}, 3).empty());
    CHECK(ntt_crt::convolution_mod_1e9p7({-1}, {1}) == vector<int>{q - 1});
    CHECK(ntt::CRT(-1, 5, -1, 7) == 34);
    CHECK(ntt::CRT(1, 2, 4294967290LL, 4294967291LL) == 8589934581LL);
    for (int i = 0; i < cases; ++i) {
        int n = vg::rnd(0, 60), m = vg::rnd(0, 60);
        auto a = vg::randVL(n,0,p-1), b = vg::randVL(m,0,p-1);
        auto expected = vb::polyMulB(a,b,p);
        CHECK(ntt::conv(a,b) == expected);
        CHECK(split_ntt::fast_ntt_poly_mul(a,b) == expected);
        CHECK(split_ntt::fast_ntt_poly_mul(a,a) == vb::polyMulB(a,a,p));
        CHECK((int)a.size() == n && (int)b.size() == m);
        CHECK(fft_mod::convMod<p>(a,b) == expected && fft_mod::conv(a,b,p) == expected);

        auto c = vg::randVL(n,-2*q,2*q), d = vg::randVL(m,-2*q,2*q);
        auto canon_c = c, canon_d = d;
        for (auto& x : canon_c) x = canonical(x,q);
        for (auto& x : canon_d) x = canonical(x,q);
        CHECK(ntt_crt::convolution_mod_1e9p7(c,d) == vb::polyMulB(canon_c, canon_d, q));

        auto base = vg::randVL(vg::rnd(0,10),0,p-1);
        int e = vg::rnd(0,7), limit = vg::rnd(0,40);
        vector<int> power{1};
        for (int j = 0; j < e; ++j) power = vb::polyMulB(power,base,p);
        CHECK(ntt::conv(base,e) == power);
        if ((int)power.size() > limit + 1) power.resize(limit + 1);
        CHECK(ntt::poly_pow(base,e,limit) == power);
    }

    // Dense inputs with known triangular coefficients, exercising long transforms.
    int n = (1 << 16) + 1;
    vector<int> a(n, p - 1), b(n - 1, p - 1);
    vector<int> want(2*n-2);
    for (int i = 0; i < (int)want.size(); ++i) want[i] = min({i+1,n-1,(int)want.size()-i});
    CHECK(ntt::conv(a,b) == want);
    CHECK(split_ntt::fast_ntt_poly_mul(a,b) == want);
    CHECK(fft_mod::convMod<p>(a,b) == want);
    fill(a.begin(),a.end(),-1), fill(b.begin(),b.end(),-1);
    CHECK(ntt_crt::convolution_mod_1e9p7(a,b) == want);
}

void test_fwht() {
    CHECK(fwht::mul({1,0}, {0,1}, 1) == (vector<int>{0,1}));
    for (long long modulus : {4000000000LL, LLONG_MAX, (1LL << 61) - 1}) {
        wide_fwht::mod = modulus;
        long long x = modulus - 1;
        CHECK(wide_fwht::mul({x}, {x}, 0) == vector<int>{1});
        CHECK(wide_fwht::mul({x,x}, {x,x}, 0) == (vector<int>{3,1}));
        CHECK(wide_fwht::mul({x,x}, {x,x}, 1) == (vector<int>{1,3}));
    }
    long long x = wide_fwht::mod - 1; // modulus 2^61-1 is prime
    CHECK(wide_fwht::mul({x,x}, {x,x}, 2) == (vector<int>{2,2}));
    for (int i = 0; i < cases; ++i) {
        int k = vg::rnd(0,6);
        auto a = vg::randSubset(k,0,400), b = vg::randSubset(k,0,400);
        for (int op = 0; op < 3; ++op) {
            auto expect = vb::subsetConvB(a,b,"&|^"[op]);
            for (auto& x : expect) x %= fwht::mod;
            CHECK(fwht::mul(a,b,op) == expect);
        }
    }
}

void test_wildcards() {
    CHECK(wild_fft::wildcard_matches("abc", "**") == (vector<int>{0,1}));
    CHECK(wild_indicators::wildcard_matches("abc", "**") == (vector<int>{0,1}));
    for (int i = 0; i < cases; ++i) {
        string s = vg::randStr(vg::rnd(0,50),'a','d');
        string p = vg::randStr(vg::rnd(0,60),'a','d');
        if (i % 2 == 0 && s.size() >= p.size()) p = s.substr(vg::rnd(0,s.size()-p.size()), p.size());
        for (char& c : p) if (vg::rnd(0,3) == 0) c = '*';
        vector<int> expect;
        for (size_t start = 0; start + p.size() <= s.size(); ++start) {
            bool ok = true;
            for (size_t j = 0; j < p.size(); ++j) if (p[j] != '*' && p[j] != s[start+j]) ok = false;
            if (ok) expect.push_back(start);
        }
        CHECK(wild_fft::wildcard_matches(s,p) == expect);
        CHECK(wild_indicators::wildcard_matches(s,p) == expect);
    }
}

signed main() {
    ng::rng.seed(seed);
    vg::rng.seed(seed);
    test_gcd();
    test_bezout();
    test_inverse();
    test_crt();
    test_mod_ops();
    test_quotients_and_floor_sum();
    test_primes_and_divisors();
    test_sums_and_bases();
    test_manhattan();
    test_matrix();
    test_fft_and_polynomials();
    test_modular_convolutions();
    test_fwht();
    test_wildcards();
    cout << "14 groups x " << cases << " deterministic cases, seed " << seed
         << ", plus boundary and dense convolution checks" << endl;
}
