template<class T>
struct Sagara {
    int n;
    vector<T> tree;
    const T eye = 0;
    T f(T a, T b) { return max(a, b); }
    Sagara(int _n = 0) {
        n = 1;
        while (n < _n) n <<= 1;
        tree.assign(2 * n, eye);
    }
    T query(int l, int r) {
        l += n, r += n;
        T ans = eye;
        while (l <= r) {
            if (l & 1) ans = f(ans, tree[l++]);
            if (r % 2 == 0) ans = f(ans, tree[r--]);
            l /= 2, r /= 2;
        }
        return ans;
    }
    void update(int k, T x) {
        k += n;
        tree[k] = x;
        for (k /= 2; k >= 1; k /= 2) tree[k] = f(tree[2 * k], tree[2 * k + 1]);
    }
};
