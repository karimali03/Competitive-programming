# Number Theory regression cases

Baseline is `481b989`. To reproduce a baseline result, take the stated template with `git show 481b989:"templates/07- Number Theory/<path>"`, prepend the contest preamble up through the integer macro, and run the call inside `signed main()`. Compile with GNU C++17. For undefined behavior, use Clang with `-fsanitize=address,undefined -fno-sanitize-recover=all` and `ASAN_OPTIONS=detect_leaks=0`. The [regression driver](07-number-theory.cpp) covers the fixed interfaces.

## Baseline compile failures

| Template | Failure and repair |
| --- | --- |
| `FFT.cpp` | `PI` expands from the preamble into the name of a declared constant. After renaming it, the two `fft` definitions conflict. The iterative implementation retains `fft`; the recursive one is `fft_recursive`. |
| Both wildcard matchers | Their `PI` declarations collide with the preamble. They now compile separately and keep the original `solve(int)` wrappers. |
| `FFTMOD.cpp` | `int(sqrt(M))` becomes an invalid two-token type cast. The second variant also references unspecified `MODE` and `multiply`. The working `convMod<M>` interface is retained. For code that supplied a custom `MODE` to the old `conv`, pass it as the third argument now. |
| `NTTCRT.cpp` | The duplicate standard include under the integer macro can redeclare `__assert_fail` with conflicting types in Clang. The snippet uses the preamble's headers and types. |
| `divisors.cpp` | Two different globals named `divisors` and a namespace-scope loop prevent compilation. The full sieve is now `divisors_up_to(n)` and the factorization variant retains its global output. |
| `primes.cpp` | Two `fact(int)` definitions differ only in return type. `fact` keeps the prime-to-count map; `fact_list` returns repeated factors. |
| `mod operations.cpp` | `modinv` and `divison` call the undefined `fast_power`. They now call the local modular exponentiation, with the modulus passed through. |
| `modular artimetic.cpp` | Un-commented prose appears at namespace scope. It is now a comment. |

## Baseline runtime counterexamples

`LLMAX` and `LLMIN` denote `LLONG_MAX` and `LLONG_MIN`. The wildcard repros require temporarily undefining `PI`; the sieve repro requires removing the conflicting vector-returning `fact`. Use only the code section from the original residue-counting file for its runtime case.

| Call or input | Baseline result | Expected |
| --- | --- | --- |
| `::gcd(-2LL,-4LL)` | −2 | 2 |
| `LCM(0,0)` | Division by zero | 0 |
| `bin_gcd(1LL<<45,1LL<<46)` | Calls the 32-bit trailing-zero builtin on zero | 2⁴⁵ |
| `EEA(-2,-4,x,y)` | Returns −2 | Returns 2 and a Bézout witness |
| `find_all_solutions(0,0,0,-2,2,-1,1)` | Division by zero | 15 |
| `find_all_solutions(0,2,4,0,3,0,4)` | Division by zero | 4 |
| `modInverse(-1,LLMAX)` | −1 | LLMAX−1 |
| `crt({-1},{7})` | Residue −1 | Canonical residue 6 |
| `modular_multiply(LLMAX-1,LLMAX-1,LLMAX)` | Overflow while doubling | 1 |
| Wide CRT with residues `{-2,-2,-2}` and moduli `{LLMAX,2,3}` | Narrows the accumulated modulus and overflows in the next merge | `crt128` gives period 6·LLMAX and residue period−2. The 64-bit wrapper reports overflow. |
| Print smallest signed `__int128_t` | Negating the minimum overflows | Decimal `-170141183460469231731687303715884105728` |
| `maximize_modulo(20,5)` | 0, after only checking the first quotient block | 2, attained at k = 3 |
| Call `sieve()` twice | Prime count grows from 148,934 to 297,868 | 148,934 both times |
| `sum1ToN(4000000000LL)` | Intermediate multiplication overflows | 8,000,000,002,000,000,000 |
| `sumGP(1,2,55)` | 36,028,797,018,963,968 after floating rounding | 36,028,797,018,963,967 |
| `logFactorial(0)` | NaN | 0 |
| `maxManhattanDistance({})` | −4,000,000,000,000,000,000 | 0 |
| `maxManhattanDistance({{LLMAX,LLMAX}})` | Overflow during rotation | 0 |
| Exponentiate a 1×1 matrix containing 2 to power 1 | Returns 2 but changes the input to 4 | Returns 2 with the input available for another query |
| `mul({1,0},{0,1},1)` in FWHT, mod 10⁹+7 | OR coefficient 1 is scaled to 500,000,004 | Coefficient 1 is 1 |
| Text `abc`, pattern `**` in either wildcard wrapper | Reports positions 0, 1, 2 | Positions 0, 1 |
| `convolution_mod_1e9p7({-1},{1})` | 614,756,844. Remove the duplicate header to isolate the arithmetic. | 1,000,000,006 |
| NTT helper `CRT(1,2,4294967290LL,4294967291LL)` | Overflow in modular exponentiation | 8,589,934,581 |
| `poly_pow({2,3},1,5)` | Six coefficients, with zero padding to the cap | `{2,3}` |
| `multiply({}, {1,2}, 100)` in the quadratic polynomial snippet | `{0}` | Empty product vector |

## Edge defects found by inspection

- `phi_1_to_n(0)` wrote index 1 in a table of length 1. The function discarded its local table even for positive inputs. It now returns the table, including `{0}` for input 0.
- The trial loops compared `i*i <= n`; when i reaches the square-root boundary of a signed maximum, this may overflow. They now compare `i <= n/i`. The divisor-from-factorization loop also multiplied by the prime after placing the last valid power; the regression uses `v={{2,62}}`.
- `sub(-mod+1,mod-1)` in modular operations produced a negative representative. Modulus-specific inversion used the fixed-modulus power helper. The corrected residue is 2, and `modinv(3,7)` is 5.
- `conv` in NTT allocated the strictly larger power of two even when the output length was already a power of two. An output length of 2²³ therefore selected a transform of length 2²⁴, outside the modulus's supported range. The test suite exercises exact power-of-two lengths at smaller scales.
- `conv({},0LL)` in polynomial powering used to return an empty vector. The result is `{1}`, matching the multiplicative identity used by binary powering.
- Empty input reached the split NTT and FFT padding logic, including a negative output size when both split-NTT inputs were empty. Both public product functions now return an empty vector if either input is empty.
- In the quadratic product, `limit+1` overflowed for an uncapped degree argument equal to LLMAX, even for two scalars. The degree is now capped before adding 1.
- The original notes included a reversed GCD inequality and unqualified Fermat exponent reduction. For positive inputs, `gcd(a,b) <= min(a,b)`. For (p=5), reducing the exponent of `5^4` modulo 4 yields 0 and incorrectly treats the result as 1 modulo 5.

## Independent review regression

With the integer macro enabled and `mod = 4000000000LL`, candidate `5dc2eea` overflowed on `mul({mod-1}, {mod-1}, 0)`. The expected AND convolution is `{1}`. The fixed runner covers that input, AND and OR at `LLONG_MAX`, and XOR under the prime `2^61−1`. A separate direct convolution probe passed 15,002 checks under Clang ASan/UBSan across nearby composite moduli, that prime, and modulus 1 for AND and OR.

## Executed checks

GNU C++17 optimized and Clang C++17 ASan+UBSan each ran 14 groups × 3,000 cases with seed 11,336,711, plus the boundary cases, full sieve builds, and dense transforms. GNU C++17 also syntax-checked all 30 snippets with the integer macro disabled. Leak detection is disabled for the sandbox. The suites are reproducible using the [runner](07-number-theory.py).
