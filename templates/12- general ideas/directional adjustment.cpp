struct DirectionalAdjustment {
    vector<long long> values;
    __int128 cost = 0;
};

// Given a, minimize sum(a[i]-b[i]) over b[i] <= a[i] and
// b[i] <= b[i-1]+step for i >= 1. The result is componentwise greatest.
// Returns nullopt if no solution fits long long. O(n) time and space.
optional<DirectionalAdjustment> decrease_for_max_rise(const vector<long long> &a,
                                                       long long step) {
    DirectionalAdjustment res{a};
    for (size_t i = 1; i < a.size(); i++) {
        __int128 bound = (__int128)res.values[i-1] + step;
        if (bound < LLONG_MIN) return nullopt;
        res.values[i] = min<__int128>(a[i], bound);
        res.cost += (__int128)a[i] - res.values[i];
    }
    return res;
}

// Given a, minimize sum(b[i]-a[i]) over b[i] >= a[i] and
// b[i] >= b[i-1]+step for i >= 1. The result is componentwise least.
// Returns nullopt if no solution fits long long. O(n) time and space.
optional<DirectionalAdjustment> increase_for_min_rise(const vector<long long> &a,
                                                       long long step) {
    DirectionalAdjustment res{a};
    for (size_t i = 1; i < a.size(); i++) {
        __int128 bound = (__int128)res.values[i-1] + step;
        if (bound > LLONG_MAX) return nullopt;
        res.values[i] = max<__int128>(a[i], bound);
        res.cost += (__int128)res.values[i] - a[i];
    }
    return res;
}
