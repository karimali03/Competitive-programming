// O(N log N) time, O(N) space for convolution. Coefficients in [0,mod).
// XOR uses a prime mod for which N is invertible; AND and OR do not divide.
int add(int a, int b) {
  return (1LL * a + b) % mod;
}

int sub(int a, int b) {
  return (1LL * a - b + mod) % mod;
}

ll poww(ll a, ll b) {
  ll ret = 1;
  while (b) {
    if (b & 1) ret = ret * a % mod;
    a = a * a % mod;
    b >>= 1;
  }
  return ret;
}

// In-place transform on a power-of-two length. The inverse XOR is unscaled.
void fwht(vector<int> &a, int inv, int operation) {
  int sz = a.size();
  for (int len = 1; 2 * len <= sz; len <<= 1) {
    for (int i = 0; i < sz; i += 2 * len) {
      for (int j = 0; j < len; j++) {
        int x = a[i + j];
        int y = a[i + j + len];

        if (operation == 0) {
          if (!inv)  a[i + j] = y, a[i + j + len] = add(x,  y);
          else  a[i + j] = sub(y, x), a[i + j + len] = x;
        }
        else if (operation == 1) {
          if (!inv)  a[i + j + len] = add(x, y);
          else  a[i + j + len] = sub(y, x);
        }
        else {
          a[i + j] = add(x, y);
          a[i + j + len] = sub(x, y);
        }
      }
    }
  }
}

vector<int> mul(vector<int> a, vector<int> b, int operation) { // 0:AND, 1:OR, 2:XOR
  assert(a.size() == b.size() && 0 <= operation && operation <= 2);
  if (a.empty()) return {};
  int sz = a.size();
  assert((sz & (sz - 1)) == 0);
  fwht(a, 0, operation);
  fwht(b, 0, operation);
  vector<int> c(sz);
  for (int i = 0; i < sz; ++i) {
    c[i] = 1ll * a[i] * b[i] % mod;
  }
  fwht(c, 1, operation);
  if (operation == 2) {
    int sz_inv = poww(sz, mod - 2);
    for (int i = 0; i < sz; ++i) {
      c[i] = 1ll * c[i] * sz_inv % mod;
    }
  }
  return c;
}
