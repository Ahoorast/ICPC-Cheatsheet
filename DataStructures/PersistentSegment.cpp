// range add, range sum on [l, r); 0-based, every version stays usable
// lz is never pushed down (push would copy nodes), queries add it on the way
// M = 2n + q * (4log(n) + 1), about 15e6 for n = q = 2e5; point updates: 2n + q * (log(n) + 2)
int n, cnt = 0, le[M], ri[M], root[N];
ll a[N], sum[M], lz[M];

int build(int b, int e){ // not needed if a is all 0: use root[0] = 0
	int id = ++cnt;
	if(e - b == 1){
		sum[id] = a[b];
		return id;
	}
	int m = (b + e) / 2;
	le[id] = build(b, m);
	ri[id] = build(m, e);
	sum[id] = sum[le[id]] + sum[ri[id]];
	return id;
}

int upd(int id, int b, int e, int l, int r, ll x){
	if(e <= l || r <= b) return id;
	int t = ++cnt;
	le[t] = le[id], ri[t] = ri[id], lz[t] = lz[id];
	sum[t] = sum[id] + x * (min(e, r) - max(b, l));
	if(l <= b && e <= r){
		lz[t] += x;
		return t;
	}
	int m = (b + e) / 2;
	le[t] = upd(le[id], b, m, l, r, x);
	ri[t] = upd(ri[id], m, e, l, r, x);
	return t;
}

ll get(int id, int b, int e, int l, int r){
	if(e <= l || r <= b) return 0;
	if(l <= b && e <= r) return sum[id];
	int m = (b + e) / 2;
	return lz[id] * (min(e, r) - max(b, l))
		+ get(le[id], b, m, l, r) + get(ri[id], m, e, l, r);
}

int main(){
	root[0] = build(0, n);
	for(int i = 1; i <= q; i++) // a[l..r) += x
		root[i] = upd(root[i - 1], 0, n, l, r, x);
	get(root[version], 0, n, l, r);
}
