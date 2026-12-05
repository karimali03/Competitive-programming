// Exact product up to degree limit, inclusive. Coefficient products and
// partial sums must fit in int. O(min(m,limit+1)*min(n,limit+1)) time.
vector<int> multiply(vector<int> A,vector<int> B,int limit){
    if (A.empty() || B.empty() || limit < 0) return {};
    int m = A.size();
    int n = B.size();
    int sz = min(n + m - 2, limit) + 1;
    vector<int> prod(sz, 0);
    for(int i = 0; i < min(m,sz) ; i++){
        for(int j = 0; j < min(n, sz - i); j++){
            prod[i+j] += A[i] * B[j];
        }
    }
    return prod;
}
