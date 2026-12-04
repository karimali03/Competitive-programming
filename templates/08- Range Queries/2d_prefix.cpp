// Count 'g' cells in a static 1-based grid, n,m < N. init() is O(n*m).
// Inclusive rectangles are clipped to the grid; empty intersections return 0.
// Queries are O(1) by inclusion-exclusion. Global storage is O(N*N).

const int N = 505;
char v[N][N];
int pre[N][N];
int n,m,k; 

void init() {
    for (int i = 0; i <= n; ++i) pre[i][0] = 0;
    for (int j = 0; j <= m; ++j) pre[0][j] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            pre[i][j] = (v[i][j] == 'g')
                      + pre[i][j - 1]
                      + pre[i - 1][j]
                      - pre[i - 1][j - 1];
        }
    }
}

int query(int from_x,int from_y,int to_x,int to_y) {
    from_x = max((int)1, from_x); from_y = max((int)1, from_y);
    to_x = min(n , to_x);  to_y = min( m , to_y);
    if (from_x > to_x || from_y > to_y) return 0;
    return pre[to_x][to_y] - pre[from_x - 1][to_y] 
           - pre[to_x][from_y-1] + pre[from_x-1][from_y-1]; 
}
