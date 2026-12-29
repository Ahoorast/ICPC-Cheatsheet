// uses Line from Convex Trick
// min of lines at a point, any order, O(log N) each, 0 <= p < N
// first: fill(t, t + 4 * N, Line(0, INF)). max: negate k, b and the answer
Line t[4 * N];
void add(int id, int l, int r, Line x) {
	int m = (l + r) / 2;
	if (x.get(m) < t[id].get(m)) swap(x, t[id]);
	if (r - l == 1) return;
	if (x.get(l) < t[id].get(l)) add(id * 2, l, m, x);
	else if (x.get(r - 1) < t[id].get(r - 1)) add(id * 2 + 1, m, r, x);
}
ll get(int id, int l, int r, int p) {
	if (r - l == 1) return t[id].get(p);
	int m = (l + r) / 2;
	return min(t[id].get(p), p < m ? get(id * 2, l, m, p) : get(id * 2 + 1, m, r, p));
}
