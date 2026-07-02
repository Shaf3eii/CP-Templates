struct HLD {
    int n, timer;
    vector<vector<pair<int, int>>> adj;
    vector<int> bigChild, head, sz, depth, par, val, id;

    HLD(int n, vector<vector<pair<int, int>>>&adj) : n(n + 1), timer(0), adj(adj), sz(n + 1), depth(n + 1), par(n + 1), val(n + 1), head(n + 1), id(n + 1), bigChild(n + 1) {
        head[1] = depth[1] = 1;
        pre(1, 0);
        dfs(1, 0);
    }

    void pre(int u, int p) {
        par[u] = p;
        sz[u] = 1; 

        for (auto [v, w] : adj[u]) {
            if (v ^ p) {
                val[v] = w;
                depth[v] = depth[u] + 1;
                pre(v, u);
                sz[u] += sz[v];
                if (bigChild[u] == 0 or sz[bigChild[u]] < sz[v]) bigChild[u] = v;
            }
        }
    }

    void dfs(int u, int p) {
        id[u] = timer++;

        if (bigChild[u]) {
            head[bigChild[u]] = head[u];
            dfs(bigChild[u], u);
        }

        
        for (auto [v, _] : adj[u]) {
            if ((v ^ p) and (v ^ bigChild[u])) {
                head[v] = v;
                dfs(v, u);
            }
        }
    }

    vector<pair<int, int>> path(int u, int v) { // returns 0-based ranges
        vector<pair<int, int>> ret;
        while (true) {
            if (head[u] == head[v]) {
                if (depth[u] > depth[v]) swap(u, v);
                ret.push_back({id[u] + 1, id[v]}); // edge path trick
                break;
            }
            
            if (depth[head[u]] < depth[head[v]]) swap(u, v);
            ret.push_back({id[head[u]], id[u]});
            u = par[head[u]];
        }  
        return ret;
    }
};