void dfs(int u, int p) {
    in[u] = low[u] = timer++;
    int ch = 0;
    for (auto v : adj[u]) {
        if (v ^ p) {
            if (in[v]) {
                low[u] = min(low[u], in[v]);
            } else {
                dfs(v, u, adj, in, low, timer, IS_ART);
                low[u] = min(low[u], low[v]);
                if (low[v] > in[u]) IS_BRIDGE(u, v);
				if (low[v] >= in[u] and p != -1) IS_ART[u] = true;
                ch++;
            }
        }
    }

    if (p == -1 and ch > 1) IS_ART[u] = true;
}
