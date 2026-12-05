// Group right endpoints with equal range aggregate. For each fixed left endpoint,
// predicate query(i, right) == current must stay false once it becomes false.
// Pass a zero-based inclusive range query returning int, such as OR, AND or GCD.
// visit(left, first_right, last_right, value) receives each inclusive group.
void calc(int n, const function<int(int, int)>& query,
          const function<void(int, int, int, int)>& visit) {
    int max_k = n ? 63 - __builtin_clzll(n) : 0;
    for (int i = 0; i < n; i++) {
        for (int l = i; l < n; ) {
            int cur = query(i, l);
            int r = l;
            for (int k = max_k; k >= 0; k--) {
                if ((1LL << k) < n - r && query(i, r + (1LL << k)) == cur) {
                    r += (1LL << k);
                }
            }
            visit(i, l, r, cur);
            l = r + 1;
        }
    }
}
