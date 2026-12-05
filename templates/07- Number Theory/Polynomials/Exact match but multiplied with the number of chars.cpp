using cd = complex<double>;
const double fft_pi = acos(-1.0);

void fft(vector<cd> & a, bool invert) {
    int n = a.size();

    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1)
            j ^= bit;
        j ^= bit;

        if (i < j)
            swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2 * fft_pi / len * (invert ? -1 : 1);
        cd wlen(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) {
            cd w(1);
            for (int j = 0; j < len / 2; j++) {
                cd u = a[i+j], v = a[i+j+len/2] * w;
                a[i+j] = u + v;
                a[i+j+len/2] = u - v;
                w *= wlen;
            }
        }
    }

    if (invert) {
        for (cd & x : a)
            x /= n;
    }
}

vector<int> multiply(vector<int> const& a, vector<int> const& b) {
    vector<cd> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    int n = 1;
    while (n < (int)a.size() + (int)b.size())
        n <<= 1;
    fa.resize(n);
    fb.resize(n);

    fft(fa, false);
    fft(fb, false);
    for (int i = 0; i < n; i++)
        fa[i] *= fb[i];
    fft(fa, true);

    vector<int> result(n);
    for (int i = 0; i < n; i++)
        result[i] = round(fa[i].real());
    return result;
}

// O(26 N log N) time and O(N) space. Text is lowercase; pattern may also contain *.
// Returns all full 0-based alignments. A wildcard consumes exactly one character.
vector<int> wildcard_matches(const string& s, const string& patt) {
    int n = (int)s.length(), m = (int)patt.length();
    if (m == 0) {
        vector<int> all_positions(n + 1);
        iota(all_positions.begin(), all_positions.end(), 0);
        return all_positions;
    }
    if (m > n) return {};


    vector<int> poly1(n), poly2(m);

    vector<int> ans_match(n);

    for (int i = 0; i < 26; ++i) {
        for (int j = 0; j < n; ++j) {
            poly1[j] = (s[j] - 'a') == i;
        }
        for (int j = 0; j < m; ++j) {
            poly2[j] = (patt[m-j-1] - 'a') == i;
        }
        vector<int> ans = multiply(poly1, poly2);
        for (int j = 0; j <= n - m; ++j) {
            ans_match[j] += ans[m-1+j];
        }
    }


    vector<int> pos;
    int wild_cnt = (int)count(patt.begin(), patt.end(), '*');
    for (int i = 0; i <= n - m; ++i) {
        if(ans_match[i] == m - wild_cnt) {
            pos.push_back(i);
        }
    }

    return pos;
}

void solve(int) {
    string s, patt; cin >> s >> patt;
    auto pos = wildcard_matches(s, patt);
    cout << pos.size() << "\n";
    for(auto & p : pos) cout << p << " ";
    cout << "\n";

}