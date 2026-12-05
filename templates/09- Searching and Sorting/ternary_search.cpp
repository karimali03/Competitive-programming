// Return an approximate maximizing point on a continuous unimodal interval.
// Use a strict climb and strict descent outside a possible flat maximum.
// The objective, bounds and evaluated points must be finite. O(iterations).
double ternary_argmax_real(double l, double r, const function<double(double)>& eval,
                           int iterations = 100) {
    assert(l <= r && iterations >= 0);
    for (int i = 0; i < iterations; ++i) {
        double m1 = (2.0L*l + r) / 3, m2 = (l + 2.0L*r) / 3;
        if (eval(m1) < eval(m2)) l = m1;
        else r = m2;
    }
    return ((long double)l + r) / 2;
}

// Return one maximizing integer on [l,r]. The discrete objective must
// strictly increase then strictly decrease outside a possible flat maximum.
// O(log(width+1)) evaluations. __int128 makes the full signed domain valid.
int ternary_argmax_int(int l, int r, const function<__int128(int)>& eval) {
    assert(l <= r);
    while ((__int128)r-l > 2) {
        int third = ((__int128)r-l)/3;
        int m1 = l + third, m2 = r - third;
        if (eval(m1) < eval(m2)) l = m1;
        else r = m2;
    }
    int best = l;
    while (l < r) {
        ++l;
        if (eval(l) > eval(best)) best = l;
    }
    return best;
}

// Existing examples. Replace calc or pass your own objective to the helpers.
double calc(double x) { return 2.0*x; }
double ternary_search(double l, double r) {
    return calc(ternary_argmax_real(l, r, [](double x) { return calc(x); }));
}

__int128 calc(int x) { return 2 * (__int128)x; }
int ternary_search(int l, int r) {
    return ternary_argmax_int(l, r, [](int x) { return calc(x); });
}
