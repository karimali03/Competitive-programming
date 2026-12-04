// Group right endpoints with equal range aggregate. For each fixed left endpoint,
// predicate query(i, right) == current must stay false once it becomes false.
// Typical aggregates: bitwise OR/AND and GCD on nonnegative values.
template<class SparseTable, class Visit>
void calc(int n, SparseTable& spt, Visit visit) {
    int max_k = n ? 63 - __builtin_clzll(n) : 0;
    for (int i = 0; i < n; i++) {
        for (int l = i; l < n; ) {
            auto cur = spt.query(i, l);
            int r = l;
            for (int k = max_k; k >= 0; k--) {
                if (r + (1LL << k) < n && spt.query(i, r + (1LL << k)) == cur) {
                    r += (1LL << k);
                }
            }
            visit(i, l, r, cur);
            l = r + 1;
        }
    }
}

// Adapt the callback above to aggregate each inclusive group of right endpoints.
template<class SparseTable>
void calc(int n, SparseTable& spt) {
    calc(n, spt, [](int, int, int, auto) {});
}
