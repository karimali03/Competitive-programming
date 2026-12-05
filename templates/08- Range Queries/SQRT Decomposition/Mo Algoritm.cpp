// Offline 0-based inclusive queries for sum_x x * frequency(x)^2.
// Values are in [0,1000000], query ids index the result. Sorts queries in place.
// O(q log q + (n+q)*sqrt(n)) time, O(q+1000001) auxiliary space.
// Use the contest int macro when answers can exceed 32 bits.
int SQ;
long long sum;
int frq[1'000'001]{};
struct Query
{
    int l, r, idx;
    bool operator < (const Query &other) const
    {
        if (l/SQ != other.l/SQ) return l/SQ < other.l/SQ;
        return (l/SQ) & 1 ? r > other.r : r < other.r;
    }
};
 
void add(int val) {
    sum -= 1LL * val * frq[val] * frq[val];
    frq[val]++;
    sum += 1LL * val * frq[val] * frq[val];
}

void del(int val) {
    sum -= 1LL * val * frq[val] * frq[val];
    frq[val]--;   
    sum += 1LL * val * frq[val] * frq[val];
}

vector<int> MO(vector<Query> &q, vector<int> &v){
    int n = v.size();
    SQ = sqrt(n) + 1;
    sum = 0;
    vector<int> res(q.size());
    sort(q.begin(), q.end());
    int l = 0 ,r = -1;
    for(auto [lq,rq,idx] : q){
        while(lq < l) add(v[--l]);
        while(rq > r) add(v[++r]);
        while(lq > l) del(v[l++]);
        while(rq < r) del(v[r--]);
        res[idx] = sum;
    }
    while (l <= r) del(v[l++]); // Leave frequencies empty for the next call.
    return res;
}
