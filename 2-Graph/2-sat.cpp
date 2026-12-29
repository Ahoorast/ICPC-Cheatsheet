void add_edge(int v, int u) {
	out[v].push_back(u), in[u].push_back(v);
}

void add_clause(int v, int u, int x, int y) { // v == x or u == y
	add_edge(v << 1 | !x, u << 1 | y);
	add_edge(u << 1 | !y, v << 1 | x);
}

void dfs(int v) {
	vis[v] = true;
	for (auto u: out[v]) {
		if (!vis[u])
			dfs(u);
	}
	L.push_back(v);
}


void dfs_c(int v) {
	comp[v] = cnt_comp;
	for (auto u: in[v])
	if (!comp[u])
		dfs_c(u);
}

bool check() { // N = 2 * vars, node v << 1 | 1 means v is true
	for (int i = 0; i < N; i++)
		if (!vis[i])
			dfs(i);
	reverse(L.begin(), L.end());
	cnt_comp = 0;
	for (auto v: L) {
		if (!comp[v]) {
			cnt_comp++;
			dfs_c(v);
		}
	}
	for (int i = 0; (i << 1 | 1) < N; i++)
		if (comp[i << 1] == comp[i << 1 | 1])
			return false;
	return true;
}

void print_true_vars() { // after check()
	vector<int> o;
	for (int i = 0; (i << 1 | 1) < N; i++)
		if (comp[i << 1 | 1] > comp[i << 1])
			o.push_back(i);
	cout << (int)(o.size()) << '\n';
	for (auto v: o)
		cout << v + 1 << ' ';
	cout << '\n';
}

