// Count pairs i < j with v[i] > v[j], and sort v[l..r] in place (0-based).
// O(m log(m+1)) time and O(m) extra space for m = r-l+1 elements.
long long countInversions(vi &v,int l,int r){
    if(l >= r) return 0;
    int mid = l + (r-l)/2;
    long long res = countInversions(v,l,mid) + countInversions(v,mid+1,r);
    vi x(r-l+1);
    int i = l , j = mid+1 , k = 0;
    while(i <= mid && j <= r){
        if(v[i] <= v[j]){
            res+=(j-mid-1);
            x[k++] = v[i++];
        }
        else x[k++] = v[j++];
    }
    while(i <= mid){
        res+=(j-mid-1);
        x[k++] = v[i++];
    }
    while(j <= r){
        x[k++] = v[j++];
    }
    for(int i = l ; i <= r ; i++) v[i] = x[i-l];
    return res;
}
