/*
Count permutations of r objects from n distinct objects
P(n,r) = n! / (n-r)!
Count distinct permutations of a multiset with multiplicities n1,...,nk
res = n! / (n1! * n2! * ... * nk!)
n = n1 + n2 + ... + nk
Choose r of n distinct objects without order
C(n,r) = n! / (r! * (n-r)!)
For n >= 0, C(n,r) = 0 if r < 0 or r > n.

Binomial identities
1 - C(n+1,r) = C(n,r) + C(n,r-1)
2 - Newtons Binomial Theorem
(x+y)^n = C(n,0) x^n + C(n,1) x^(n-1) y^1 + C(n,2) x^(n-2) y^2 + ... + C(n,r) x^(n-r) y^r + .. + C(n,n) y^n
3 - Symmetry rule :  C(n,k) = C(n,n-k)
4 - Factoring in :  C(n,k) = (n/k) C(n-1,k-1)
5 - Sum over k : sum[k=0 -> n ]C(n,k) = 2^n
6 - sum over n : sum[m=0 -> n ]C(m,k) = C(n+1,k+1)
7 - sum over n and k : sum[k=0 -> m]C(n+k,k) = C(n+m+1,m)
8 - sum of squares : C(n,0)^2 + C(n,1)^2 .... + C(n,n)^2 = C(2*n,n)
9 - weighted sum : sum[k=1 -> n] k*C(n,k) = n*2^(n-1) for n >= 1
10 -Fib : C(n,0) + C(n-1,1) + ... + C(n-k,k) + .... + C(0,n) = F(n+1)
11 - sum[j=1 -> n] j*C(n-j,r) = C(n+1,r+2)

Stars and bars for n identical balls and k >= 1 distinct boxes
1 - Nonempty boxes give C(n-1,k-1) for n >= k, and 0 otherwise.
2 - Empty boxes allowed gives C(n+k-1,k-1).

Multinomial theorem
In (c1*x1 + ... + cm*xm)^n, the coefficient of x1^k1 * ... * xm^km
is n! * product(ci^ki / ki!) when sum(ki) = n.

Ordered compositions of positive k count 2^(k-1). Place a separator
in any subset of the k-1 gaps between consecutive units. k = 0 has one empty composition.
For k distinct objects in n >= 1 distinct bins, ordered within each bin,
first order all k objects, then place n-1 dividers. The count is (k+n-1)!/(n-1)!.
*/
