// O(n log n), exact, result mod 998244353, size up to 2^23
const ll MOD = 998244353, ROOT = 3;
ll power(ll a, ll b) {
	ll res = 1;
	for (; b; b >>= 1, a = a * a % MOD)
		if (b & 1) res = res * a % MOD;
	return res;
}
void ntt(vector<ll> &a, bool invert) { // size is a power of 2
	int n = a.size();
	for (int i = 1, j = 0; i < n; i++) {
		int bit = n >> 1;
		for (; j & bit; bit >>= 1) j ^= bit;
		j ^= bit;
		if (i < j) swap(a[i], a[j]);
	}
	ll g = power(ROOT, (MOD - 1) / n);
	if (invert) g = power(g, MOD - 2);
	vector<ll> w(n, 1);
	for (int i = 1; i < n; i++) w[i] = w[i - 1] * g % MOD;
	for (int len = 2; len <= n; len <<= 1)
		for (int i = 0; i < n; i += len)
			for (int j = 0; j < len / 2; j++) {
				ll u = a[i + j], v = a[i + j + len / 2] * w[n / len * j] % MOD;
				a[i + j] = (u + v) % MOD;
				a[i + j + len / 2] = (u - v + MOD) % MOD;
			}
	ll inv = power(n, MOD - 2);
	if (invert) for (ll &x: a) x = x * inv % MOD;
}
vector<ll> multiply_mod(vector<ll> a, vector<ll> b) { // values in [0, MOD)
	int n = 1;
	while (n < (int)(a.size() + b.size())) n <<= 1;
	a.resize(n), b.resize(n);
	ntt(a, false), ntt(b, false);
	for (int i = 0; i < n; i++) a[i] = a[i] * b[i] % MOD;
	ntt(a, true);
	return a;
}
