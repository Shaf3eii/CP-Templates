const int N = 3e5 + 100, K = 20; // N = 2 * n - 1
int n;
int tin[N], flat[N], node[N], d[N], st[K][N], cands[4], timer = -1;
vector<int> adj[N];
 
void dfs_pre(int v, int p) {    
    tin[v] = ++timer;
    node[timer] = v;
    flat[timer] = timer;
    for (int u: adj[v]) {
        if (u == p) continue;
        d[u] = 1 + d[v];
        dfs_pre(u, v);
        flat[++timer] = tin[v];
    }
}
 
void init_LCA() {
    for (int i = 0; i <= timer; i++) st[0][i] = flat[i];
 
    for (int j = 1; j < K; j++)
        for (int i = 0; i + (1 << j) - 1 <= timer; i++)
            st[j][i] = min(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
}
 
int query(int l, int r) {
    int k = __lg(r - l + 1);
    int t = min(st[k][l], st[k][r - (1 << k) + 1]);
    return node[t];
}
 
int get_dist(int u, int v) {
    int l = min(tin[u], tin[v]), r = max(tin[u], tin[v]);
    int a = query(l, r);
    return d[u] + d[v] - 2 * d[a];
}