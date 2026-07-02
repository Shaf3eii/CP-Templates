const int INF = 1e18;
// empty subarrays are allowed
struct Node {
    int sum, lazy = 0, pre, suf, ans;
    bool isLazy = false;

    Node() : sum(0), pre(0), suf(0), ans(0) { }
    Node(int x) : sum(x) {
        pre = suf = ans = max(x, 0ll);
    }
    void updateNode(int x, int lx, int rx) {
        sum = x * (rx - lx);
        lazy = x;
        isLazy = true;
        pre = suf = ans = max(sum, 0ll);
    }
};


struct SagaraWithLazy {
#define leftChild  (node * 2 + 1)
#define rightChild (node * 2 + 2)
#define mid        ((lx + rx >> 1))

    int treeSize;
    vector<Node> segData;

    Node merge(Node& L, Node& R) {
        Node res = Node();
        res.sum = L.sum + R.sum;
        res.pre = max(L.pre, L.sum + R.pre);
        res.suf = max(R.suf, R.sum + L.suf);
        res.ans = max({L.ans, R.ans, L.suf + R.pre});
        return res;
    }


    void propagate(int node, int lx, int rx) {
        if (rx - lx == 1 or !segData[node].isLazy) return;

        segData[leftChild].updateNode(segData[node].lazy, lx, mid);
        segData[rightChild].updateNode(segData[node].lazy, mid, rx);

        segData[node].isLazy = segData[node].lazy = 0;
    }

    void update(int l, int r, int x, int node, int lx, int rx) {
        propagate(node, lx, rx);

        if (l >= rx or lx >= r) return;
        if (l <= lx and rx <= r) {
            segData[node].updateNode(x, lx, rx);
            return;
        }

        update(l, r, x, leftChild, lx, mid);
        update(l, r, x, rightChild, mid, rx);

        segData[node] = merge(segData[leftChild], segData[rightChild]);
    }


    Node query(int l, int r, int node, int lx, int rx) {
        propagate(node, lx, rx);

        if (l >= rx or lx >= r) return Node();
        if (l <= lx and rx <= r) {
            return segData[node];
        }

        Node left = query(l, r, leftChild, lx, mid);
        Node right = query(l, r, rightChild, mid, rx);

        return merge(left, right);
    }

public:
    SagaraWithLazy(int n) {
        treeSize = 1;
        while (treeSize < n) treeSize <<= 1;
        segData = vector<Node>(treeSize << 1);
    }

    void update(int l, int r, int x) {
        update(l, r, x, 0, 0, treeSize);
    }

    Node query(int l, int r) {
        return query(l, r, 0, 0, treeSize);
    }
#undef LeftChild
#undef RightChild
#undef mid
};

struct HLD {
    int n, timer;
    vector<vector<int>> adj;
    vector<int> bigChild, head, sz, depth, par, val, id;

    HLD(int n, vector<vector<int>>&adj, vector<int>& c) : n(n + 1), timer(0), adj(adj), sz(n + 1), depth(n + 1),
     par(n + 1), val(n + 1), head(n + 1), id(n + 1), bigChild(n + 1) {
        head[1] = depth[1] = 1;
        for (int i = 1; i <= n; ++i) val[i] = c[i];
        pre(1, 0);
        dfs(1, 0);
    }

    void pre(int u, int p) {
        par[u] = p;
        sz[u] = 1;

        for (auto v : adj[u]) {
            if (v ^ p) {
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


        for (auto v : adj[u]) {
            if ((v ^ p) and (v ^ bigChild[u])) {
                head[v] = v;
                dfs(v, u);
            }
        }
    }

    Node helper(Node n) {
        swap(n.pre, n.suf);
        return n;
    }

    int queryPath(int u, int v, SagaraWithLazy& st) {
        Node left, right;

        while (head[u] != head[v]) {
            if (depth[head[u]] > depth[head[v]]) {
                Node cur = st.query(id[head[u]], id[u] + 1);
                left = merge(left, helper(cur));
                u = par[head[u]];
            } else {
                Node cur = st.query(id[head[v]], id[v] + 1);
                right = merge(cur, right);
                v = par[head[v]];
            }
        }

        if (depth[u] > depth[v]) {
            Node cur = st.query(id[v], id[u] + 1);
            left = merge(left, helper(cur));
        } else {
            Node cur = st.query(id[u], id[v] + 1);
            right = merge(cur, right);
        }
        return merge(left, right).ans;
    }

    void updatePath(int u, int v, int c, SagaraWithLazy& st) {

        while (head[u] != head[v]) {
            if (depth[head[u]] > depth[head[v]]) {
                st.update(id[head[u]], id[u] + 1, c);
                u = par[head[u]];
            } else {
                st.update(id[head[v]], id[v] + 1, c);
                v = par[head[v]];
            }
        }

        if (depth[u] > depth[v]) {
            st.update(id[v], id[u] + 1, c);
        } else {
            st.update(id[u], id[v] + 1, c);
        }

    }

    Node merge(Node L, Node R) {
        Node res = Node();
        res.sum = L.sum + R.sum;
        res.pre = max(L.pre, L.sum + R.pre);
        res.suf = max(R.suf, R.sum + L.suf);
        res.ans = max({L.ans, R.ans, L.suf + R.pre});
        return res;
    }
};