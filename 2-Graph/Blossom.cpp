// maximum matching in a general graph, O(n^3), 1-based
int match[N], p[N], base[N], vis[N], bl[N], tim;
vector<int> adj[N];
bitset<N> used;
int get_lca(int v, int u) {
	++tim;
	while (v) {
		v = base[v];
		vis[v] = tim;
		v = p[match[v]];
	}
	while (vis[base[u]] != tim)
		u = p[match[base[u]]];
	return base[u];
}
void mark_path(int v, int b, int c) {
	while (base[v] != b) {
		bl[base[v]] = bl[base[match[v]]] = tim;
		p[v] = c;
		c = match[v];
		v = p[match[v]];
	}
}
int bfs(int r) {
	for (int i = 1; i <= n; ++i) {
		used[i] = p[i] = 0;
		base[i] = i;
	}
	queue<int> q;
	used[r] = 1;
	q.push(r);
	while (q.size()) {
		int v = q.front();
		q.pop();
		for (auto u : adj[v]) {
			if (base[v] == base[u] || match[v] == u)
				continue;
			if (u == r || (match[u] && p[match[u]])) {
				int b = get_lca(v, u);
				mark_path(v, b, u);
				mark_path(u, b, v);
				for (int i = 1; i <= n; ++i) {
					if (bl[base[i]] != tim)
						continue;
					base[i] = b;
					if (!used[i]) {
						used[i] = 1;
						q.push(i);
					}
				}
			}
			else if (!p[u]) {
				p[u] = v;
				if (!match[u])
					return u;
				used[match[u]] = 1;
				q.push(match[u]);
			}
		}
	}
	return 0;
}
int max_matching() {
	int ans = 0;
	for (int i = 1; i <= n; ++i) {
		if (match[i])
			continue;
		int v = bfs(i);
		if (!v)
			continue;
		++ans;
		while (v) {
			int pv = p[v], ppv = match[pv];
			match[v] = pv;
			match[pv] = v;
			v = ppv;
		}
	}
	return ans;
}
