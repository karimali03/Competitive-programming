// Maximum of lines m*x+b with arbitrary insertion and query order.
// Supply all query coordinates to init. Large products use signed __int128.
struct LiChaoTree {
    struct Line {
        long long m, b;
        int id = -1;

        __int128 at(long long x) const { return (__int128)m * x + b; }
    };

    struct Node {
        Line line{};
        bool used = false;
    };

    vector<long long> xs;
    vector<Node> tree;

    LiChaoTree(vector<long long> points = {}) { init(std::move(points)); }

    // O(n log n) preprocessing. The tree retains O(d) space for d distinct coordinates.
    void init(vector<long long> points) {
        sort(all(points));
        auto last = unique(all(points));
        xs = vector<long long>(points.begin(), last);
        tree = vector<Node>(4 * xs.size());
    }

    void add(Line line, int u, int l, int r) {
        Node &cur = tree[u];
        if (!cur.used) {
            cur = {line, true};
            return;
        }

        int mid = l + (r - l) / 2;
        bool left_better = line.at(xs[l]) > cur.line.at(xs[l]);
        bool mid_better = line.at(xs[mid]) > cur.line.at(xs[mid]);
        if (mid_better) swap(line, cur.line);
        if (l == r) return;

        if (left_better != mid_better) add(line, 2*u, l, mid);
        else add(line, 2*u+1, mid+1, r);
    }

    // O(log d). Lines are active on the full coordinate domain.
    void add_line(Line line) {
        if (!xs.empty()) add(line, 1, 0, xs.size() - 1);
    }

    // O(log d). Writes one maximizing line, with arbitrary ties.
    // Returns false if x was omitted from init or the tree has no lines.
    bool best_line(long long x, Line& best) const {
        auto it = lower_bound(all(xs), x);
        if (it == xs.end() || *it != x || !tree[1].used) return false;

        int k = it - xs.begin();
        int l = 0, r = xs.size()-1, u = 1;
        best = tree[1].line;
        while (tree[u].used) {
            if (tree[u].line.at(x) > best.at(x)) best = tree[u].line;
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
        return true;
    }

    bool query(long long x, __int128& value) const {
        Line best;
        if (!best_line(x, best)) return false;
        value = best.at(x);
        return true;
    }
};
