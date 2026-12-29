// expected O(sqrt(p)) steps for smallest prime p, so O(n^(1/4))
u64 find_divisor(u64 n) { // n is composite
	u64 x = 0, y = 0, prod = 2, c = 1;
	auto f = [&](u64 v) { return ((u128)v * v + c) % n; };
	for (int i = 1; i % 40 || __gcd(prod, n) == 1; i++) {
		if (x == y) x = ++c, y = f(x);
		u64 q = (u128)prod * (x > y ? x - y : y - x) % n;
		if (q) prod = q;
		x = f(x), y = f(f(y));
	}
	return __gcd(prod, n);
}
// expected O(n^(1/4)), about 2 ms for the worst n near 1e18
// for n up to 1e12 the O(sqrt(n)) factor() is enough
void factor_big(u64 n, vector<u64> &p) { // not sorted, needs millerRabin
	if (n == 1) return;
	if (millerRabin(n)) return p.push_back(n);
	u64 d = find_divisor(n);
	factor_big(d, p), factor_big(n / d, p);
}
