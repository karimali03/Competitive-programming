// Sorted 0-based range [start,end). Return end if no qualifying element exists.
// O(log(end-start+1)) time and O(1) extra space.
int lower_bound(vector<int>& v, int start, int end, int val) {
    int l = start, r = end;

    while (l < r) {
        int mid = l + (r - l) / 2;

        if (v[mid] < val) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }

    return l;
}

// First true integer in the closed range [lo,hi], or nullopt if absent.
// ok must change from false to true at most once. O(log(width+1)) predicate calls.
template<class Predicate>
optional<int> first_true(int lo, int hi, Predicate ok) {
    if (lo > hi || !ok(hi)) return nullopt;
    while (lo < hi) {
        int mid = (__int128)lo + ((__int128)hi - lo) / 2;
        if (ok(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

int upper_bound(vector<int>& v, int start, int end, int val) {
    int l = start, r = end;

    while (l < r) {
        int mid = l + (r - l) / 2;

        if (v[mid] <= val) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }

   
    return l;
}
