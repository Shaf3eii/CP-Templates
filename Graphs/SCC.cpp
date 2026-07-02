struct SCC {
    int n, timer = 0, sccCount = 0;
    vector<vector<int>> adj, dag;
    vector<int> low, dep, sccId, onStack;
    vector<int> st;

    SCC(int n) : n(n) {
        adj.resize(n + 1);
        low.assign(n + 1, 0);
        dep.assign(n + 1, 0);
        sccId.assign(n + 1, -1);
        onStack.assign(n + 1, 0);
    }

    void addEdge(int u, int v) { adj[u].push_back(v); }

    void dfs(int u) {
        low[u] = dep[u] = ++timer;
        st.push_back(u);
        onStack[u] = true;

        for (int v : adj[u]) {
            if (!dep[v]) {
                dfs(v);
                low[u] = min(low[u], low[v]);
            } else if (onStack[v]) { // back edge
                low[u] = min(low[u], dep[v]);
            }
        }

        if (low[u] == dep[u]) { // u is a root of SCC
            while (true) {
                int v = st.back(); st.pop_back();
                onStack[v] = false;
                sccId[v] = sccCount;
                if (v == u) break;
            }
            sccCount++;
        }
    }

    void build() {
        for (int i = 1; i <= n; ++i)
            if (!dep[i])
                dfs(i);

        // New graph is zero indexed
        // BE CAREFUL OF MUTIPLE EDGES
        dag.assign(sccCount, {});
        for (int u = 1; u <= n; ++u) {
            for (int v : adj[u]) {
                if (sccId[u] != sccId[v])
                    dag[sccId[u]].push_back(sccId[v]);
            }
        }

        // remove multilple edges 
        for (int i = 0; i < sccCount; ++i) {
            sort(dag[i].begin(), dag[i].end());
            dag[i].erase(unique(dag[i].begin(), dag[i].end()), dag[i].end());
        }
    }
};
