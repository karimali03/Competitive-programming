// Compare digits componentwise. State labels encode D base-B digits;
// ordinary integer order alone does not imply componentwise domination.
const int DIMS = 6;
const int BASE = 10;
const int MX = 1000000;
long long p_base[DIMS];

void init_base_powers() {
    p_base[0] = 1;
    for (int i = 1; i < DIMS; ++i) p_base[i] = p_base[i-1]*BASE;
}

// In-place prefix/suffix transform across each digit. Inverse subtracts
// the adjacent digit in reverse scan order. Use N=B^D entries, B>=2.
// O(D*N) time, O(1) extra space. Intermediate sums must fit long long.
void digit_sos_transform(vector<long long>& dp, int base,
                         bool supersets = false, bool inverse = false) {
    size_t n = dp.size();
    assert(n > 0 && base >= 2);
    for (size_t stride = 1; stride < n; stride *= base) {
        assert(stride <= n/base && n % (stride*base) == 0);
        for (size_t i = 0; i < n; ++i) {
            bool descending = supersets != inverse;
            size_t at = descending ? n-1-i : i;
            size_t digit = at/stride%base;
            if (supersets ? digit == (size_t)base-1 : digit == 0) continue;
            size_t adjacent = supersets ? at+stride : at-stride;
            if (inverse) dp[at] -= dp[adjacent];
            else dp[at] += dp[adjacent];
        }
    }
}

void SOS_subsets(vector<long long>& dp) { assert(dp.size() == MX); digit_sos_transform(dp, BASE); }
void Inverse_SOS_subsets(vector<long long>& dp) { assert(dp.size() == MX); digit_sos_transform(dp, BASE, false, true); }
void SOS_supersets(vector<long long>& dp) { assert(dp.size() == MX); digit_sos_transform(dp, BASE, true); }
void Inverse_SOS_supersets(vector<long long>& dp) { assert(dp.size() == MX); digit_sos_transform(dp, BASE, true, true); }
