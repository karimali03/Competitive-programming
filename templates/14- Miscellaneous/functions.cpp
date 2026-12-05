// Locale-sensitive single-byte case conversion. O(n) time, O(1) space.
void upper(string &s){
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::toupper(c); });
}

void lower(string &s){
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::tolower(c); });
}

// Collapse consecutive equal bytes. Sort first to remove duplicates anywhere.
// O(n) time, O(1) extra space.
void uni(string &s){
    auto it = unique(s.begin(), s.end());
    s.resize(distance(s.begin(), it));
}

// Sum positive multiples of c through n. Require n >= 0, c > 0 and a
// result representable in long long. O(1) time/space.
ll sum_all(ll n,ll c=1){
    assert(n >= 0 && c > 0);
    __int128 count = n / c;
    return count * (count + 1) * c / 2;
}

// setfill('0') sets the fill character to '0'.
// setw(3) sets the width to 3 for the next output.
//  setfill('0') << setw(3) <<


// Test intersection of two closed intervals. Each left endpoint <= right.
// O(1) time/space. Touching endpoints count as an intersection.
bool intersect(pair<int,int> a, pair<int,int> b) {
    return max(a.first, b.first) <= min(a.second, b.second);
}

