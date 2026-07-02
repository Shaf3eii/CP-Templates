// Lazy Segment Tree works up to large ranges [0, 1e18]
// * range_add(l, r, val): add 'val' to range [l, r]
// * query(l, r): returns sum in range [l, r]

const int MOD = 1e9 + 7;
class LazySparseSagara {
private:
    struct Node {
        int sum = 0;
        int lazy = 0;
        Node *left = nullptr;
        Node *right = nullptr;
    };
    Node *root = new Node;
    int n;

    int combSum(int a, int b) { return (a % MOD + b % MOD) % MOD; }

    void apply(Node *cur, int len, int val) {
        if (!cur) return;
        cur->lazy = (cur->lazy + val) % MOD;
        cur->sum = (cur->sum + (val % MOD * (len % MOD)) % MOD) % MOD;
    }

    void push_down(Node *cur, int l, int r) {
        if (!cur->left) cur->left = new Node;
        if (!cur->right) cur->right = new Node;
        int m = (l + r) / 2;
        apply(cur->left, m - l + 1, cur->lazy);
        apply(cur->right, r - m, cur->lazy);
        cur->lazy = 0;
    }

    void range_add(Node *cur, int l, int r, int ql, int qr, int val) {
        if (!cur || qr < l || ql > r) return;
        if (ql <= l && r <= qr) {
            apply(cur, r - l + 1, val);
        } else {
            push_down(cur, l, r);
            int m = (l + r) / 2;
            range_add(cur->left, l, m, ql, qr, val);
            range_add(cur->right, m + 1, r, ql, qr, val);
            cur->sum = combSum(cur->left->sum, cur->right->sum);
        }
    }

    int range_sum(Node *cur, int l, int r, int ql, int qr) {
        if (!cur || qr < l || ql > r) return 0;

        if (ql <= l && r <= qr) return cur->sum;

        int m = (l + r) / 2;

        int overlap_len = min(r, qr) - max(l, ql) + 1;
        int extra = (cur->lazy % MOD * (overlap_len % MOD)) % MOD;

        return combSum(extra, combSum(range_sum(cur->left, l, m, ql, qr),
                                      range_sum(cur->right, m + 1, r, ql, qr)));
    }

public:
    LazySparseSagara(int n) : n(n) {}

    void range_add(int ql, int qr, int val) {
        range_add(root, 1, n, ql, qr, val);
    }

    int query(int ql, int qr) {
        return range_sum(root, 1, n, ql, qr);
    }
};


//////////////////////////////////////////// Another Template
// * range_add(l, r, val): add 'val' to range [l, r[
// * query(l, r): returns sum in range [l, r[
const int mod = 1e9 + 7;
struct TreeNode {
    int sum = 0, lazy = 0, isLazy = 0;
    TreeNode *left = nullptr, *right = nullptr;

    TreeNode() {}
    TreeNode(int x): sum(x) {}
    TreeNode(TreeNode *&a, TreeNode *&b): left(a), right(b) {}

    void update(int x, ll lx, ll rx) {
        sum += 1ll * x * ((rx - lx) % mod) % mod;
        if(sum >= mod) sum -= mod;
        lazy += x, isLazy = 1;
        if(lazy >= mod) lazy -= mod;
    }
};

using Node = TreeNode*;

struct DynamicLazySagara {
    Node root = new TreeNode();
    const ll n;

    DynamicLazySagara(ll n): n(n) {}

    void propagate(Node &cur, ll lx, ll rx) {
        ll m = (lx + rx) / 2;
        if (cur->left == nullptr) cur->left = new TreeNode(); // l -> m
        if (cur->right == nullptr) cur->right = new TreeNode(); // m -> r
        if (!cur->isLazy) return;

        cur->left->update(cur->lazy, lx, m);
        cur->right->update(cur->lazy, m, rx);

        cur->lazy = cur->isLazy = 0;
    }

    void update(ll &l, ll &r, int &val, Node &node, ll lx, ll rx) {
        if (lx >= r || rx <= l) return;
        if (lx >= l && rx <= r) return node->update(val, lx, rx);
        propagate(node, lx, rx);

        ll m = (lx + rx) / 2;
        update(l, r, val, node->left, lx, m);
        update(l, r, val, node->right, m, rx);

        node->sum = (node->left->sum + node->right->sum);
        if(node->sum >= mod) node->sum -= mod;
    }

    ll query(ll l, ll r, Node &node, ll lx, ll rx) {
        if (lx >= r || rx <= l) return 0;
        if (lx >= l && rx <= r) return node->sum;
        propagate(node, lx, rx);

        ll m = (lx + rx) / 2;
        ll ans = query(l, r, node->left, lx, m);
        ans += query(l, r, node->right, m, rx);
        if(ans >= mod) ans -= mod;
        return ans;
    }

    void update(ll l, ll r, int val) { update(l, r, val, root, 0, n); }

    ll query(ll l, ll r) { return query(l, r, root, 0, n); }
};