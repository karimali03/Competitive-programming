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
// O(D*N) time and O(1) extra space. Ordinary sums must fit long long.
// With modulus > 0, supply residues in [0,modulus) and keep them reduced.
void digit_sos_transform(vector<long long>& dp, int base,
                         bool supersets = false, bool inverse = false,
                         long long modulus = 0) {
    size_t n = dp.size();
    assert(n > 0 && base >= 2 && modulus >= 0);
    bool descending = supersets != inverse;
    for (size_t stride = 1; stride < n; stride *= base) {
        assert(stride <= n/base && n % (stride*base) == 0);
        for (size_t i = 0; i < n; ++i) {
            size_t at = descending ? n-1-i : i;
            size_t digit = at/stride%base;
            if (supersets ? digit == (size_t)base-1 : digit == 0) continue;
            size_t adjacent = supersets ? at+stride : at-stride;
            if (modulus) {
                __int128 term = dp[adjacent];
                long long value = (dp[at] + (inverse ? -term : term)) % modulus;
                dp[at] = value < 0 ? value + modulus : value;
            } else if (inverse) dp[at] -= dp[adjacent];
            else dp[at] += dp[adjacent];
        }
    }
}

void SOS_subsets(vector<long long>& dp) { assert(dp.size() == MX); digit_sos_transform(dp, BASE); }
void Inverse_SOS_subsets(vector<long long>& dp) { assert(dp.size() == MX); digit_sos_transform(dp, BASE, false, true); }
void SOS_supersets(vector<long long>& dp) { assert(dp.size() == MX); digit_sos_transform(dp, BASE, true); }
void Inverse_SOS_supersets(vector<long long>& dp) { assert(dp.size() == MX); digit_sos_transform(dp, BASE, true, true); }

// Decimal wrappers can take an explicit modulus in either direction.
void SOS_subsets(vector<long long>& dp, long long mod) { assert(dp.size() == MX); digit_sos_transform(dp, BASE, false, false, mod); }
void Inverse_SOS_subsets(vector<long long>& dp, long long mod) { assert(dp.size() == MX); digit_sos_transform(dp, BASE, false, true, mod); }
void SOS_supersets(vector<long long>& dp, long long mod) { assert(dp.size() == MX); digit_sos_transform(dp, BASE, true, false, mod); }
void Inverse_SOS_supersets(vector<long long>& dp, long long mod) { assert(dp.size() == MX); digit_sos_transform(dp, BASE, true, true, mod); }
