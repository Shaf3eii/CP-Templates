#define ll  long long

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
#define getrand(l, r) uniform_int_distribution<long long>(l, r)(rng)

const int c = 2, N = 2e5 + 20;
typedef array<int, c> H;

struct Hash {
    int mod[c], base[c];
    vector<H> pw, inv, pref;

    Hash(): pw(N), inv(N), pref(N) { pre(); }

    void gen(int k) {
        auto check = [](int x) {
            for (int i = 2; i * i <= x; ++i)
                if (!(x % i)) return false;
            return true;
        };
        mod[k] = getrand(1e8, 2e9);
        base[k] = getrand(30, 120);
        while (!check(mod[k]))--mod[k];
    }

    void pre() {
        for (int k = 0; k < c; ++k) {
            gen(k);
            pw[0][k] = inv[0][k] = pref[0][k] = 1;
            int invB = power(base[k], mod[k] - 2, k);
            for (int i = 1; i < N; ++i) {
                pw[i][k] = mul(pw[i - 1][k], base[k], k); // B^i
                inv[i][k] = mul(inv[i - 1][k], invB, k);  // B^-i (Modular inverse)
                pref[i][k] = add(pref[i - 1][k], pw[i][k], k); // Sum of B^0 + B^1 + ... + B^i
            }
        }
    }

    // Gets the hash of a string consisting of a single character (x) repeated (len) times in O(1) time.
    H get(int x, int len) {
        H res;
        for (int k = 0; k < c; ++k)
            res[k] = mul(x + 1, pref[len - 1][k], k);
        return res;
    }

    // Builds the Prefix Hash array for the string (s) to answer any Substring Hash queries later.
    vector<H> build(string &s) {
        int n = s.size();
        vector<H> hash(n);
        for (int k = 0; k < c; ++k) {
            // Note: If the string consists of letters instead of digits, change '0' to 'a'.
            hash[0][k] = mul(s[0] - '0' + 1, pw[0][k], k);
            for (int i = 1; i < n; ++i)
                hash[i][k] = add(hash[i - 1][k], mul(s[i] - '0' + 1, pw[i][k], k), k);
        }
        return hash;
    }

    // Core Function: Gets the hash of any substring from index l to r (inclusive) in O(1) time.
    H getHash(int l, int r, vector<H> &hash) {
        if(l > r) return H{0, 0};
        H res;
        for (int k = 0; k < c; ++k) {
            res[k] = hash[r][k];
            if (l) {
                res[k] = add(res[k], -hash[l - 1][k], k); // Subtract the part before index l.
                res[k] = mul(res[k], inv[l][k], k); // Divide by B^l (by multiplying with the modular inverse).
            }
        }
        return res;
    }

    // Concatenates the hash of string (r) to string (l) of length (lSize) to get their combined hash.
    void concat(H &l, H r, int lSize) {
        for (int k = 0; k < c; ++k)
            // Shift string r by the length of string l and add them.
            l[k] = add(l[k], mul(r[k], pw[lSize][k], k), k);
    }

    int add(int a, int b, int &k) {
        ll ans = (ll) a + b;
        if (ans >= mod[k]) ans -= mod[k];
        if (ans < 0) ans += mod[k];
        return ans;
    }

    int mul(int a, int b, int &k) { return (1ll * a * b) % mod[k]; }

    int power(int a, int b, int &k) {
        int res = 1;
        while (b) {
            if (b & 1) res = mul(res, a, k);
            a = mul(a, a, k), b >>= 1;
        }
        return res;
    }
} h;