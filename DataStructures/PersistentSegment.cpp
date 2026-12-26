// persistent + lazy, 0-based, half-open. sample: range add, sum
// id = node, [l, r) = its range, [s, e) = asked range, x = value
// for another problem change only the lines marked (*):
// add, max: val += x; merge = max; ID = -INF
// assign, sum: val = x * len; lz = x; NOLZ = INF
// M: 2n + 8log(n) per upd + 4log(n) per get or put (real use is about 2/3)
const ll NOLZ = 0; // (*) empty lazy
const ll ID = 0; // (*) merge(ID, x) = x
struct node {
	int le, ri, len;
	ll val, lz;
	void apply(ll x){
		val += x * len; // (*)
		lz += x; // (*) old lazy first, then x
	}
} t[M];
int n, cnt = 0, root[N];
ll a[N];

ll merge(ll x, ll y){
	return x + y; // (*)
}
void pull(int id){
	t[id].val = merge(t[t[id].le].val, t[t[id].ri].val);
}
int copy(int id){
	t[++cnt] = t[id];
	return cnt;
}
void shift(int id){
	// in place is safe: children are copied, id keeps its meaning
	if(t[id].lz == NOLZ) return;
	t[id].le = copy(t[id].le);
	t[id].ri = copy(t[id].ri);
	t[t[id].le].apply(t[id].lz);
	t[t[id].ri].apply(t[id].lz);
	t[id].lz = NOLZ;
}
int build(int l, int r){
	int id = ++cnt, m = (l + r) / 2;
	t[id] = {0, 0, r - l, a[l], NOLZ};
	if(r - l == 1) return id;
	t[id].le = build(l, m);
	t[id].ri = build(m, r);
	pull(id);
	return id;
}
int upd(int id, int l, int r, int s, int e, ll x){
	if(r <= s || e <= l) return id;
	if(s <= l && r <= e){
		id = copy(id);
		t[id].apply(x);
		return id;
	}
	shift(id);
	id = copy(id);
	int m = (l + r) / 2;
	t[id].le = upd(t[id].le, l, m, s, e, x);
	t[id].ri = upd(t[id].ri, m, r, s, e, x);
	pull(id);
	return id;
}
int put(int id, int l, int r, int p, ll x){ // a[p] = x
	if(r - l == 1){
		id = copy(id);
		t[id].val = x;
		return id;
	}
	shift(id);
	id = copy(id);
	int m = (l + r) / 2;
	if(p < m) t[id].le = put(t[id].le, l, m, p, x);
	else t[id].ri = put(t[id].ri, m, r, p, x);
	pull(id);
	return id;
}
ll get(int id, int l, int r, int s, int e){
	if(r <= s || e <= l) return ID;
	if(s <= l && r <= e) return t[id].val;
	shift(id);
	int m = (l + r) / 2;
	return merge(get(t[id].le, l, m, s, e), get(t[id].ri, m, r, s, e));
}
int main(){
	root[0] = build(0, n);
	root[i] = upd(root[i - 1], 0, n, s, e, x); // a[s..e) += x
	root[i] = put(root[i - 1], 0, n, p, x); // a[p] = x
	get(root[version], 0, n, s, e);
}
