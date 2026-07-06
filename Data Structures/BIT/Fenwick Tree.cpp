
struct BIT {
    vector<int> bit;
    int n;
    
    BIT(int n = 0) {
        this->n = n;
        bit = vector<int> (n + 1, 0);      
    }
 
    void add(int idx, int val) {
        for (; idx <= n; idx += (idx & (-idx))) bit[idx] += val;
    }
 
    int sum(int idx) {
        int ret = 0;
        for (; idx >= 1; idx -= (idx & (-idx))) ret += bit[idx];
        return ret;
    }
 
    int query(int l, int r) { return sum(r) - sum(l - 1); }
 
    int query(int k) {
        int idx = 0;
        for (int b = 20; b >= 0; --b) { // get the k-th smallest element upto 1e6
            int nxt = idx + (1ll << b);
            if (nxt <= n and bit[nxt] < k) {
                idx = nxt;
                k -= bit[nxt];
            }
        }
        return idx + 1; 
    }
};