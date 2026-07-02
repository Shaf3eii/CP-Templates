struct BCC {
    int n, timer = 0, curId = 0;
    vector<vector<pair<int, int>>> adj;
    vector<vector<int>> tree;
    vector<int> dep, low, compId, st, bridges;

    BCC(int n) : n(n) {
        adj.resize(n + 1);
        dep.assign(n + 1, 0);
        low.assign(n + 1, 0);
        compId.assign(n + 1, -1);
    }

    void addEdge(int u, int v, int idx) {
        adj[u].push_back({v, idx});
        adj[v].push_back({u, idx});
    }

    void dfs(int u, int pEdge = -1) {
        dep[u] = low[u] = ++timer;
        st.push_back(u);

        for (auto [v, e] : adj[u]) {
            if (e == pEdge) continue;
            if (dep[v]) {
                low[u] = min(low[u], dep[v]);
            } else {
                dfs(v, e);
                low[u] = min(low[u], low[v]);
                if (low[v] > dep[u]) bridges.push_back(e);
            }
        }

        if (low[u] == dep[u]) {
            while (true) {
                int v = st.back(); st.pop_back();
                compId[v] = curId;
                if (v == u) break;
            }
            curId++;
        }
    }

    void build() {
        for (int i = 1; i <= n; ++i)
            if (!dep[i]) dfs(i);

        tree.assign(curId, {});
        for (int u = 1; u <= n; ++u) {
            for (auto [v, e] : adj[u]) {
                if (compId[u] != compId[v])
                    tree[compId[u]].push_back(compId[v]);
            }
        }

        for (int i = 0; i < curId; ++i) {
            sort(tree[i].begin(), tree[i].end());
            tree[i].erase(unique(tree[i].begin(), tree[i].end()), tree[i].end());
        }
    }
};
