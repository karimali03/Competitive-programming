# One-sided changes and minimum cost

For a sum of independent nonnegative change costs, a greedy scan is enough when the feasible sequences have a componentwise greatest or least solution and each coordinate cost is monotone in the direction of change.

- **Only decreases.** Require `b[i] <= a[i]` and `b[i] <= b[i-1]+K`. Set `b[0]=a[0]` and then `b[i]=min(a[i], b[i-1]+K)`. This minimizes `sum(a[i]-b[i])`.
- **Only increases.** Require `b[i] >= a[i]` and `b[i] >= b[i-1]+K`. Set `b[0]=a[0]` and then `b[i]=max(a[i], b[i-1]+K)`. This minimizes `sum(b[i]-a[i])`.

For the decreasing case, induction shows that any feasible predecessor is at most the greedy predecessor. Its successor must therefore be at most the greedy successor. Reverse the inequalities for increases. With input `{5,9,1}` and `K=2`, the decrease optimum is `{5,7,1}` with cost 2.

Changing a coordinate further can constrain its neighbors. For example, `{3,4}` violates the max-rise-0 constraint even though `{4,4}` was feasible. With a coupled constraint such as `b[0]+b[1] <= 5` and upper bounds `{4,3}`, each coordinate maximum is feasible separately and the pair of maxima is infeasible. Establish the extremal property before applying the scan. For right-neighbor constraints, reverse the scan when the dependency points right. With additional backward dependencies, first check whether propagation around a cycle introduces an inconsistency.

The [adjustment helpers](<directional adjustment.cpp>) return the adjusted sequence and exact `__int128` cost in O(n) time and space. Differences and step sums are widened before arithmetic. A bound outside the signed 64-bit domain makes the instance infeasible only when every permissible adjustment crosses that bound.
