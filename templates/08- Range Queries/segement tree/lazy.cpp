// Range assignment + range sum, inclusive 0-based. Build/space O(n), query/update O(log n).
// A separate pending flag is required: assigning zero is a valid operation.
struct SegmentTree {
    struct node {
        int val;
    };
    
    vector<node> tree;
    vector<int> lazy;
    vector<bool> pending;
    node neutral = {0};
    int no_operation = 0;
    
    int n;
    int sz;

    SegmentTree(int size) {
        sz = size;
        n = 1;
        while (n < size) n <<= 1;
        tree.resize(2 * n, neutral);
        lazy.resize(2 * n, no_operation);
        pending.resize(2 * n, false);
    }

    node merge(const node &a, const node &b) {
        return {a.val + b.val}; // Change operation if needed
    }

    void push(int v, int tl, int tr , int deg = 2) {
        if(deg == 0) return;
        if (pending[v]) { // if there is a pending operation
            tree[v].val = (tr - tl + 1) * lazy[v];
        }
        if (tl != tr) {
            if(pending[v]) { // propagate the lazy value to children
                    lazy[v * 2 + 1] = lazy[v];
                    lazy[v * 2 + 2] = lazy[v];
                    pending[v * 2 + 1] = pending[v * 2 + 2] = true;
                }
            push(v * 2 + 1, tl, (tl + tr) / 2 , deg-1); 
            push(v * 2 + 2, (tl + tr) / 2 + 1, tr , deg-1);
        }
        lazy[v] = no_operation;
        pending[v] = false;
    }

    void build(vector<int> &a, int v, int tl, int tr) {
        if (tl == tr) {
            tree[v] = tl < (int)a.size() ? node{a[tl]} : neutral;
        } else {
            int tm = (tl + tr) / 2;
            build(a, v * 2 + 1, tl, tm);
            build(a, v * 2 + 2, tm + 1, tr);
            tree[v] = merge(tree[v * 2 + 1], tree[v * 2 + 2]);
        }
    }
    
    void build(vector<int> &a){
        fill(pending.begin(), pending.end(), false);
        if (sz) build(a,0,0,sz-1);
    }

    node query(int v, int tl, int tr, int l, int r) {
        push(v, tl, tr);
        if (l > r) return neutral;
        if (l == tl && r == tr) return tree[v];
        int tm = (tl + tr) / 2;
        node left = query(v * 2 + 1, tl, tm, l, min(r, tm));
        node right = query(v * 2 + 2, tm + 1, tr, max(l, tm + 1), r);
        return merge(left, right);
    }
    
    node query(int l,int r){
        return query(0,0,sz-1,l,r);
    }
    // set [l,r] to x
    void update(int v, int tl, int tr, int l, int r, int x) {
        push(v, tl, tr);
        if (l > r) return;
        if (l == tl && r == tr) {
             lazy[v] = x;
             pending[v] = true;
            push(v, tl, tr);
        } else {
            int tm = (tl + tr) / 2;
            update(v * 2 + 1, tl, tm, l, min(r, tm), x);
            update(v * 2 + 2, tm + 1, tr, max(l, tm + 1), r, x);
            tree[v] = merge(tree[v * 2 + 1], tree[v * 2 + 2]);
        }
    }
    
    void update(int l,int r,int idx){
         update(0,0,sz-1,l,r,idx);
    }
};

