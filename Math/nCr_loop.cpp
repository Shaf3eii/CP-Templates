#define int long long
const int MOD = 1e9 + 7;
 
long long fastPower(long long base, long long power, long long mod) {
    long long res = 1;
    while (power) {
        if (power & 1) {
            res = ((res % mod) * (base % mod)) % mod;
            power -= 1;
        } else {
            base = ((base % mod) * (base % mod)) % mod;
            power >>= 1;
        }
    }
    return res;
}
 
inline int mul(int x, int y) { return (1ll * (x % MOD) * (y % MOD)) % MOD; }
inline int divide(int x, int y) { return mul(x, fastPower(y, MOD - 2, MOD)); }
 
int nCr(int n, int r) {
    if (r < 0 or r > n) return 0;
    r = min(r, n - r);
    int ret = 1, ret2 = 1;
    for (int i = 1; i <= r; ++i) {
        ret = mul(ret, (n - i + 1));
        ret2 = mul(ret2, i);
    }
    return divide(ret, ret2);
}