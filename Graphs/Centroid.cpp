
int n, k;
long long ans;
const int N = 2e5+5;
int sz[N] { }, cnt[N] { };
bool removed[N] { };
vector<int> adj[N];

int get_sz(int u, int p) {
    sz[u] = 1;
    for (auto v : adj[u]) {
        if (v == p or removed[v]) continue;
        sz[u] += get_sz(v, u);
    }
    return sz[u];
}

int get_centroid(int u, int p, int cur_sz) {
    for (auto v : adj[u]) {
        if (v == p or removed[v]) continue;
        if (sz[v] * 2 > cur_sz) return get_centroid(v, u, cur_sz);
    }
    return u;
}

void dfs(int u, int p, int depth, int delta) {
    if (depth > k) return;
    cnt[depth] += delta;
    for (auto v : adj[u]) {
        if (v == p or removed[v]) continue;
        dfs(v, u, depth + 1, delta);
    }
}

void get_ans(int u, int p, int depth) {
    if (depth > k) return;
    ans += cnt[k - depth];
    for (auto v : adj[u]) {
        if (v == p or removed[v]) continue;
        get_ans(v, u, depth + 1);
    }
}

void ديكومبوظ(int u) {
    int cur_sz = get_sz(u, u);
    int cent = get_centroid(u, u, cur_sz);

    // get the answer through cur centroid
    cnt[0] = 1;
    for (auto v : adj[cent]) {
        if (removed[v]) continue;
        get_ans(v, cent, 1);
        dfs(v, cent, 1, 1);
    }

    // clear global data structures
    {
        cnt[0] = 0;
        for (auto v : adj[cent]) {
            if (removed[v]) continue;
            dfs(v, cent, 1, -1);
        }
    }
    // or
    {
        memset(cnt, 0, cur_sz * sizeof(int));
    }

    // remove centroid and ديكومبوظ
    removed[cent] = true;
    for (auto v : adj[cent]) {
        if (removed[v]) continue;
        ديكومبوظ(v);
    }
}