#include <bits/stdc++.h>
using namespace std;

#define solve notes_solve
#define main notes_main
#include "../../templates/01- Notes/main.cpp"
#undef main
#undef solve
#ifdef PLAIN_INT
#undef int
#endif

#include "../../templates/03- Combinatorics/nCr.cpp"
#include "../../templates/03- Combinatorics/nCr with mod.cpp"
#include "../../templates/03- Combinatorics/Finding Power of Factorial Divisor.cpp"
#include "../../templates/03- Combinatorics/Probability/Bayesian.cpp"

signed main(int32_t argc, char **argv) {
    if (argc != 2) return 2;
    string name = argv[1];
    int largest = numeric_limits<int>::max();
    bool ok = false;
    if (name == "exact") ok = nCrNoOverFlow(66, 33) == 7219428434016265740LL;
    else if (name == "trial") ok = factorize(2147483647) == map<int,int>{{2147483647, 1}};
#ifndef PLAIN_INT
    else if (name == "valuation") ok = exponent_in_factorial(3000000000LL, 2) == 2999999988LL;
#endif
    else if (name == "unbounded") ok = exponent_in_factorial(12, 1) == -1;
    else if (name == "residue") {
        INIT();
        ok = starsAndBarsBounds(9, 36, 0, 1) == 94143280;
    } else if (name == "width") {
        INIT();
        ok = starsAndBarsBounds(0, 1, 0, largest) == 1;
    } else if (name == "shift") {
        INIT();
        ok = starsAndBarsLowerBound(2, 2, largest) == 0;
    } else if (name == "empty") {
        INIT();
        ok = starsAndBars(0, 0) == 1 && starsAndBarsNoEmpty(0, 0) == 1
             && starsAndBarsBounds(0, 0, 0, 0) == 1;
    } else if (name == "bayes") ok = abs(next_prob(largest, largest) - 0.5) < 1e-12;
    else if (name == "bayes_day") ok = abs(next_prob_day(largest, largest) - 1.0) < 1e-12;
    else if (name == "bayes_prior") ok = abs(Beta(DBL_MAX, DBL_MAX).next_prob() - 0.5) < 1e-12;
    else return 2;
    if (!ok) cerr << "FAIL " << name << '\n';
    return !ok;
}
