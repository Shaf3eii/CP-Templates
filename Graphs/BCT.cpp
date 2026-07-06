struct BCT {
    int n, timer, num_blocks;
    vector<vector<int>> adj, tree;
    vector<int> dfn, low, st;

    BCT(int n) : n(n) {
        adj.resize(n + 1);
        tree.resize(2 * n + 1); 
        dfn.assign(n + 1, 0);
        low.assign(n + 1, 0);
        timer = 0;
        num_blocks = 0;
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs(int u, int p = 0) {
        dfn[u] = low[u] = ++timer;
        st.push_back(u);
        
        for (int v : adj[u]) {
            if (v == p) continue;
            if (dfn[v]) {
                low[u] = min(low[u], dfn[v]);
            } else {
                dfs(v, u);
                low[u] = min(low[u], low[v]);
                
                if (low[v] >= dfn[u]) {
                    num_blocks++;
                    int block_id = n + num_blocks; 
                    
                    while (true) {
                        int node = st.back(); st.pop_back();
                        tree[block_id].push_back(node);
                        tree[node].push_back(block_id);
                        if (node == v) break;
                    }
                    tree[block_id].push_back(u);
                    tree[u].push_back(block_id);
                }
            }
        }
    }

    void build() {
        for (int i = 1; i <= n; i++) {
            if (!dfn[i]) {
                dfs(i);
                st.clear();
            }
        }
        
        for(int i = 1; i <= n + num_blocks; i++){
            sort(tree[i].begin(), tree[i].end());
            tree[i].erase(unique(tree[i].begin(), tree[i].end()), tree[i].end());
        }
    }
};