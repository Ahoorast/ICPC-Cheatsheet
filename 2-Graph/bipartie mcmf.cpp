struct edge { int to, cap, cost, rev; };
vector<edge> g[maxn];
const ll inf = 1e18;
ll n, h[maxn], dst[maxn], prevv[maxn], preve[maxn];
void add_edge(int f, int t, int cap, int cost) {
	g[f].push_back({t, cap, cost, (int)g[t].size()});
	g[t].push_back({f, 0, -cost, (int)g[f].size() - 1});
}

// {flow, min cost}, flow <= maxFlow; no negative cycles
// min cost with any flow: also break when h[t] >= h[s]
pair<int, ll> mcmf(int s, int t, int maxFlow) {
	int f = 0;
	ll res = 0;
	fill(h, h + n, 0);
	for (bool changed = true; changed;) { // for negative costs
		changed = false;
		for (int v = 0; v < n; v++)
			for (auto &e : g[v])
				if (e.cap > 0 && h[e.to] > h[v] + e.cost)
					h[e.to] = h[v] + e.cost, changed = true;
	}
	while (f < maxFlow) {
		priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> que;
		fill(dst, dst + n, inf);
		dst[s] = 0;
		que.push({0, s});
		while (!que.empty()) {
			auto [d, v] = que.top();
			que.pop();
			if (dst[v] < d) continue;
			for (int i = 0; i < (int)g[v].size(); i++) {
				edge &e = g[v][i];
				ll nd = d + e.cost + h[v] - h[e.to];
				if (e.cap > 0 && dst[e.to] > nd) {
					dst[e.to] = nd;
					prevv[e.to] = v, preve[e.to] = i;
					que.push({nd, e.to});
				}
			}
		}
		if (dst[t] == inf) break;
		for (int v = 0; v < n; v++) h[v] += min(dst[v], dst[t]);
		int d = maxFlow - f;
		for (int v = t; v != s; v = prevv[v])
			d = min(d, g[prevv[v]][preve[v]].cap);
		f += d;
		res += (ll)d * (h[t] - h[s]);
		for (int v = t; v != s; v = prevv[v]) {
			edge &e = g[prevv[v]][preve[v]];
			e.cap -= d;
			g[v][e.rev].cap += d;
		}
	}
	return {f, res};
}
