typedef complex<double> C;
#define rep(i, a, b) for (int i = a; i < (b); ++i)
void fft(vector<C> &a) {
	int n = a.size(), L = 31 - __builtin_clz(n);
	static vector<complex<long double>> R(2, 1);
	static vector<C> rt(2, 1);  // (^ 10% faster if double)
	for (static int k = 2; k < n; k *= 2) {
		R.resize(n);
		rt.resize(n);
		auto x = polar(1.0L, acos(-1.0L) / k);
		rep(i, k, 2 * k) rt[i] = R[i] = i & 1 ? R[i / 2] * x : R[i / 2];
	}
	vi rev(n);
	rep(i, 0, n) rev[i] = (rev[i / 2] | (i & 1) << L) / 2;
	rep(i, 0, n) if (i < rev[i]) swap(a[i], a[rev[i]]);
	for (int k = 1; k < n; k *= 2)
		for (int i = 0; i < n; i += 2 * k) rep(j, 0, k) {
				// C z = rt[j+k] * a[i+j+k]; // (25% faster if hand-rolled)  ///
				// include-line
				auto x = (double *)&rt[j + k],
				     y = (double *)&a[i + j + k];  /// exclude-line
				C z(x[0] * y[0] - x[1] * y[1],
				    x[0] * y[1] + x[1] * y[0]);  /// exclude-line
				a[i + j + k] = a[i + j] - z;
				a[i + j] += z;
			}
}

typedef vector<ll> vl;
// O(N log N) time and O(N) space. Requires 1 <= M <= 2e9 and inputs in [0,M).
// Floating rounding limits depend on coefficients and length; prefer NTTCRT for exactness.
vl convMod(const vl &a, const vl &b, int M) {
	if (a.empty() || b.empty()) return {};
	vl res(a.size() + b.size() - 1);
	int n = 1, cut = (int)sqrt(M);
	while ((size_t)n < res.size()) n <<= 1;
	vector<C> L(n), R(n), outs(n), outl(n);
	rep(i, 0, a.size()) L[i] = C((int)a[i] / cut, (int)a[i] % cut);
	rep(i, 0, b.size()) R[i] = C((int)b[i] / cut, (int)b[i] % cut);
	fft(L), fft(R);
	rep(i, 0, n) {
		int j = -i & (n - 1);
		outl[j] = (L[i] + conj(L[j])) * R[i] / (2.0 * n);
		outs[j] = (L[i] - conj(L[j])) * R[i] / (2.0 * n) / 1i;
	}
	fft(outl), fft(outs);
	rep(i, 0, res.size()) {
		ll av = (ll)(real(outl[i]) + .5), cv = (ll)(imag(outs[i]) + .5);
		ll bv = (ll)(imag(outl[i]) + .5) + (ll)(real(outs[i]) + .5);
		res[i] = ((av % M * cut + bv) % M * cut + cv) % M;
	}
	return res;
}
template <int M> vl convMod(const vl &a, const vl &b) {
    return convMod(a, b, M);
}

// Runtime-modulus wrapper. Pass MODE explicitly if using a different modulus.
vi conv(vi &A, vi &B, int modulus = 1000000007) {
    auto result = convMod(vl(A.begin(), A.end()), vl(B.begin(), B.end()), modulus);
    return vi(result.begin(), result.end());
}

#undef rep
