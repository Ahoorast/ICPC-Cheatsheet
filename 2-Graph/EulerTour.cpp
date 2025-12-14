void rm(int v, int u) {
    adj[v].erase(adj[v].find(u));
    adj[u].erase(adj[u].find(v));
}

void euler(int v) {
    while (adj[v].size()) {
	int u = *adj[v].begin();
	adj[v].erase(adj[v].begin());
	euler(u);
    }
    L.push_back(v);
}

for (int i = 1; i <= N * 2; i++)
    if ((int)(adj[i].size()) & 1)
	euler(i);
for (int i = 1; i <= N * 2; i++)
    if (adj[i].size())
	euler(i);
