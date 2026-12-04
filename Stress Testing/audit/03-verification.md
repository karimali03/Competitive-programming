# Combinatorics verification

Reviewed the nine original source files and extracted all text from the checked-in PDF using `pdftotext -layout`. The PDF, identity notes and expectation modeling received static review. The PDF's sample native-int Catalan convolution already overflows at n = 22 for the product C[3] × C[18] = 5 × 477,638,700.

## Retained baseline counterexamples

The [regression runner](03-reproduce.sh) takes originals from `481b989` using Git and builds them alongside the fixed code. It expects seven sanitizer failures, four wrong-value failures, and four compile failures on the baseline. Every paired check must succeed on the updated files.

| Case | Baseline result | Expected |
|---|---|---|
| Exact `nCrNoOverFlow(66,33)` | Signed product overflow | 7,219,428,434,016,265,740 |
| Plain-int `factorize(2147483647)` | Overflow at 46341² | Prime with multiplicity 1 |
| Wide `exponent_in_factorial(3000000000,2)` | Clamped to native INT_MAX | 2,999,999,988 |
| `exponent_in_factorial(12,1)` | Native INT_MAX | -1 for unbounded |
| Plain-int `starsAndBarsBounds(9,36,0,1)` | Residue addition overflow | 94,143,280 |
| Wide `starsAndBarsBounds(0,1,0,LLONG_MAX)` | R−L+1 overflows | 1 |
| Wide `starsAndBarsLowerBound(2,2,LLONG_MAX)` | L·boxes overflows | 0 |
| Zero balls in zero boxes | Unbounded and bounded variants disagree | 1 in every variant |
| `next_prob(LLONG_MAX,LLONG_MAX)` | Addition overflows | 0.5 |
| `next_prob_day(LLONG_MAX,LLONG_MAX)` | Addition overflows | Approximately 1 |
| `Beta(DBL_MAX,DBL_MAX).next_prob()` | Divides by floating-point infinity | 0.5 |
| Compile `combinatorics laws.cpp`, `count groups.cpp`, `Probability/EV.cpp` | Prose or a loop at namespace scope | Compiles with the preamble |
| Compile `motzkin_numbers.cpp` with the integer macro active | C header declarations and the entry-point type conflict | Compiles with the preamble |

Static note corrections include the multinomial coefficient of xy in (2x+y)² (4), the two ordered compositions of 2, the weighted-binomial sum for n=3 (12), and an expected-cost retry where paying one per attempt with success probability 1/4 gives expectation 4. The singular Motzkin inverse denominator is outside its clarified contract. Building to that size was impractical.

## Executed checks

Run from repository root.

```sh
bash 'Stress Testing/audit/03-run.sh'
bash 'Stress Testing/audit/03-reproduce.sh'
```

GNU C++17 individually syntax-checked all ten current sources in each integer mode, for 20 successful compilations. Both the optimized GNU and Clang ASan/UBSan wide builds passed 3,000 seeds and 1,110,001 assertions each. Both corresponding plain-int builds passed the same seeds and 1,110,000 assertions each. The additional wide-only test checks a factorial valuation above INT_MAX. Leak detection was disabled under ptrace. The full-size checks built the configured 1,000,005-entry factorial and derangement tables and M[0..1,000,000]. The standalone Motzkin program passed the seven known initial queries and empty input. All 15 baseline failure/fixed success pairs ran as expected.

The differential harness reuses the existing `randNK`, subset, permutation, bracket and composition references and adds `boundedCompositionsB` and `motzkinWalksB` to the shared combinatorics oracle source. Each case reseeds from the printed seed, so a failure at seed S can be repeated with `03-run.sh 1 S`. The cases use exact counts or independent value formulas. These snippets return counts and probabilities, with no combinatorial witness to recover.

Several variants use fixed names such as N or MOD. Select the applicable snippet or use a namespace. The PDF remains a reference rather than compiled code. Floating-point checks used finite positive priors, and long-run probability underflow and arbitrary modular prime powers remain outside tested coverage.
