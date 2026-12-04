std::mt19937 rng(std::chrono::steady_clock::now().time_since_epoch().count());

// Inclusive uniform sample. Require l <= r. Expected O(1) time/space.
// Use rng.seed(seed) for deterministic tests on the same standard library.
ll rand_range(ll l, ll r) {
    assert(l <= r);
    return uniform_int_distribution<ll>(l, r)(rng);
}

// O(n) time and O(1) extra space.
void shuffle(vector<int> &v) { std::shuffle(v.begin(), v.end(), rng); }
char rand_char() { return 'a' + rand_range(0, 25); }

