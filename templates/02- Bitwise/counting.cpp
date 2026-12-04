// Count integers x in [0, n] where bit `bit` is set.
// Use for range sums of AND/OR/XOR contributions or counting bit frequencies.
// Accepts nonnegative ll values and bit positions 0..62. O(1) time and space.
ll countOnesAtBitUpTo(ll n, int bit) {
    assert(n >= 0);
    assert(0 <= bit && bit < 63);

    ll halfBlock = 1LL << bit;
    if (bit == 62) {
        return n >= halfBlock ? n - halfBlock + 1 : 0;
    }

    ll block = halfBlock << 1;
    ll fullBlocks = n / block;
    ll rem = n % block;
    return fullBlocks * halfBlock + max(0LL, rem - halfBlock + 1);
}

// Count integers x in [left, right] where bit `bit` is set.
// Use when each bit contributes independently to the final answer.
ll countOnesAtBitInRange(ll left, ll right, int bit) {
    assert(0 <= left && left <= right);
    ll rightCount = countOnesAtBitUpTo(right, bit);
    ll beforeLeft = left == 0 ? 0 : countOnesAtBitUpTo(left - 1, bit);
    return rightCount - beforeLeft;
}

// Exact total set bits in [0, n]. O(63) time and O(1) space.
__int128 countTotalSetBitsUpToExact(ll n) {
    assert(n >= 0);
    __int128 ans = 0;
    for (int bit = 0; bit < 63; ++bit) ans += countOnesAtBitUpTo(n, bit);
    return ans;
}

// Compatibility helper that caps the result at LLONG_MAX.
ll countTotalSetBitsUpTo(ll n) {
    return min<__int128>(countTotalSetBitsUpToExact(n), LLONG_MAX);
}

/*
Bit-pattern idea:
At bit b, values repeat in blocks:
    2^b zeros, then 2^b ones

So the cycle length is 2^(b+1). Count complete cycles, then add the ones in the
partial cycle. This is usually simpler and safer than iterating every number.
*/
