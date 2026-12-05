// Transpose the leading n by n block in place, using 0-based indexing.
// O(n^2) time and O(1) extra space.
void trans(vii & v ,int n){
    for(int i  = 0 ; i <  n; i++){
        for(int j = i+1 ; j <  n;  j++){
            swap(v[i][j],v[j][i]);
        }
    }
}
