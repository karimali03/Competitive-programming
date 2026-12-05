// O(log max(|a|,|b|)) time, O(1) space. Wide intermediates cover signed inputs.
__int128_t eea_wide(__int128_t a, __int128_t b, __int128_t& x, __int128_t& y) {
    x = 1, y = 0;
    __int128_t x1 = 0, y1 = 1;
    while (b) {
        __int128_t q = a / b;
        tie(x, x1) = make_tuple(x1, x - q * x1);
        tie(y, y1) = make_tuple(y1, y - q * y1);
        tie(a, b) = make_tuple(b, a - q * b);
    }
    if (a < 0) a = -a, x = -x, y = -y;
    return a;
}

// Returns g >= 0 and writes a*x + b*y = g. The outputs must fit in int.
int EEA(int a, int b, int& x, int& y) {
    __int128_t wx, wy;
    __int128_t g = eea_wide(a, b, wx, wy);
    x = wx, y = wy;
    return g;
}

// For g > 0, all solutions are (x0 + (b/g)*t, y0 - (a/g)*t), t integral.
// For a = b = 0, g = 0 and every pair works iff c = 0. Outputs must fit in int.
bool find_any_solution(int a, int b, int c, int &x0, int &y0, int &g) {
    __int128_t x, y;
    __int128_t wg = eea_wide(a, b, x, y);
    g = wg;
    if (wg == 0) {
        x0 = y0 = 0;
        return c == 0;
    }
    if (c % wg) return false;
    x0 = x * (c / wg), y0 = y * (c / wg);
    return true;
}

// Pass the reduced coefficients a/g and b/g. The shifted outputs must fit in int.
void shift_solution(int &x, int &y, int a, int b, int cnt) {
    x = x + (__int128_t)cnt * b;
    y = y - (__int128_t)cnt * a;
}

// Count solutions in the inclusive rectangle. The count must fit in int.
// Intersect the two intervals of feasible t; zero coefficients give free coordinates.
int find_all_solutions(int a, int b, int c, int minx, int maxx, int miny, int maxy) {
    using Wide = __int128_t;
    if (minx > maxx || miny > maxy) return 0;
    if (a == 0 && b == 0)
        return c == 0 ? ((Wide)maxx - minx + 1) * ((Wide)maxy - miny + 1) : 0;
    if (a == 0) {
        Wide y = (Wide)c / b;
        return c % (Wide)b == 0 && miny <= y && y <= maxy ? (Wide)maxx - minx + 1 : 0;
    }
    if (b == 0) {
        Wide x = (Wide)c / a;
        return c % (Wide)a == 0 && minx <= x && x <= maxx ? (Wide)maxy - miny + 1 : 0;
    }

    Wide x, y;
    Wide g = eea_wide(a, b, x, y);
    if (c % g) return 0;
    x *= c / g, y *= c / g;
    auto floor_div = [](Wide n, Wide d) { return n / d - (n % d < 0); };
    auto bounds = [&](Wide start, Wide step, Wide lo, Wide hi) {
        if (step < 0) start = -start, step = -step, tie(lo, hi) = make_tuple(-hi, -lo);
        return make_pair(-floor_div(start - lo, step), floor_div(hi - start, step));
    };
    auto [xlo, xhi] = bounds(x, b / g, minx, maxx);
    auto [ylo, yhi] = bounds(y, -(Wide)a / g, miny, maxy);
    return max<Wide>(0, min(xhi, yhi) - max(xlo, ylo) + 1);
}
