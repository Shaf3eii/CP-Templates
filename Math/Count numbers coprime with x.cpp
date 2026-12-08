int N = 1e6 + 5;
vector<int> spf(N);
void init() {
    for (int i = 2 ; i < N ; i++) spf[i] = i ;
    for (int i = 2 ; i < N ; i++) {
        if (spf[i] == i) {
            for (int j = i ; j < N ; j+=i) {
                spf[j] = min(spf[i], spf[j]);
            }
        }
    }
}
void factorial(int x) {
	int y = x;
    while (x > 1) {
        int p = spf[x] ;
        int c = 0 ;
        while (x % p == 0) x /= p , c++ ;
        fact[y].emplace_back(p);
    }
}

// add(x, +1);   // Add x
// add(x, -1);   // Remove x
// calc(x);      // Count inserted numbers coprime with x
void add(int u ,int delta) {
    auto &primes = fact[u];
    int mask = 1ll << primes.size();
    for (int i = 1 ; i < mask ; i++) {
        int cur = 1 ;
        for (int j = 0  ; j < primes.size() ; j++){
            if (i >> j & 1) cur *= primes[j];
        }
        cnt[cur] += delta;
    }
}
int calc(int idx) {
    int g = 0 ;
    auto &primes = fact[idx];
 
    int mask = 1ll << primes.size() ;
    for (int i = 1 ; i < mask ; i++) {
        int cur = 1 ;
        for (int j = 0 ; j < primes.size() ; j++) {
            if (i >> j & 1) cur *= primes[j];
        }
        if (__builtin_popcount(i)&1) g += cnt[cur];
        else g -= cnt[cur];
    }
    return g;
}