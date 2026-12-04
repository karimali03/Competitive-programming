# Number Theory

Copy snippets with the [contest preamble](<../01- Notes/main.cpp>). Alternatives can share names such as `conv`, `crt`, `multiply`, or `mod`. Select one variant per task. Here N is the padded transform length or sieve limit, and τ(n) is the divisor count.

| Problem | Template | Time and extra space | Contract |
| --- | --- | --- | --- |
| GCD, LCM and binary GCD | [gcd.cpp](<GCD/gcd.cpp>) | O(log(max magnitude)), O(1) | Signed inputs, nonnegative representable output. `LCM(0,0)=0`. |
| Bézout witness or bounded equation ax + by = c | [Extended Gcd.cpp](<GCD/Extended Gcd.cpp>) | O(log(max magnitude)), O(1) | Inclusive bounds. Counts and public witness outputs must fit in `int`. |
| Inverse or linear congruence | [mod inv.cpp](<GCD/mod inv.cpp>) | O(log m) time and stack | m > 0. Inverse returns −1 if absent. `solveCongruence(a,b,m)` returns the first residue and period or `{-1,-1}`. |
| Merge periodic constraints | [CRT.cpp](<modular arthimetic/CRT.cpp>), [CRT int128.cpp](<modular arthimetic/CRT int128.cpp>) | O(k log(max modulus)), O(log(max modulus)) stack | Signed residues, positive moduli. `{x,period}` is canonical. `{-1,-1}` means incompatible. `{-1,0}` means overflow. `crt128` supports a signed 128-bit period. |
| Modular operations and powers | [mod operations.cpp](<modular arthimetic/mod operations.cpp>) | O(1) residue ops, O(log(e+1)) power, O(log m) inverse, O(1) space | Normalize signed values. Fermat inverse requires a prime modulus and nonzero residue. |
| Residue counting and maximum remainder | [modular artimetic.cpp](<modular arthimetic/modular artimetic.cpp>) | O(1) count, O(min(M, √Y + 1)) max over 2 ≤ k ≤ M, O(1) space | Count uses a canonical residue. Maximum accepts Y ≥ 0. |
| Floor sums over an arithmetic progression | [floor sum.cpp](<modular arthimetic/floor sum.cpp>) | O(log m), O(1) | `floor_sum(n,m,a,b)` sums `floor((a*i+b)/m)` over 0 ≤ i < n. All inputs are nonnegative and m is positive. |
| Trial division and prime-factor sieves | [primes.cpp](<primes/primes.cpp>) | O(√n) trial. O(N log log N) build, O(N) space, O(1) table lookup | Query `prime[n]`, `spf[n]` or `lpf[n]` after its build, 1 ≤ n < N. SPF factor map takes O(log n · log log n). `fact_list` gives repeated primes in sorted order. |
| Coprime counts | [Euler's totient function.cpp](<primes/Euler's totient function.cpp>) | O(√n) single, O(N log log N) build and O(N) space, O(1) lookup | φ(1) = 1. Query the table returned by `phi_1_to_n(n)`. |
| List divisors | [divisors.cpp](<divisors.cpp>) | O(√n) trial, O(k · τ(n)) from k prime powers, O(N log N) for the full table | Positive input. Clear global `divisors` before enumerating another value. `divisors_up_to(N)` returns sorted lists. |
| Sum identities, base conversion and logarithm estimates | [equations.cpp](<equations.cpp>), [numbers bases.cpp](<numbers bases.cpp>), [law.cpp](<law.cpp>) | O(1) standard sums, O(n) geometric sum, O(d) base conversion for d digits | Exact outputs must fit. Base 2–16, uppercase digits. Harmonic and Stirling formulas are estimates. |
| Maximum Manhattan distance | [man.cpp](<Geometry/man.cpp>) | O(n), O(1) | Signed coordinates, representable distance. Empty input gives 0. |
| Recurrences, fixed-length walks and permutation powers | [matrix_power.cpp](<Matrix/matrix_power.cpp>), [matrix.cpp](<Matrix/matrix.cpp>), [expo.cpp](<Matrix/expo.cpp>), [matrix notes](<Matrix/matrix_notes.cpp>) | O(n³ log(k+1)) matrix power, O(n²) space. O(n) cycle permutation power and space | Square matrix for power. `expo` keeps its input reusable. Permutations use zero-based pull mappings. k = 0 gives identity. |
| Small polynomial product with a degree cap | [multiply.cpp](<Polynomials/multiply.cpp>) | O(min(n,L+1) · min(m,L+1)) loop time and O(L+1) result bound, plus input copies | Result stores degrees 0 through min(L,n+m−2). Coefficients and intermediate sums must fit. |
| Rounded integer convolution or decimal multiplication | [FFT.cpp](<Polynomials/FFT.cpp>), [Big int Multiply.cpp](<Polynomials/Big int Multiply.cpp>) | O(N log N), O(N) | FFT product is zero-padded. Decimal inputs are unsigned and nonempty. Keep floating-point rounding error in mind. |
| Modular convolution | [NTT.cpp](<Polynomials/NTT.cpp>), [NTTCRT.cpp](<Polynomials/NTTCRT.cpp>) | O(N log N), O(N) | Exact modulo 998244353 for N ≤ 2²³ with normalized inputs. Exact modulo 10⁹+7 for N ≤ 2²¹ with signed inputs. |
| Alternative modular convolution | [FFTMOD.cpp](<Polynomials/FFTMOD.cpp>), [FFTmodeBigSize.cpp](<Polynomials/FFTmodeBigSize.cpp>) | O(N log N), O(N) | Split-coefficient FFT uses residues in [0,M) and is subject to rounding. The exact split NTT uses 998244353. Prefer the simpler NTT when it fits. |
| Polynomial power | [pow.cpp](<Polynomials/pow.cpp>) | O(C log(e+1)) binary power with convolution cost C, O(N log N + N log(e+1)) for one full transform pair | Copy with `NTT.cpp`. Exponent zero gives `{1}`. A degree limit retains a low-degree prefix. |
| AND, OR, XOR convolution | [FWHT.cpp](<Polynomials/FWHT.cpp>) | O(N log N), O(N) | Equal power-of-two mask arrays of normalized residues. Supply a positive `mod` that fits the active `int`. XOR requires a prime modulus with invertible N. |
| Wildcard string matching | [complex packing](<Polynomials/String matching with Wild Cards.cpp>), [indicator variant](<Polynomials/Exact match but multiplied with the number of chars.cpp>) | O(N log N) complex packing or O(26 N log N) indicators, O(N) space | Lowercase text, lowercase or `*` pattern. Return every full zero-based alignment. Both use floating transforms. |

## Problem-solving patterns

- **Intersect periodic schedules.** Translate “the event happens every m steps starting at a” into a congruence. CRT can merge two constraints when the difference of the residues is divisible by the GCD of the periods. Jump in steps of the merged period to find the first event after a given time.
- **Solve and bound a linear equation.** Set g = gcd(a,b) and require that g divides c. A single solution gives the direction (b/g, −a/g). Bound the shared parameter independently from x and y, then intersect the intervals. A zero coefficient leaves one coordinate free. For `4*x ≡ 2 (mod 6)`, the helper returns `{2,3}`.
- **Group floor quotients.** For q = floor(Y/k) > 0, all denominators from `Y/(q+1)+1` through `Y/q` have that quotient. Sum or optimize the linear expression inside each block. For a floor-linear sum with a huge number of terms, count lattice points along the other axis to reduce the modulus.
- **Choose the sieve by the questions.** Trial division fits a few small values. Use SPF when repeatedly factoring bounded values. Enumerate divisors from the prime powers when only valid divisors trigger transitions. The sum of φ(d) over d dividing n equals n by counting residues according to their GCD with n.
- **Track state for matrix powering.** Include a constant 1 for affine recurrences, a running sum for prefix totals, and enough lower powers to update polynomial terms. For product recurrences, track exponents. Reduce exponents by p−1 only for bases nonzero modulo prime p. For a permutation, cycles give the displacement directly.
- **Recognize convolution.** Combining indices with sum k gives ordinary convolution. Combining masks with OR k gives an OR transform. For alignments, reverse the pattern so convolution index m−1+i represents text start i. A wildcard contributes zero to the pattern coefficient. Test only alignments where the full pattern fits.
- **Transform Manhattan constraints.** Substituting u = x+y and v = x−y makes a Manhattan ball an axis-aligned square. Integer points require u and v to have the same parity.

## Verification

The runner compiles the repository source with the contest preamble and adds the documented dependencies. The differential checks reuse Number Theory and Numerical generators and brute-force references from `Stress Testing/lib/`. They cover 14 groups with 3,000 deterministic cases each, targeted boundary inputs, full sieve builds at N = 2,000,005, and dense convolutions with 131,072 result coefficients. [Runner](<../../Stress Testing/audit/07-number-theory.py>), [differential checks](<../../Stress Testing/audit/07-number-theory.cpp>)

```bash
python3 'Stress Testing/audit/07-number-theory.py'
python3 'Stress Testing/audit/07-number-theory.py' --compiler clang++ --sanitize
python3 'Stress Testing/audit/07-number-theory.py' --compile-without-int-macro
```

The algebra and selection notes received static review. Transform tests cover specific coefficient and length ranges. The theoretical maximum lengths and general floating-point rounding limits still need verification. [Counterexamples and interface adjustments](<../../Stress Testing/audit/07-counterexamples.md>)
