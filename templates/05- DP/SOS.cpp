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
int dp1[MX]{};
int dp2[MX]{};
 
// In-place subset/superset zeta transform or its inverse.
// Power-of-two length N; O(N log N) operations, O(1) extra space.
template<class Array>
void sos_transform(Array& a, bool supersets = false, bool inverse = false) {
    size_t n = size(a);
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

void SOS1() { sos_transform(dp1); }
void REV1() { sos_transform(dp1, false, true); }
void SOS2() { sos_transform(dp2, true); }
void REV2() { sos_transform(dp2, true, true); }
