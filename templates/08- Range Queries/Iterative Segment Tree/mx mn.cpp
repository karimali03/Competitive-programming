// Point assignment with range extrema and a dyadic split statistic.
// For aligned power-of-two ranges, need is the largest half-length of a recursive
// split whose left max exceeds its right min. need is non-associative; use only
// mx/mn/len on other ranges. 0-based inclusive; build/space O(n), ops O(log n).
const int INF = 1e9+5;
struct SegmentTree {
    struct node {
        int mx,mn,need,len;
    };

    int n; // Padded size (power of 2)
    vector<node> tree;
    node neutral;
   

    // Constructor pads size to the next power of 2
    SegmentTree(int size)  {
        n = 1;
        while (n < size) n <<= 1;
        
        neutral = {numeric_limits<int>::lowest(), numeric_limits<int>::max(), 0, 0};
        tree.assign(2 * n, neutral);
    }

    node merge(const node &a, const node &b) {
        if (!a.len) return b;
        if (!b.len) return a;
        int len = a.len+b.len;
        if(a.mx <= b.mn){
            return {max(a.mx,b.mx),min(a.mn,b.mn),max(a.need,b.need),len};
        }
        return {max(a.mx,b.mx),min(a.mn,b.mn),len/2,len};
    }

    // Build array in O(N)
    void build(const vector<int>& a) {
        fill(tree.begin() + n, tree.end(), neutral);
        // Place leaves
        for (int i = 0; i < (int)a.size(); i++) {
            tree[n + i] = {a[i],a[i],0,1};
        }
        // Build internal nodes bottom-up
        for (int i = n - 1; i > 0; --i) {
            tree[i] = merge(tree[i << 1], tree[i << 1 | 1]);
        }
    }

    // Point update: set position pos to new_val in O(log N)
    void update(int pos, int new_val) {
        pos += n; // Jump directly to leaf
        tree[pos] = {new_val,new_val,0,1};
        // Climb up and update parents
        while (pos >>= 1) {
            tree[pos] = merge(tree[pos << 1], tree[pos << 1 | 1]);
        }
    }

    // Query 1: Range query in [l, r] inclusive in O(log N)
    node query(int l, int r) {
        node resL = neutral, resR = neutral;
        // Convert to half-open interval [l, r+1)
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) resL = merge(resL, tree[l++]); // Merge left side
            if (r & 1) resR = merge(tree[--r], resR); // Merge right side
        }
        return merge(resL, resR);
    }
};
