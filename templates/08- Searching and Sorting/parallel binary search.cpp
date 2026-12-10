/*
 ============================================================================
  PARALLEL BINARY SEARCH (PBS) — offline, many queries, one monotone answer each
 ============================================================================
  WHEN TO USE:
    - Many queries, each answered by a binary search over the SAME timeline
      of updates (here: "add positions one by one, tallest first").
    - Checking one query at one time point is fast IF you've already applied
      the first `mid` updates to a data structure.
    - The predicate is MONOTONE in time: false false ... false TRUE TRUE ...
      We want the FIRST time it becomes true.

  IDEA:
    Each query keeps its own range [L, R] over time indices.
    Every round (log n rounds total):
      1. Put each unfinished query in the bucket of its mid = (L+R)/2.
      2. Reset the DS, then sweep mid = 0..n-1, applying update #mid
         and checking every query in buckets[mid].
      3. If the check passes, record the answer and go left (R = mid-1).
         If it fails, go right (L = mid+1).
    Total cost: O(log n * (n * update + q * query)).

  THIS INSTANCE (CF 484E "Sign on Fence" style):
    Query (l, r, w): what is the MAX height H such that, inside [l, r],
    there are w consecutive planks all with height >= H?
    -> Sort heights in DESCENDING order. "Time" mid = we have switched on
       (set to 1) every position whose height is >= h[mid][0].
    -> The segment tree stores the longest run of consecutive 1s (.ans).
    -> Predicate: longest run of 1s in [l, r] >= w. As mid grows,
       more 1s get switched on, so the predicate is monotone.
    -> The first mid where it's true gives the largest height, h[mid][0].

  TO ADAPT TO A NEW PROBLEM, CHANGE ONLY:
    (a) what one "time step" means: the sort order plus st.update(...)
    (b) the check inside the bucket loop
    (c) what you store in ans[idx] when the check passes
    (d) st.build(n) must FULLY reset the DS to the "time = -1" state
 ============================================================================
*/

    int n; cin>>n;
    // h[i] = {height, original position}
    vector<array<int,2>> h(n);
    f(i,0,n){
        int x; cin>>x;
        h[i] = {x,i};
    }
    // Descending by height: time step `mid` switches on the mid-th tallest plank.
    // (Change this sort to change what "time" means.)
    sort(rall(h));

    int q; cin>>q;
    // x[i] = {w, l, r}  (0-indexed l, r)
    vector<array<int,3>> x(q);
    f(i,0,q){
        int l,r,w; cin>>l>>r>>w; l--,r--;
        x[i] = {w , l , r};
    }

    // Per-query binary search state over the time indices [0, n-1].
    // ans[i] holds the best value found so far. It is updated only when the check passes.
    vector<int> L(q),R(q),ans(q);
    // buckets[t] = queries whose current mid is t (filled again every round)
    vii buckets(n);
    f(i,0,q) L[i]=0,R[i]=n-1;

    // Puts every still-active query (L <= R) into the bucket of its mid.
    // Returns false once every query has converged, which ends the main loop.
    auto update = [&]() -> bool{
        bool vld = false;
        for(int i = 0;i < q ; i++){
            if(L[i] <= R[i]){
                buckets[(L[i]+R[i])>>1].push_back(i);
                vld = true;
            }
        }
        return vld;
    };

    SegmentTree st(n);   // longest run of consecutive 1s (node has .ans)
    // About log2(n) rounds. Each round = one full sweep over time.
    while(update()){
        st.build(n);     // RESET: all zeros, i.e. no updates applied yet
        for(int mid = 0; mid < n ; mid++){
            // Apply time step `mid`: switch on the position of the mid-th tallest plank.
            st.update(h[mid][1],1);

            // The DS now holds exactly updates 0..mid, so check every query parked here.
            for(auto &idx : buckets[mid]){
                auto [w,l,r] = x[idx];
                if(st.query(l,r).ans >= w){   // predicate TRUE at time mid
                    ans[idx] = h[mid][0];     // candidate answer (height at this time)
                    R[idx] = mid - 1;         // try an earlier time = a taller height
                }else{
                    L[idx] = mid + 1;         // need more time = more planks on
                }
            }
            buckets[mid].clear();             // empty the bucket for the next round
        }
    }

    for(int i = 0;i < q ; i++) cout<<ans[i]<<"\n";