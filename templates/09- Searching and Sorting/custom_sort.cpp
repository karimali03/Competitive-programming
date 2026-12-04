// Lexicographic pair ordering compares first, then second. Use strict
// comparisons so equal keys compare false in both directions.
// max-heap by first, then second
struct PairPQMax {
    bool operator()(const pair<int,int> &a, const pair<int,int> &b) const {
        if (a.first != b.first) return a.first < b.first; // bigger first first
        return a.second < b.second;                      // then bigger second
    }
};

// min-heap by first, then second
struct PairPQMin {
    bool operator()(const pair<int,int> &a, const pair<int,int> &b) const {
        if (a.first != b.first) return a.first > b.first; // smaller first first
        return a.second > b.second;                      // then smaller second
    }
};

priority_queue<pair<int,int>, vector<pair<int,int>>, PairPQMax> pq_max;
priority_queue<pair<int,int>, vector<pair<int,int>>, PairPQMin> pq_min;



// ascending by first, then second
struct PairMapAsc {
    bool operator()(const pair<int,int> &a, const pair<int,int> &b) const {
        if (a.first != b.first) return a.first < b.first;
        return a.second < b.second;
    }
};

// descending by first, then second
struct PairMapDesc {
    bool operator()(const pair<int,int> &a, const pair<int,int> &b) const {
        if (a.first != b.first) return a.first > b.first;
        return a.second > b.second;
    }
};

set<pair<int,int>, PairMapAsc> st_asc;
set<pair<int,int>, PairMapDesc> st_desc;

map<pair<int,int>, int, PairMapAsc> mp_asc;
map<pair<int,int>, int, PairMapDesc> mp_desc;

// Examples inside solve():
// sort(v.begin(), v.end(), PairMapAsc{});
// sort(v.begin(), v.end(), PairMapDesc{});

struct node {
    int x, y, d;
    node(int x=0,int y=0,int d=0):x(x),y(y),d(d){}
    bool operator<(const node &rhs) const {
        return d > rhs.d;
    }
};

