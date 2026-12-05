/*
=== Core Probability ===
For equally likely outcomes, P(A) is the fraction favorable to A.
P(A or B) = P(A) + P(B) - P(A and B)
P(A and B) = P(A) * P(B|A)
P(A and B) = P(A) * P(B)         (If A and B are independent)
P(not A) = 1 - P(A)              (Complementary Probability - often easier to calculate)
P(A|B) = P(A and B) / P(B)       (Conditional Probability, P(B) > 0)
Bayes' Theorem: P(A|B) = P(B|A) * P(A) / P(B)

=== Core Expected Value (EV) ===
E(X) = Sum[ value(i) * P(X = value(i)) ]  (Definition)
**E(X + Y) = E(X) + E(Y)** (Linearity of Expectation - THE MOST IMPORTANT TRICK. X and Y can be dependent.)
E(c * X) = c * E(X)              (Scaling)
When X counts occurring events, X = sum I_i and E(X) = sum E(I_i).
Indicator Variable I_A: E(I_A) = 1 * P(A) + 0 * P(not A) = P(A)

=== Common Tricks & Scenarios ===
Contribution Technique: Total E(X) = Sum(E(X_i)) = Sum(P(event i) * value(event i))
Independent trials with constant success probability p > 0 take 1/p trials in expectation until the first success.
N trials each having success probability p yield N*p successes in expectation, even if dependent.
Waiting Time: E(time to get N items) = Sum[ E(time from i-1 to i items) ]
E(max(X,Y)) can exceed max(E(X),E(Y)).
Independence implies E(X*Y) = E(X) * E(Y).

=== DP with Probability ===
State: dp[i] = Probability of reaching state i
Transition: dp[i] = Sum( dp[j] * P(transition from j to i) )
Base Case: dp[start_state] = 1
Process states by time or a topological order so each contribution is added once.

=== DP with Expected Value ===
State: dp[i] = Expected cost/value *starting from* state i *to the end*
Transition: dp[i] = Sum( P(i -> j) * (cost(i -> j) + dp[j]) )
Example (cost is 1 per step): dp[i] = 1 + Sum( P(i -> j) * dp[j] )
Base Case: dp[end_state] = 0 (No cost to go from the end to the end)

=== DP with Cycles in EV ===
Let C_i be the expected immediate cost (including self-loops).
E_i = C_i + P_ii * E_i + sum[j != i] P_ij * E_j.
For P_ii < 1 divide C_i + sum[j != i] P_ij * E_j by 1-P_ii.
Example: pay 1 per turn and finish with probability 1/4. E = 1 + (3/4)*E gives E = 4.
When other states also depend on i, solve the coupled linear system.
For expected hitting time, check that the reachable chain absorbs with probability 1.
*/
