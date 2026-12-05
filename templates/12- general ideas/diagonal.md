# Diagonals in position and time

When an object moves one unit per time step on a line, plot it as a point `(x,t)`. A right-moving run keeps `x-t` fixed. A left-moving run keeps `x+t` fixed. The same transforms apply to grid diagonals in coordinates `(x,y)`.

```text
x − t          x =  0   1   2   3   4
              -----------------------
t = 0          |   0   1   2   3   4
t = 1          |  -1   0   1   2   3
t = 2          |  -2  -1   0   1   2
t = 3          |  -3  -2  -1   0   1
t = 4          |  -4  -3  -2  -1   0

x + t          x =  0   1   2   3   4
              -----------------------
t = 0          |   0   1   2   3   4
t = 1          |   1   2   3   4   5
t = 2          |   2   3   4   5   6
t = 3          |   3   4   5   6   7
t = 4          |   4   5   6   7   8
```

- **Group events by diagonal.** If a run can collect events only at its own invariant, group by `x-t` or `x+t`, then sort each group by time. Grouping costs expected O(n) with hashing or O(n log n) by sorting and uses O(n) space.
- **Find a meeting.** Write `u=x-t` and `v=x+t`. Their intersection is `x=(u+v)/2` and `t=(v-u)/2`. Require equal parity for a meeting at integer time and restrict the result to both runs' time intervals. For example, objects starting at 0 and 3 and moving toward each other cross at time 1.5.
- **Rotate Manhattan geometry.** In grid coordinates, `u=x+y` and `v=x-y` turn an L1 ball into an axis-aligned square. Carry the equal-parity constraint when counting integer points. Widen before computing either sum or difference.
