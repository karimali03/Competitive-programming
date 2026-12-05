// Largest x with k^x dividing n!, for n >= 0 and k >= 1.
// For k == 1, return -1 to indicate an unbounded exponent.
// Trial division costs O(sqrt(k)); use an SPF table for many bounded bases.

// Largest x with p^x dividing n! for prime p >= 2. O(log_p(n+1)) time.
int legendre(int n, int p) {
    assert(n >= 0 && p >= 2);
    int exponent = 0;
    while (n) {
        n /= p;
        exponent += n;
    }
    return exponent;
}


// Return prime -> multiplicity of positive k. O(log k) space.
map<int, int> factorize(int k) {
    assert(k >= 1);
    map<int, int> factors;
    for (int i = 2; i <= k / i; ++i) {
        while (k % i == 0) {
            ++factors[i];
            k /= i;
        }
    }
    if (k > 1) {
        ++factors[k];
    }
    return factors;
}

// Function to compute the exponent of k in n!
int exponent_in_factorial(int n, int k) {
    assert(n >= 0 && k >= 1);
    if (k == 1) return -1;
    map<int, int> factors = factorize(k);
    int min_exp = n;
    for (const auto& [prime, count] : factors) {
        int exp = legendre(n, prime) / count;
        min_exp = std::min(min_exp, exp);
    }
    return min_exp;
}
