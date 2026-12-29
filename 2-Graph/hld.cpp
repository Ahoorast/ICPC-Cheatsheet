void dfs_sz(int v = 0) {
    sz[v] = 1;
    for(auto &u: g[v]) { // g has children only
        par[u] = v;
        dfs_sz(u);
        sz[v] += sz[u];
        if(sz[u] > sz[g[v][0]]) {
            swap(u, g[v][0]);
        }
    }
}

void dfs_hld(int v = 0) {
    in[v] = t++;
    for(auto u: g[v]) {
        nxt[u] = (u == g[v][0] ? nxt[v] : u);
        dfs_hld(u);
    }
    out[v] = t;
}

/*
Then you will have such array that subtree of V correspond to segment [in(v), out(v)) 
and the path from V to the last vertex in ascending heavy path from V(which is nxt(v)) 
will be [in(nxt(v)), in(v)] subsegment 
which gives you the opportunity to process queries on paths 
and subtrees simultaneously in the same segment tree. 
*/

// O(log^2 n), get(s, e) and merge from a segment tree on in[]
ll path(int u, int v) {
	ll res = ID;
	for (; nxt[u] != nxt[v]; v = par[nxt[v]]) {
		if (in[nxt[u]] > in[nxt[v]]) swap(u, v);
		res = merge(res, get(in[nxt[v]], in[v] + 1));
	}
	if (in[u] > in[v]) swap(u, v); // u is now the lca
	return merge(res, get(in[u], in[v] + 1));
}
