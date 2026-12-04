// Strict nearest greater indices in O(n) time and space. Zero-based;
// no answer is n on the right and -1 on the left. kth_* counts individual
// greater elements relative to a[i], not jumps along a first-greater chain.
// kth_* takes O(n*k) time, O(n+k) space for valid k; scaled-length count is O(n).
vector<int> NGE(vector<int> &v){
    int n = v.size();
    stack<int>st;
    vector<int>res(n,n);
    for(int i = 0 ; i < n ; i++){
        while(!st.empty() && v[st.top()] < v[i]){ // > for NSE
            res[st.top()] = i; st.pop();
        }
        st.push(i);
    }
    return res;
}

vector<int> PGE(vector<int> &v){
    int n = v.size();
    stack<int>st;
    vector<int>res(n,-1);
    for(int i = n-1 ; i >= 0 ; i--){
        while(!st.empty() && v[st.top()] < v[i]){ // > for PSE
            res[st.top()] = i; st.pop();
        }
        st.push(i);
    }
    return res;
}


vector<int> kth_NGE(vector<int> &v , int k){
    int n = v.size();
    vector<int>res(n,n);
    if (k < 1 || k >= n) return res;
    vector<stack<int>>st(k);
    for(int i = 0 ; i <  n ;i++){
        for(int j = k-1 ; j >= 0 ;j--){
            stack<int> cur;
            while(!st[j].empty() && v[st[j].top()] < v[i]){ // > for NSE
                cur.push(st[j].top()); 
                st[j].pop();
            }
            while(!cur.empty()){
                auto idx = cur.top(); cur.pop();
                if(j == k-1) res[idx] = i;
                else st[j+1].push(idx);
            }
        }
        st[0].push(i);
    }
    return res;
}

vector<int> kth_PGE(vector<int> & v , int k){
    int n = v.size();
    vector<int>res(n,-1);
    if (k < 1 || k >= n) return res;
    vector<stack<int>>st(k);
    for(int i = n-1 ; i >= 0 ;i--){
        for(int j = k-1 ; j >= 0 ;j--){
            stack<int> cur;
            while(!st[j].empty() && v[st[j].top()] < v[i]){ // > for NSE
                cur.push(st[j].top()); 
                st[j].pop();
            }
            while(!cur.empty()){
                auto idx = cur.top(); cur.pop();
                if(j == k-1) res[idx] = i;
                else st[j+1].push(idx);
            }
        }
        st[0].push(i);
    }
    return res;
}

// Count subarrays of length multiplier * max with min >= limit.
// Choose the leftmost equal maximum as the owner of each subarray.
long long count_max_scaled_length(vector<int>& v, int multiplier, int limit) {
    int n = v.size();
    vector<int> ng = NGE(v), pg(n, -1), wl(n, -1), wr(n, n);
    stack<int> st;
    int last = -1;
    for (int i = 0; i < n; ++i) {
        while (!st.empty() && v[st.top()] < v[i]) st.pop();
        if (!st.empty()) pg[i] = st.top();
        st.push(i);
        if (v[i] < limit) last = i;
        wl[i] = last;
    }
    last = n;
    for (int i = n - 1; i >= 0; --i) {
        if (v[i] < limit) last = i;
        wr[i] = last;
    }
    long long ret = 0;
    for (int i = 0; i < n; ++i) {
        __int128 len = (__int128)v[i] * multiplier;
        if (len <= 0 || len > n) continue;
        int L = max(pg[i] + 1, wl[i] + 1);
        int R = min(ng[i] - 1, wr[i] - 1);
        int left = max(i - (int)len + 1, L);
        int right = min(i, R - (int)len + 1);
        if (left <= right) ret += right - left + 1;
    }
    return ret;
}
