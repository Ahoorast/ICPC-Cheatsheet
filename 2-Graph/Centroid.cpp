void dfs_sz(int v, int par = 0) {
	sz[v] = 1, mx[v] = 0;
	for (auto u: adj[v])
		if (!mark[u] && u ^ par) {
			dfs_sz(u, v);
			sz[v] += sz[u];
			if (sz[u] > sz[mx[v]])
				mx[v] = u;
		}
}
 
void solve(int v) {
	dfs_sz(v);
	int n = sz[v];
	while (2 * sz[mx[v]] > n)
		v = mx[v];
	mark[v] = true; // v is the centroid
	for (auto u: adj[v])
		if (!mark[u])
			solve(u);
}
