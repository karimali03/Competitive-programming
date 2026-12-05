// O(r*c*k) for a product (r by k)*(k by c). Coefficients use [0,MOD) residues.
const int MOD = 1e9+7;
struct Matrix {
    int rows = 0, cols = 0;
    vector<vector<int>> a;
    Matrix(){}; 
    Matrix(int r, int c) : rows(r), cols(c), a(r, vector<int>(c)) {}
 
    Matrix operator*(const Matrix &other) const {
        assert(cols == other.rows); 
        Matrix ret(rows, other.cols);
        for (int i = 0; i < rows; i++) {
            for (int k = 0; k < cols; k++) {
                for (int j = 0; j < other.cols; j++) {
                    ret.a[i][j] = (ret.a[i][j] + (__int128_t)a[i][k] * other.a[k][j]) % MOD;
                    if (ret.a[i][j] < 0) ret.a[i][j] += MOD;
                }
            }
        }
        return ret;
    }
};
 
// O(n^3 log(k+1)) time, O(n^2) space. Returns x^k and keeps x reusable.
Matrix expo(Matrix &x,int k){
    assert(x.rows == x.cols && k >= 0);
    Matrix base = x;
    Matrix ret(x.rows,x.cols);
    f(i,0,x.rows) ret.a[i][i] = 1;
    while(k > 0){
        if(k & 1) ret = ret * base;
        k >>= 1;
        if (k) base = base * base;
    }
    return ret;
}
