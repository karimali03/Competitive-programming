#include <bits/stdc++.h>

namespace generator {
#define main bitwise_gen_main
#include "../lib/bitwise/gen.cpp"
#undef main
}

namespace brute {
#define main bitwise_brute_main
#include "../lib/bitwise/brute.cpp"
#undef main
}

#include "02-preamble.hpp"
#include "../../templates/02- Bitwise/bin.cpp"
#include "../../templates/02- Bitwise/bit_ops.cpp"
#include "../../templates/02- Bitwise/bitset.cpp"
#include "../../templates/02- Bitwise/counting.cpp"
#include "../../templates/02- Bitwise/masks.cpp"
#include "../../templates/02- Bitwise/submask.cpp"
#include "../../templates/02- Bitwise/xor basis.cpp"
#include "../../templates/02- Bitwise/xor.cpp"

long long checks = 0;
int testSeed = 0;
#define CHECK(condition) do { \
    ++checks; \
    if (!(condition)) { \
        cerr << "seed " << testSeed << " line " << __LINE__ << ": " << #condition << '\n'; \
        exit(1); \
    } \
} while (false)

__int128 totalBitReference(ll n) {
    if (n == 0) return 0;
    ll half = 1;
    int bits = 0;
    while (half <= n / 2) {
        half *= 2;
        ++bits;
    }
    return (__int128)bits * (half / 2) + (n - half + 1) + totalBitReference(n - half);
}

ull nextMaskReference(ull mask) {
    bitset<64> bits(mask);
    for (size_t i = 0; i + 1 < bits.size(); ++i) {
        if (!bits[i] || bits[i + 1]) continue;
        size_t earlier = 0;
        for (size_t j = 0; j < i; ++j) earlier += bits[j];
        for (size_t j = 0; j <= i; ++j) bits[j] = (j < earlier);
        bits[i + 1] = true;
        return bits.to_ullong();
    }
    return 0;
}

void checkOperations() {
    ll x = generator::rng() & LLONG_MAX;
    ll y = generator::rng() & LLONG_MAX;
    bitset<64> bits(x);
    int p = generator::rnd(0, 62);
    CHECK(getBit(x, p) == bits[p]);
    auto copy = bits;
    copy.set(p);
    CHECK(setBit(x, p) == copy.to_ullong());
    copy.reset(p);
    CHECK(clearBit(x, p) == copy.to_ullong());
    copy = bits;
    copy.flip(p);
    CHECK(flipBit(x, p) == copy.to_ullong());
    bool value = generator::randBool();
    copy = bits;
    copy.set(p, value);
    CHECK(updateBit(x, p, value) == copy.to_ullong());
    CHECK(popcount(x) == bits.count());
    CHECK(isPowerOfTwo(x) == (bits.count() == 1));

    int first = -1, last = -1;
    for (int i = 0; i < 63; ++i) {
        if (bits[i]) {
            if (first == -1) first = i;
            last = i;
        }
    }
    CHECK(leastSignificantBitIndex(x) == first);
    CHECK(mostSignificantBitIndex(x) == last);
    copy.reset();
    if (first != -1) copy.set(first);
    CHECK(lowbit(x) == copy.to_ullong());
    copy = bits;
    if (first != -1) copy.reset(first);
    CHECK(removeLowestSetBit(x) == copy.to_ullong());
    copy = bits;
    for (int i = 0; i < 62; i += 2) {
        copy[i] = bits[i + 1];
        copy[i + 1] = bits[i];
    }
    CHECK(swapAdjacentBits(x) == copy.to_ullong());

    int k = generator::rnd(-2, 66);
    auto bounds = generator::randRange(0, 62);
    bitset<64> low, clearBelow, clearAbove, field;
    for (int i = 0; i < 63; ++i) {
        if (i < k) low.set(i);
        if (bits[i] && i > k) clearBelow.set(i);
        if (bits[i] && i < k) clearAbove.set(i);
        if (bits[i] && bounds.first <= i && i <= bounds.second) field.set(i - bounds.first);
    }
    CHECK(lowBitsMask(k) == low.to_ullong());
    CHECK(clearFromZeroThrough(x, k) == clearBelow.to_ullong());
    CHECK(clearFromIThroughMSB(x, k) == clearAbove.to_ullong());
    CHECK(extractRange(x, bounds.first, bounds.second) == field.to_ullong());
    CHECK(isSubmask(x, y) == (bits & ~bitset<64>(y)).none());
    CHECK(isSubmask(x & y, y));
    CHECK(areDisjoint(x, y) == (bits & bitset<64>(y)).none());
}

void checkBaseConversion() {
    ll x = generator::rng() & LLONG_MAX;
    int base = generator::rnd(2, 36);
    string repr = toBase(x, base);
    CHECK(repr == "0" || repr.front() != '0');
    __int128 parsed = 0;
    for (char digit : repr) {
        int val = digit >= 'A' ? digit - 'A' + 10 : digit - '0';
        CHECK(0 <= val && val < base);
        parsed = parsed * base + val;
    }
    CHECK(x == parsed);

    int power = generator::rnd(1, 25);
    ull numerator = generator::rnd(0, (1LL << power) - 1);
    long double input = ldexp((long double)numerator, -power);
    int cap = generator::rnd(0, 30);
    string expected = ".";
    for (int j = power - 1; numerator && j >= 0; --j) {
        if (power - 1 - j == cap) {
            expected += "...";
            break;
        }
        bool bit = (numerator >> j) & 1;
        expected += bit ? '1' : '0';
        if (bit) numerator -= 1ULL << j;
    }
    CHECK(fractionToBinary(input, cap) == expected);
}

void checkSubsetSums() {
    auto sample = generator::randBitArr(generator::rnd(0, 11), 5);
    vector<int> values(sample.begin(), sample.end());
    int cap = generator::rnd(0, 160);
    int target = generator::rnd(0, cap);
    auto a = possibleSubsetSums(values, cap);
    auto b = possibleSubsetSumsBitset(values);
    bitset<MAX_SUBSET_SUM + 1> byEnumeration;
    for (size_t id = 0; id < (1ULL << values.size()); ++id) {
        int sum = 0;
        for (size_t j = 0; j < values.size(); ++j) {
            if ((id >> j) & 1) sum += values[j];
        }
        if (sum <= MAX_SUBSET_SUM) byEnumeration.set(sum);
    }
    CHECK(b == byEnumeration);
    CHECK(a.size() == (size_t)cap + 1);
    vector<int> expected;
    for (int s = 0; s <= cap; ++s) {
        CHECK(a[s] == byEnumeration[s]);
        if (byEnumeration[s]) expected.push_back(s);
    }
    CHECK(listSubsetSums(values, cap) == expected);
    CHECK(canMakeSubsetSum(values, target) == byEnumeration[target]);
}

void checkBasis() {
    const auto small = generator::randBitArr(generator::rnd(0, 11), 8);
    const auto expected = brute::subsetXorsB(small);
    XorBasis smallBasis;
    for (auto x : small) smallBasis.insert(x);
    CHECK(smallBasis.distinctValueCount() == expected.size());
    for (size_t j = 0; j < expected.size(); ++j) {
        CHECK(smallBasis.kthXor(j) == expected[j]);
        CHECK(smallBasis.canMake(expected[j]));
    }

    vector<ll> values(generator::rnd(0, 10));
    XorBasis basis;
    set<ll> achievable{0};
    bool zeroNonempty = false;
    ll start = generator::rng() & LLONG_MAX;
    ll minValue = start, maxValue = start;
    for (ll &x : values) {
        if (generator::rnd(0, 4) == 0) x = generator::rnd(0, 7);
        else x = generator::rng() & LLONG_MAX;

        set<ll> expanded = achievable;
        for (ll previous : achievable) expanded.insert(previous ^ x);
        CHECK(basis.insert(x) == (expanded.size() != achievable.size()));
        if (achievable.count(x)) zeroNonempty = true;
        swap(achievable, expanded);
    }
    CHECK((1ULL << basis.rank()) == achievable.size());
    CHECK(basis.distinctValueCount() == achievable.size());
    CHECK(basis.hasNonEmptyZeroSubset() == zeroNonempty);
    CHECK(basis.kthXor(achievable.size()) == -1);
    ull j = 0;
    for (ll x : achievable) {
        CHECK(basis.kthXor(j++) == x);
        CHECK(basis.canMake(x));
        minValue = min(minValue, start ^ x);
        maxValue = max(maxValue, start ^ x);
    }
    CHECK(basis.maxXor() == *achievable.rbegin());
    CHECK(basis.minXor(start) == minValue);
    CHECK(basis.maxXor(start) == maxValue);
    CHECK(basis.canMake(start) == bool(achievable.count(start)));
}

void checkSubmasks() {
    ll mask = 0;
    for (int i = 0; i < 8; ++i) mask |= 1LL << generator::rnd(0, 62);
    ll limit = generator::rng() & LLONG_MAX;
    ull expected = brute::countSubmasksAtMostB(mask, limit);
    CHECK(countSubmasksAtMostExact(mask, limit) == expected);
    CHECK(countSubmasksAtMost(mask, limit) == expected);

    ll x = generator::rng() & LLONG_MAX;
    ll gray = grayCode(x);
    CHECK(inverseGrayCode(gray) == x);
    if (x != LLONG_MAX) CHECK(__builtin_popcountll(gray ^ grayCode(x + 1)) == 1);
    int bits = generator::rnd(0, 6);
    vector<int32_t> cycle(1ULL << bits);
    for (size_t i = 0; i < cycle.size(); ++i) cycle[i] = grayCode(i);
    CHECK(brute::isGrayB(cycle, bits));
    ull full = generator::rng();
    ull expected_next = nextMaskReference(full), next = full;
    CHECK(nextSamePopcount(full, next) == (expected_next != 0)
          && next == (expected_next ? expected_next : full));
    ll small = generator::rnd(0, 2047);
    ll ref = brute::nextSamePopB(small);
    if (ref < 0) CHECK(!nextSamePopcount(small, next));
    else CHECK(nextSamePopcount(small, next) && next == (ull)ref);
}

void checkCountAndXor() {
    auto [left, right] = generator::randRange(0, 1200);
    int point = generator::rnd(0, right);
    CHECK(xorFromZero(right) == brute::xorToB(right));
    ll expected = 0;
    for (ll x = left; x <= right; ++x) expected ^= x;
    CHECK(xorIntegerRange(left, right) == expected);
    int bit = generator::rnd(0, 62);
    ll mask = 1LL << bit;
    CHECK(countOnesAtBitUpTo(right, bit) == brute::countBitsB(right, mask, mask));
    ll count = 0;
    for (ll x = left; x <= right; ++x) count += (x & mask) != 0;
    CHECK(countOnesAtBitInRange(left, right, bit) == count);
    CHECK(countTotalSetBitsUpTo(point) == brute::popSumB(point));

    ll n = generator::rng() & LLONG_MAX;
    auto wide = totalBitReference(n);
    CHECK(countTotalSetBitsUpToExact(n) == wide);
    CHECK(countTotalSetBitsUpTo(n) == min<__int128>(LLONG_MAX, wide));
    ll highLeft = LLONG_MAX - generator::rnd(0, 31);
    ll highXor = 0, highCount = 0;
    for (ll x = highLeft;; ++x) {
        highXor ^= x;
        highCount += (x & mask) != 0;
        if (x == LLONG_MAX) break;
    }
    CHECK(xorIntegerRange(highLeft, LLONG_MAX) == highXor);
    CHECK(countOnesAtBitInRange(highLeft, LLONG_MAX, bit) == highCount);

    ll unique = generator::rnd(-1'000'000, -1000);
    vector<ll> pairs{unique};
    for (auto v : generator::randBitArr(8, 8)) {
        pairs.push_back(v);
        pairs.push_back(v);
    }
    generator::shuf(pairs);
    CHECK(singleNumberTwice(pairs) == unique);
}

void checkBoundaries() {
    CHECK(toBase(0) == "0");
    CHECK(fractionToBinary(0) == ".");
    CHECK(fractionToBinary(-0.5) == "Error");
    CHECK(fractionToBinary(1) == "Error");
    CHECK(fractionToBinary(numeric_limits<long double>::quiet_NaN()) == "Error");
    CHECK(fractionToBinary(numeric_limits<long double>::infinity()) == "Error");
    CHECK(fractionToBinary(0.5, -1) == "Error");
    CHECK(!isPowerOfTwo(0));
    CHECK(leastSignificantBitIndex(0) == -1);
    CHECK(mostSignificantBitIndex(0) == -1);
    CHECK(lowbit(0) == 0);
    CHECK(removeLowestSetBit(0) == 0);
    CHECK(swapAdjacentBits(1LL << 62) == 1LL << 62);
    CHECK(getBit(LLONG_MAX, 62));
    CHECK(countOnesAtBitUpTo(LLONG_MAX, 62) == 1LL << 62);
    CHECK(countTotalSetBitsUpToExact(LLONG_MAX) == (__int128)63 * (1LL << 62));
    CHECK(countTotalSetBitsUpTo(LLONG_MAX) == LLONG_MAX);
    CHECK(countSubmasksAtMostExact(LLONG_MAX, LLONG_MAX) == 1ULL << 63);
    CHECK(countSubmasksAtMost(LLONG_MAX, LLONG_MAX) == LLONG_MAX);
    CHECK(countSubmasksAtMostExact(LLONG_MAX, LLONG_MAX - 1) == (1ULL << 63) - 1);
    CHECK(countSubmasksAtMostExact(1LL << 62, 3) == 1);
    CHECK(countSubmasksAtMostExact(0, 0) == 1);
    ull next;
    CHECK(nextSamePopcount(1ULL << 62, next) && next == 1ULL << 63);
    CHECK(!nextSamePopcount(1ULL << 63, next) && next == 1ULL << 63);
    CHECK(!nextSamePopcount(ULLONG_MAX, next) && next == 1ULL << 63);
    CHECK(!nextSamePopcount(0, next) && next == 1ULL << 63);
    CHECK(!nextSamePopcount(ULLONG_MAX - 1, next) && next == 1ULL << 63);
    CHECK(inverseGrayCode(grayCode(LLONG_MAX)) == LLONG_MAX);
    CHECK(xorFromZero(LLONG_MAX) == 0);
    CHECK(singleNumberTwice({LLONG_MIN, LLONG_MAX, LLONG_MAX}) == LLONG_MIN);
    CHECK(possibleSubsetSumsBitset({0, MAX_SUBSET_SUM + 1}).count() == 1);

    XorBasis full;
    for (int bit = 0; bit < full.BITS; ++bit) CHECK(full.insert(1LL << bit));
    CHECK(full.rank() == 63);
    CHECK(full.kthXor(LLONG_MAX) == LLONG_MAX);
    CHECK(full.kthXor(1ULL << 63) == -1);
    CHECK(full.distinctValueCount() == LLONG_MAX);
    CHECK(!full.hasNonEmptyZeroSubset());
    CHECK(!full.insert(LLONG_MAX));
    CHECK(full.hasNonEmptyZeroSubset());

    vector<int> units(1000, 100);
    auto packed = possibleSubsetSumsBitset(units);
    CHECK(packed.count() == 1001);
    CHECK(packed[100000]);
    CHECK(!packed[100001]);
    for (int s = 0; s <= 200000; ++s) CHECK(packed[s] == (s <= 100000 && s % 100 == 0));
}

signed main() {
    checkBoundaries();
    for (testSeed = 1; testSeed <= 3000; ++testSeed) {
        generator::rng.seed(testSeed);
        checkOperations();
        checkBaseConversion();
        checkSubsetSums();
        checkBasis();
        checkSubmasks();
        checkCountAndXor();
    }
    cout << "PASS Bitwise 3000 seeds, " << checks << " checks, including width and capacity cases\n";
}
