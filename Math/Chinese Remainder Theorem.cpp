// O(log(min(m, n))), the lcm must fit in ll
// x = a mod m and x = b mod n -> {x, lcm(m, n)}, {-1, -1} if impossible
pair<ll, ll> crt(ll a, ll m, ll b, ll n) { // needs egcd
	auto t = egcd(m, n);
	if ((b - a) % t.d) return {-1, -1};
	ll l = m / t.d * n;
	ll k = (__int128)(b - a) / t.d * t.x % (n / t.d);
	ll x = (a + (__int128)k * m) % l;
	return {x < 0 ? x + l : x, l};
}
pair<ll, ll> crt(vector<ll> a, vector<ll> m) { // x = a[i] mod m[i], all i
	pair<ll, ll> res = {0, 1};
	for (int i = 0; i < (int)a.size() && res.second != -1; i++)
		res = crt(res.first, res.second, a[i], m[i]);
	return res;
}
