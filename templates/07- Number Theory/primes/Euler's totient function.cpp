// phi(n): count k in [1,n] with gcd(k,n)=1, for n>=1. O(sqrt(n)) time, O(1) space.
int phi(int n) {
    int result = n;
    for (int i = 2; i <= n / i; i++) {
        if (n % i == 0) {
            while (n % i == 0) n /= i;
            result -= result / i;
        }
    }
    if (n > 1) result -= result / n;
    return result;
}

// Build phi[0..n] in O(n log log n) time and O(n) space. O(1) lookup.
vector<int> phi_1_to_n(int n) {
    vector<int> phi(n + 1);
    iota(phi.begin(), phi.end(), 0);
    for (int i = 2; i <= n; i++) {
        if (phi[i] != i) continue;
        for (int j = i; j <= n; j += i) phi[j] -= phi[j] / i;
    }
    return phi;
}
