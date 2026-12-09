#include <bits/stdc++.h>
using namespace std;
int main(int c, char** v) {
    ifstream in(v[1]), out(v[2]), ans(v[3]);
    int n, target;
    if (!(in >> n >> target) || n < 0) return 1;
    
    vector<int> values(n);
    for (int& value : values) {
            if (!(in >> value)) return 1;
    }
    
    long long actual, expected;
    if (!(out >> actual) || !(ans >> expected)) return 1;
    
    string extra;
    if (out >> extra) return 1;
    return actual == expected ? 0 : 1;
}
