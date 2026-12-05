#pragma push_macro("int")
#undef int
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#pragma pop_macro("int")
using namespace __gnu_pbds;

#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>

// GNU PBDS requires a strict ordering. Use {value, unique ID} for duplicates.
using pbds = tree<pair<int, long long>, null_type, less<pair<int, long long>>,
                  rb_tree_tag, tree_order_statistics_node_update>;

struct ordered_multiset {
    pbds t;
    long long timer = 0;

    void insert(int x) {
        t.insert({x, timer++});
    }

    bool erase(int x) {
        auto it = t.lower_bound({x, -1});
        if (it == t.end() || it->first != x) return false;
        t.erase(it);
        return true;
    }

    // Count keys strictly below x.
    int order_of_key(int x) const {
        return t.order_of_key({x, -1});
    }

    // Select the 0-based rank, while allowing -1 as an ordinary key.
    bool kth(int k, int& value) const {
        if (k < 0 || size_t(k) >= t.size()) return false;
        value = t.find_by_order(k)->first;
        return true;
    }

    // Compatibility wrapper. Prefer kth when -1 is a valid key.
    int find_by_order(int k) const {
        int value = -1;
        kth(k, value);
        return value;
    }

    int size() const { return t.size(); }
    void clear() { t.clear(); timer = 0; }
};

// ordered_set s;
// s.insert(2);
// auto it = s.find_by_order(0); // Compare with s.end() before dereferencing.
// int rank = s.order_of_key(5);
