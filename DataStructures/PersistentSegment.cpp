// persistent + lazy, 0-based, [l, r). sample: range add, range sum
// for another problem change only the lines marked (*), e.g.
// add, max: val += x; merge = max; ID = -INF
// assign, sum: val = x * (e - b); lz = x; NOLZ = INF
// M: 2n + 8log(n) per upd + 4log(n) per get or put (real use is about 2/3)
struct node { int le, ri; ll val, lz; } t[M];
int n, cnt = 0, root[N];
ll a[N];
const ll NOLZ = 0; // (*) empty lazy
const ll ID = 0; // (*) merge(ID, x) = x

ll merge(ll x, ll y){
	return x + y; // (*)
}
int apply(int id, int b, int e, ll x){ // changed copy of id
	t[++cnt] = t[id];
	t[cnt].val += x * (e - b); // (*)
	t[cnt].lz += x; // (*) old lazy first, then x
	return cnt;
}
void shift(int id, int b, int e){
	// in place is safe: children are copied, id keeps its meaning
	if(t[id].lz == NOLZ) return;
	int m = (b + e) / 2;
	t[id].le = apply(t[id].le, b, m, t[id].lz);
	t[id].ri = apply(t[id].ri, m, e, t[id].lz);
	t[id].lz = NOLZ;
}
int build(int b, int e){
	int id = ++cnt, m = (b + e) / 2;
	t[id] = {0, 0, a[b], NOLZ};
	if(e - b == 1) return id;
	t[id].le = build(b, m);
	t[id].ri = build(m, e);
	t[id].val = merge(t[t[id].le].val, t[t[id].ri].val);
	return id;
}
int upd(int id, int b, int e, int l, int r, ll x){
	if(e <= l || r <= b) return id;
	if(l <= b && e <= r) return apply(id, b, e, x);
	shift(id, b, e);
	int c = ++cnt, m = (b + e) / 2;
	t[c].lz = NOLZ;
	t[c].le = upd(t[id].le, b, m, l, r, x);
	t[c].ri = upd(t[id].ri, m, e, l, r, x);
	t[c].val = merge(t[t[c].le].val, t[t[c].ri].val);
	return c;
}
int put(int id, int b, int e, int p, ll x){ // a[p] = x
	int c = ++cnt, m = (b + e) / 2;
	t[c] = {0, 0, x, NOLZ};
	if(e - b == 1) return c;
	shift(id, b, e);
	t[c].le = p < m ? put(t[id].le, b, m, p, x) : t[id].le;
	t[c].ri = p < m ? t[id].ri : put(t[id].ri, m, e, p, x);
	t[c].val = merge(t[t[c].le].val, t[t[c].ri].val);
	return c;
}
ll get(int id, int b, int e, int l, int r){
	if(e <= l || r <= b) return ID;
	if(l <= b && e <= r) return t[id].val;
	shift(id, b, e);
	int m = (b + e) / 2;
	return merge(get(t[id].le, b, m, l, r), get(t[id].ri, m, e, l, r));
}
int main(){
	root[0] = build(0, n);
	for(int i = 1; i <= q; i++)
		root[i] = upd(root[i - 1], 0, n, l, r, x);
	root[i] = put(root[i - 1], 0, n, p, x); // a[p] = x
	get(root[version], 0, n, l, r);
}
