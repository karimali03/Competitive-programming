/*
- Suppose a is an integer and b is a positive integer. Then there exist unique integers
q and r such that 0 ≤ r < b and  a = bq + r.
- a ≡ b (mod m) if and only if a – b is divisible by m.
if a = mp + r and b = mq + r then a – b = m(p – q).
- If a ≡ b (mod m) and c ≡ d (mod m) then a + c ≡ b + d (mod m).
- If a ≡ b (mod m) and c ≡ d (mod m) then ac ≡ bd (mod m).
- If a ≡ b (mod m) then a^n ≡ b^n (mod m).
- If ka ≡ kb (mod m) and gcd(k, m) = 1 then a ≡ b (mod m).
- Fermat’s Little Theorem
Let a be an integer and p be a prime such that gcd(a, p) = 1. Then  a^(p-1) ≡ 1 (mod p).
- Let gcd(m, n) = 1. Then the numbers m, 2m, 3m, ..., nm give different residues modulo n.

*/

// Maximum Y % K over 2 <= K <= M, for Y >= 0. Returns -1 if M < 2.
// For each distinct quotient q = Y/K, take the smallest K in its block.
// Time O(min(M,sqrt(Y)+1)), space O(1).
long long maximize_modulo(long long Y, long long M) {
    if (M < 2) return -1;
    if (Y < M) return Y;

    long long best = 0;
    for (long long right = M; right >= 2 && best < right - 1;) {
        long long q = Y / right;
        long long left = max(2LL, Y / (q + 1) + 1);
        best = max(best, Y % left);
        right = left - 1;
    }
    return best;
}

// O(1) count in [0,limit] with residue rem. Requires 0 <= rem < mod and
// a representable answer. Subtract two prefix counts for an interval.
int count(int mod,int rem,int limit){
    if(limit < rem) return 0;
    return (limit-rem) / mod + 1;
}
