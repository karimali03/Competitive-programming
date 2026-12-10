/*
================================================================
  HIDDEN PROBABILITY  (Beta-Bernoulli)
================================================================

WHEN TO USE
  An event has an unknown probability p.
  p is picked randomly ONE time, then stays the same for every trial.
  Example: "p ~ Uniform(0,1) is chosen at the start, each hour the
           event happens with probability p".

  Because p never changes, what you saw so far tells you about p:
    many successes so far  -> p is probably big
    many failures so far   -> p is probably small
  So the DP state MUST remember how many successes you saw.

      dp[day][...]            WRONG
      dp[day][successes][...] RIGHT

  (If a NEW p is picked every trial, the past tells you nothing:
   chance of success is just the average of p, e.g. 1/2 for uniform.)

THE FORMULA
  n = number of trials whose result you saw so far
  s = how many of them were successes

  Uniform(0,1) prior:      P(next is success) = (s + 1) / (n + 2)
  General Beta(A,B) prior: P(next is success) = (s + A) / (n + A + B)
  (Uniform(0,1) is the same as Beta(1,1).)

  Example (uniform): saw 3 trials, 2 successes
                     -> next success chance = 3/5

USEFUL SHORTCUTS (uniform prior, n trials total)
  P(exactly s successes)      = 1 / (n + 1)     (same for every s!)
  P(one exact sequence of results with s successes, f failures)
                              = s! * f! / (n + 1)!

COMMON MISTAKES
  1) n counts only trials you OBSERVED, not hours that passed.
  2) "If the event happens you die" and you are alive in this state
     -> you learned the event did NOT happen -> count it as a FAILURE:
        multiply by (1 - p), n += 1, s stays the same.
================================================================
*/

/*
SMALL MODINT
  Use when the answer is asked "modulo a prime" (e.g. 998244353, 1e9+7).
  Division uses Fermat's little theorem, so MOD must be PRIME.
*/
const long long MOD = 998244353;          // change if needed

struct mint {
    long long v;
    mint(long long x = 0) { v = x % MOD; if (v < 0) v += MOD; }

    mint pow(long long e) const {         // this^e
        mint r = 1, b = *this;
        for (; e > 0; e >>= 1, b *= b) if (e & 1) r *= b;
        return r;
    }
    mint inv() const { return pow(MOD - 2); }   // 1 / this

    mint& operator+=(mint o) { v += o.v; if (v >= MOD) v -= MOD; return *this; }
    mint& operator-=(mint o) { v -= o.v; if (v < 0) v += MOD; return *this; }
    mint& operator*=(mint o) { v = v * o.v % MOD; return *this; }
    mint& operator/=(mint o) { return *this *= o.inv(); }

    friend mint operator+(mint a, mint b) { return a += b; }
    friend mint operator-(mint a, mint b) { return a -= b; }
    friend mint operator*(mint a, mint b) { return a *= b; }
    friend mint operator/(mint a, mint b) { return a /= b; }
    friend bool operator==(mint a, mint b) { return a.v == b.v; }
    friend bool operator!=(mint a, mint b) { return a.v != b.v; }
    friend ostream& operator<<(ostream& os, mint a) { return os << a.v; }
};


// T = long double  or  mint
//   HiddenP<long double> H;   // real probability
//   HiddenP<mint> H;          // probability modulo MOD
template<class T>
struct HiddenP {
    T A, B;                               // prior Beta(A,B); default = uniform
    HiddenP(T A = 1, T B = 1) : A(A), B(B) {}

    // chance next trial is a success, after n observed trials with s successes
    T yes(int n, int s) const { return (A + T(s)) / (A + B + T(n)); }

    // chance next trial is a failure
    T no(int n, int s) const { return T(1) - yes(n, s); }
};


/*
DP TEMPLATE
  dp[s] = probability that, after d observed trials, exactly s were successes.
  Copy this loop and add more dimensions if the problem needs them
  (e.g. dp[s][alive], dp[s][position]).

  Returns: res[s] = P(exactly s successes in N trials).
*/
template<class T>
vector<T> successDist(int N, HiddenP<T> H = HiddenP<T>()) {
    vector<T> dp(N + 2, T(0)), nd(N + 2, T(0));
    dp[0] = T(1);                                   // 0 trials, 0 successes

    for (int d = 0; d < N; d++) {                   // d trials observed so far
        fill(nd.begin(), nd.end(), T(0));
        for (int s = 0; s <= d; s++) {
            T p = H.yes(d, s);                      // depends on the past!
            nd[s + 1] += dp[s] * p;                 // this trial = success
            nd[s]     += dp[s] * (T(1) - p);        // this trial = failure
        }
        swap(dp, nd);
    }
    dp.resize(N + 1);
    return dp;
}


/*
EXAMPLE: each hour a giant may appear with hidden probability p.
State: d = hours so far, g = giants seen so far.
       pg = H.yes(d, g)  = chance a giant appears this hour.

  Action HIDE (you are safe and you see whether the giant came):
      giant came:      nd[g + 1] += dp[g] * pg
      giant didn't:    nd[g]     += dp[g] * (1 - pg)

  Action SEARCH (if the giant comes, you die):
      only "giant didn't come" survives:
                       nd[g]     += dp[g] * (1 - pg)
      -> this counts as a FAILURE observation (d goes up, g does not).

  Either way d goes up by 1, because you learned this hour's result.
*/