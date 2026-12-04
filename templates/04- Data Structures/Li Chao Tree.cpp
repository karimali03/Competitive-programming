// Maximum of lines m*x+b with arbitrary insertion and query order.
// Supply all query coordinates to init. Large products use signed __int128.
struct LiChaoTree {
    struct Line {
        long long m, b;
        int id = -1;

        __int128 at(long long x) const { return (__int128)m * x + b; }
    };

    vector<long long> xs;
    vector<optional<Line>> tree;

    LiChaoTree(vector<long long> points = {}) { init(std::move(points)); }

    // O(n log n) preprocessing. The tree retains O(d) space for d distinct coordinates.
    void init(vector<long long> points) {
        sort(all(points));
        auto last = unique(all(points));
        xs = vector<long long>(points.begin(), last);
        tree = vector<optional<Line>>(4 * xs.size());
    }

    void add(Line line, int u, int l, int r) {
        auto &cur = tree[u];
        if (!cur) {
            cur = line;
            return;
        }

        int mid = l + (r - l) / 2;
        bool left_better = line.at(xs[l]) > cur->at(xs[l]);
        bool mid_better = line.at(xs[mid]) > cur->at(xs[mid]);
        if (mid_better) swap(line, *cur);
        if (l == r) return;

        if (left_better != mid_better) add(line, 2*u, l, mid);
        else add(line, 2*u+1, mid+1, r);
    }

    // O(log d). Lines are active on the full coordinate domain.
    void add_line(Line line) {
        if (!xs.empty()) add(line, 1, 0, xs.size() - 1);
    }

    // O(log d). Returns one maximizing line, with arbitrary ties.
    // Returns nullopt if x was omitted from init or no line has been added.
    optional<Line> best_line(long long x) const {
        auto it = lower_bound(all(xs), x);
        if (it == xs.end() || *it != x) return nullopt;

        int k = it - xs.begin();
        int l = 0, r = xs.size()-1, u = 1;
        optional<Line> best;
        while (tree[u]) {
            if (!best || tree[u]->at(x) > best->at(x)) best = tree[u];
            if (l == r) break;

            int mid = l + (r - l) / 2;
            if (k <= mid) {
                r = mid;
                u = 2*u;
            } else {
                l = mid+1;
                u = 2*u+1;
            }
        }
        return best;
    }

    optional<__int128> query(long long x) const {
        auto best = best_line(x);
        if (!best) return nullopt;
        return best->at(x);
    }
};
