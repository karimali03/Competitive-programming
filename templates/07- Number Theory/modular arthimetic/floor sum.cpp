// Sum floor((a*i+b)/m) for 0 <= i < n. Requires n,a,b >= 0 and m > 0.
// O(log m) time, O(1) space; the nonnegative answer must fit in signed __int128.
__int128_t floor_sum(long long n, long long m, long long a, long long b) {
    assert(n >= 0 && m > 0 && a >= 0 && b >= 0);
    __int128_t answer = 0;
    while (n) {
        answer += (__int128_t)n * (n - 1) / 2 * (a / m);
        answer += (__int128_t)n * (b / m);
        a %= m;
        b %= m;
        __int128_t height = (__int128_t)a * n + b;
        if (height < m) break;

        // Count lattice points by rows instead of columns. The slope inverts.
        n = height / m;
        b = height % m;
        swap(m, a);
    }
    return answer;
}
