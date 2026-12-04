// Fixed-size 0-based array with point replacement and global MEX.
// O(n) construction/space, O(log n) set_value, O(1) mex.
class DynamicMex {
    vector<int> values, count;
    set<int> missing;

    bool in_domain(int x) const { return 0 <= x && x <= (int)values.size(); }

public:
    explicit DynamicMex(vector<int> initial)
        : values(std::move(initial)), count(values.size() + 1, 0) {
        for (int x : values)
            if (in_domain(x)) ++count[x];
        for (int x = 0; x < (int)count.size(); ++x)
            if (count[x] == 0) missing.insert(missing.end(), x);
    }

    void set_value(int i, int x) {
        assert(0 <= i && i < (int)values.size());
        int old = values[i];
        if (old == x) return;
        if (in_domain(old) && --count[old] == 0) missing.insert(old);
        if (in_domain(x) && count[x]++ == 0) missing.erase(x);
        values[i] = x;
    }

    int mex() const { return *missing.begin(); }
};
