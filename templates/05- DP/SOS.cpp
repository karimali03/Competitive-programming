/*
(x & m) == x -> x ⊆ m -> subset SOS

(x | m) == x -> x ⊇ m -> superset SOS

(x & m) == 0 -> x ⊆ ~m -> subset SOS on complement

(x & m) != 0 -> total - disjoint

"exact mask" after cumulative counting  → REV
FREQ -> SOS -> Function(SOS) -> REV
FREQ -> SOS -> 2^(SOS) -> REV (count all subsets)
*/
const int LOG = 20;
const int MX = (1<<LOG);
long long dp1[MX]{};
long long dp2[MX]{};
 
// In-place subset/superset zeta transform or its inverse.
// Power-of-two length N; O(N log N) operations, O(1) extra space.
void sos_transform(long long *a, size_t n, bool supersets = false, bool inverse = false) {
    assert(n > 0 && (n & (n-1)) == 0);
    for (size_t bit = 1; bit < n; bit <<= 1) {
        for (size_t hi = bit; hi < n; ++hi) if (hi & bit) {
            size_t lo = hi ^ bit;
            size_t to = supersets ? lo : hi, from = supersets ? hi : lo;
            if (inverse) a[to] -= a[from];
            else a[to] += a[from];
        }
    }
}

void sos_transform(vector<long long> &a, bool supersets = false, bool inverse = false) {
    sos_transform(a.data(), a.size(), supersets, inverse);
}

void SOS1() { sos_transform(dp1, MX); }
void REV1() { sos_transform(dp1, MX, false, true); }
void SOS2() { sos_transform(dp2, MX, true); }
void REV2() { sos_transform(dp2, MX, true, true); }
