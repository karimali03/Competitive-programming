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

// Write the first true integer in [lo,hi] to answer. Return false if absent.
// ok must change from false to true at most once. O(log(width+1)) predicate calls.
bool first_true(int lo, int hi, const function<bool(int)>& ok, int& answer) {
    if (lo > hi || !ok(hi)) return false;
    while (lo < hi) {
        int mid = (__int128)lo + ((__int128)hi - lo) / 2;
        if (ok(mid)) hi = mid;
        else lo = mid + 1;
    }
    answer = lo;
    return true;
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
