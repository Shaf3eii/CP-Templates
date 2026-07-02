struct Node {
    Node *left{}, *right{};
    int sum{};
    int lazy{}; // The permanent lazy tag

    Node() {}
    Node(int val) : sum(val), lazy(0) {}

    // Helper to easily clone an existing node
    Node(Node* other) {
        if (other) {
            left = other->left;
            right = other->right;
            sum = other->sum;
            lazy = other->lazy;
        }
    }

    Node(Node *l, Node *r) {
        left = l;
        right = r;
        sum = 0;
        lazy = 0;
        if (left) sum += left->sum;
        if (right) sum += right->sum;
    }
};

struct PST {
    int n;
    vector<Node*> roots;

    PST(int n, int m) : n(n), roots(m) { }

    Node* build(int l, int r, vector<int>& a) {
        if (l == r) return new Node(a[l]);
        int mid = (l + r) / 2;
        Node* left = build(l, mid, a);
        Node* right = build(mid + 1, r, a);
        return new Node(left, right);
    }

    Node merge(Node l, Node r) {
        Node ret;
        ret.sum = l.sum + r.sum;
        return ret;
    }

    // Range update: add 'val' to [ql, qr]
    Node* update(Node* node, int l, int r, int ql, int qr, int val) {
        // Clone the previous version's node
        Node* curr = new Node(node);

        // 1. Immediately add the overlap to the sum
        int overlap = max(0LL, min(r, qr) - max(l, ql) + 1);
        curr->sum += val * overlap;

        // 2. If completely inside the query range, apply permanent tag and STOP
        if (ql <= l && r <= qr) {
            curr->lazy += val;
            return curr;
        }

        // 3. Otherwise, recurse to children
        int mid = (l + r) / 2;
        if (ql <= mid) curr->left = update(curr->left, l, mid, ql, qr, val);
        if (qr > mid)  curr->right = update(curr->right, mid + 1, r, ql, qr, val);

        return curr;
    }

    Node* update(int v, int ql, int qr, int val) { return update(roots[v], 0, n - 1, ql, qr, val); }

    Node query(Node* node, int l, int r, int ql, int qr, int add) {
        if (!node || l > qr || r < ql) return {};

        // If fully inside, return the sum PLUS the accumulated lazy tags over this length
        if (l >= ql && r <= qr) { return node->sum + add * (r - l + 1); }

        int mid = (l + r) / 2;
        int next_add = add + node->lazy; // Carry this node's lazy tag deeper

        return merge(query(node->left, l, mid, ql, qr, next_add),
               query(node->right, mid + 1, r, ql, qr, next_add));
    }

    int query(int v, int l, int r) {
        return query(roots[v], 0, n - 1, l, r, 0).sum;
    }
};