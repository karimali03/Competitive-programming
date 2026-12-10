greedy contest notes
====================

1. thinking when stuck
----------------------

[structure] work backward from a valid/optimal answer.
  assume an answer exists. what must be true about it?
  derive necessary conditions, then check if they are sufficient.
  ex: adjacent sums must be odd -> parities alternate -> build that pattern.

[forced choices] handle what must happen; optimize the remaining freedom.
  ex: a position with only one possible value must use that value.

[change perspective] think about what to leave, remove, or do in reverse.
  ex: maximize sum of k chosen items -> minimize sum of n-k left items.

[bottleneck] identify what actually prevents achieving a target.
  ex: to make max(a) <= x, every element > x must be fixed.
  ask: can the available operations fix all of them?
  focus on violations, but remember operations may affect other elements.

[future options] prefer the choice that preserves more possibilities.
  if two choices give the same benefit, use the one that leaves more freedom.
  ex: use resource 5 instead of 8 for a requirement of 4.
  try handling tight constraints first or delaying flexible decisions.
  these are heuristics unless you can prove dominance.


2. practical greedy patterns
----------------------------

[01] cheapest first -- maximize count under a budget
  equal benefit per item, independent choices, nonnegative costs.
  buy items in increasing cost order until the next one is unaffordable.
  why: same benefit, less money spent, more budget left.
  ex: costs [4,1,2], budget 3 -> take 1 and 2.

[02] differences -- minimize/maximize a sum with two choices
  leave cost a[i], take cost b[i], exactly k taken, independent choices.
  start with base = sum(a[i]); taking i changes it by b[i]-a[i].
  minimize sum: take k smallest differences.
  maximize sum: take k largest differences.
  ex: a=[1,8], b=[7,9], k=1 -> take item 2 for min sum (diff=1).

[03] absolute costs -- minimize the maximum with two choices
  leave cost a[i], take cost b[i], exactly k taken, independent choices.

  case 1: b[i] >= a[i] for every i (taking increases cost).
    take k smallest b[i].
    ans = max(max(all a[i]), max(b[i] of taken items)).
    why: the initial maximum cannot decrease; avoid creating large costs.
    ex: a=[1,8], b=[7,9], k=1 -> take item 1, max=8 instead of 9.

  case 2: b[i] <= a[i] for every i (taking decreases cost).
    take k largest a[i].
    ans = max(max(all b[i]), max(a[i] of left items)).
    why: attack the largest original costs, not the largest reductions.
    ex: a=[9,8], b=[7,1], k=1 -> take item 1, max=8 instead of 9.

  case 3: mixed inequalities (also works for cases 1 and 2).
    fix a target maximum x. each item is either:
      a[i]<=x, b[i]<=x -> free choice
      a[i]> x, b[i]<=x -> must take
      a[i]<=x, b[i]> x -> must leave
      a[i]> x, b[i]> x -> impossible
    feasible if no impossible item and must_take <= k <= must_take + free.
    binary search the smallest feasible x.
    ex: a=[8,2,4], b=[3,9,5], x=5, k=2
        -> must take item 1, leave item 2, freely take item 3.

  takeaway: sum -> differences; max -> absolute costs and bottlenecks.

[04] pair extremes -- minimize the maximum pair sum
  all items must be paired, no restrictions on which items can pair.
  sort and pair the smallest remaining with the largest remaining.
  why: the largest item needs the smallest partner to limit its sum.
  ex: [1,2,5,8] -> (1,8), (2,5); max sum=9.

[05] smallest adequate resource -- maximize number of matches
  each resource can be used once; each match has equal value.
  a resource can satisfy a requirement iff capacity >= requirement.
  sort both sides; process easiest requirements first.
  use the smallest adequate resource; discard resources too small
  for even the easiest remaining requirement.
  why: don't waste a powerful resource on an easy task.
  ex: needs [2,5], resources [3,5] -> 2 uses 3, 5 uses 5.

[06] earliest finish -- maximize number of non-overlapping intervals
  sort by ending time; take the next compatible interval.
  why: finishing earlier leaves more time for future intervals.
  ex: [1,4], [2,3], [3,5] -> take [2,3], [3,5] (touching allowed).
  assumes equal value per interval.

[07] farthest reach -- minimize intervals to cover a line
  cur = rightmost point of the continuously covered prefix (initially L).
  among intervals with left <= cur, choose maximum right endpoint.
  advance cur; repeat until cur >= R. if no progress, impossible.
  why: same cost, more coverage, more future options.
  ex: cover [0,7] with [0,2], [0,4], [3,7] -> [0,4], [3,7].
  works when all choices have equal cost and more coverage never hurts.

[08] sweep + priority queue -- choices become available gradually
  sort by availability (time, position, threshold, etc.).
  sweep through events and insert newly eligible choices into pq.
  remove invalid/expired choices as needed; extract best valid choice.
  ex: jobs (release,priority)=(1,4),(1,2),(2,9), one job per time.
      choose priorities 4,9,2 when highest available priority is required.
  sweep answers: what can i choose?
  pq answers: which available choice is best?
  pq is an implementation technique; prove the selection rule separately.

[09] greedy with regret -- replace instead of rejecting
  accept items tentatively. when a constraint is violated, consider
  removing the worst selected item (possibly the newly added item).
  ex: maximize equal-value jobs completed by deadlines on one machine,
      all jobs available initially, nonnegative durations.
      sort by deadline; add duration to total and max heap.
      if total > current deadline, remove longest selected job.
      (duration,deadline)=(4,4),(2,5),(3,5) -> drop 4, keep 2 and 3.
  why: keep the same count while freeing the most time.
  prove that the replacement preserves earlier constraints too.

[10] discover sorting order -- compare adjacent A B vs B A
  when order matters and the sorting criterion is unclear:
    calculate cost(AB) and cost(BA), then simplify cost(AB) <= cost(BA).
  ex: minimize sum of completion times, all jobs initially available.
      durations a,b: cost(AB)=2a+b, cost(BA)=2b+a.
      2a+b <= 2b+a -> a<=b -> shorter jobs first.
  check that swapping doesn't hurt the rest of the sequence and that
  the comparator is a strict weak ordering (including consistent ties).

[11] lexicographically smallest -- smallest feasible next choice
  earlier positions matter more than all later positions.
  build left to right; try candidates in increasing order.
  choose the first that still permits a valid completion.
  ex: lexicographically smallest topological order of a DAG:
      repeatedly extract smallest zero-indegree vertex from a min heap.
  locally valid != globally feasible.
  main challenge: efficiently check whether completion is still possible.

[12] binary search + greedy -- minimize max / maximize min
  finding the optimal answer may be hard; checking a fixed answer is easier.
    fix x -> turn objective into constraint -> greedy feasibility check.
  ex: split nonnegative array into at most k contiguous parts,
      each with sum <= x. extend each part as far as possible.
      if any element > x, impossible; otherwise count the parts.
      a=[3,2,4,1,5], x=5, k=3 -> [3,2] | [4,1] | [5] -> feasible.
  minimize max -> first feasible x; maximize min -> last feasible x.
  prove both monotonicity and correctness of the greedy check.

[13] unlock choices -- prerequisites / monotone gains
  if an action never makes other actions unavailable, never consumes a
  limited resource, and can only improve the state, take available actions
  until no more can be taken (assuming the process terminates).
  ex: power=2, actions (required power,gain)=(2,3),(5,1),(8,4).
      power 2 -> 5 -> 6; last action stays locked.
  for this power example, sort by required power and stop at first failure.
  why: doing an available action now cannot hurt future choices.
  if a budget, cost, deadline, or negative gain is involved, recheck safety.


3. quick correctness checks
---------------------------

[exchange] take an optimal solution that disagrees with my greedy choice.
  can i replace/swap its choice with mine without making it worse?
  ex: replace its first interval with an earlier-finishing one.

[stay ahead] after each step, is greedy at least as good on a useful measure?
  ex: after j intervals, greedy ends no later than any other valid
      selection of j intervals (scheduled in chronological order).

[dominance] same immediate benefit, at least the same future possibilities.
  if A preserves every future option of B, A dominates B.
  ex: use resource 5 instead of 8 for a requirement of 4.
  if their future options are identical, either choice is fine.

[necessary vs sufficient]
  necessary: every valid answer satisfies the condition.
  sufficient: satisfying the condition guarantees a valid answer exists.
  do my observations prove both directions, or only rule out impossibility?

[break it] try n=2 or 3, ties, extreme values, and tight constraints.
  ask: can this local choice block a better future solution?
  if unsure, compare against brute force on small random cases.


remember: these are patterns to try, not universal rules.
check the objective, assumptions, and proof before coding.
