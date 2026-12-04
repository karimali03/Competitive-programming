/*
For n > 0, k >= 0, k*log10(n) = integer part + fraction.
Ignoring floating error near powers of ten, n^k has integer part + 1 digits,
and its leading digit is floor(10^fraction).

For positive a,b, gcd(a,b) <= min(a,b).
If adding an element strictly reduces a running gcd, it at least halves it.
There are O(log(max element)) distinct running gcds, and the gcd reaches 1
exactly when all elements seen have no common prime factor.
*/
