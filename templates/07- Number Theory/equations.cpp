// All sum formulas require n >= 0 and a result representable in the return type.
// Sum from 1 to n: n * (n + 1) / 2
long long sum1ToN(int n) {
    return (__int128_t)n * ((__int128_t)n + 1) / 2;
}

// Sum of squares: n(n + 1)(2n + 1) / 6
long long sumSquares(int n) {
    return (__int128_t)n * ((__int128_t)n + 1) * (2 * (__int128_t)n + 1) / 6;
}

// Sum of cubes: [n(n + 1)/2]^2
long long sumCubes(int n) {
    long long s = (__int128_t)n * ((__int128_t)n + 1) / 2;
    return s * s;
}

// Sum of first n odd numbers: n^2
int sumOdd(int n) {
    return (__int128_t)n * n;
}

// Sum of first n even numbers: n(n + 1)
int sumEven(int n) {
    return (__int128_t)n * ((__int128_t)n + 1);
}

// Sum of arithmetic progression: n/2 * [2a + (n-1)d]
long long sumAP(int a, int d, int n) {
    return (__int128_t)n * (2 * (__int128_t)a + ((__int128_t)n - 1) * d) / 2;
}

// Exact sum of n terms a*r^i. For |r| >= 2 and a nonzero, the output
// fitting in long long bounds n by 65. Handles r in {-1,0,1} in O(1).
long long sumGP(int a, int r, int n) {
    if (n == 0 || a == 0) return 0;
    if (r == 0) return a;
    if (r == -1) return n % 2 ? a : 0;
    if (r == 1) return (__int128_t)a * n;
    __int128_t sum = 0;
    for (int i = 0; i < n; ++i) sum = sum * r + a;
    return sum;
}

// Approximate harmonic sum: ln(n) + γ (Euler–Mascheroni constant ≈ 0.577)
double harmonicSum(int n) {
    return log(n) + 0.5772156649;
}

// Stirling's approximation: log(n!) ≈ n log n - n
double logFactorial(int n) {
    return n == 0 ? 0 : n * log(n) - n;
}
