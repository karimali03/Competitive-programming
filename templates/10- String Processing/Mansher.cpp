// Build/space O(n), is_pal O(1), cnt_start/cnt_end O(n).
/*

  d1[i] -> odd center i
  range = [i-d1[i]+1, i+d1[i]-1]

  d2[i] -> even center between i-1,i
  range = [i-d2[i], i+d2[i]-1]

  odd length  = 2*d1[i]-1
  even length = 2*d2[i]

  sum(d1)+sum(d2) = # palindromic substrings
  
*/
struct Manacher {
    int n;
    string s;
    vector<int> d1, d2;

    Manacher(string _s) : s(std::move(_s)) { build(); }

    void build() {
        n = s.size();
        d1.resize(n);
        d2.resize(n);
        // odd: [i-d1[i]+1 ... i+d1[i]-1]
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = (i > r ? 1 : min(d1[l+(r-i)], r-i+1));

            while (i-k >= 0 && i+k < n && s[i-k] == s[i+k])
                k++;

            d1[i] = k--;

            if (i+k > r) {
                l = i-k;
                r = i+k;
            }
        }

        // even: [i-d2[i] ... i+d2[i]-1]
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = (i > r ? 0 : min(d2[l+(r-i)+1], r-i+1));

            while (i-k-1 >= 0 && i+k < n && s[i-k-1] == s[i+k])
                k++;

            d2[i] = k--;

            if (i+k > r) {
                l = i-k-1;
                r = i+k;
            }
        }
    }

    // 0-indexed inclusive [l, r]
    bool is_pal(int l, int r) const {
        if (l > r) return true;
        assert(0 <= l && r < n);
        int len = r-l+1;

        if (len & 1) {
            int mid = l + len/2;
            return d1[mid] >= len/2 + 1;
        } else {
            int mid = l + len/2;
            return d2[mid] >= len/2;
        }
    }
    
    
    // {start, length} of a longest palindrome; leftmost on ties. O(n).
    pair<int,int> longest_palindrome() const {
        pair<int,int> best{0, 0};
        auto consider = [&](int start, int length) {
            if (length > best.second || (length == best.second && start < best.first))
                best = {start, length};
        };
        for (int i = 0; i < n; ++i) {
            consider(i - d1[i] + 1, 2 * d1[i] - 1);
            consider(i - d2[i], 2 * d2[i]);
        }
        return best;
    }

    long long count_palindromes() const {
        return accumulate(d1.begin(), d1.end(), 0LL) + accumulate(d2.begin(), d2.end(), 0LL);
    }

    vector<int> cnt_start(){
        vi cnt(n+1);

        for(int i = 0; i < n; i++){
            cnt[i-d1[i]+1]++; cnt[i+1]--;
            cnt[i-d2[i]]++;   cnt[i]--;
        }
        for(int i = 1; i < n; i++)
            cnt[i] += cnt[i-1];
        cnt.pop_back();
        return cnt;
    }
    
    
    vector<int> cnt_end(){
        vi cnt(n+1);

        for(int i = 0; i < n; i++){
            cnt[i]++;  cnt[i+d1[i]]--;
            cnt[i]++;  cnt[i+d2[i]]--;
        }
        for(int i = 1; i < n; i++)
            cnt[i] += cnt[i-1];
        cnt.pop_back();
        return cnt;
    }
};
