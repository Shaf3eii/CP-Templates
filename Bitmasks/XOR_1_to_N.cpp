// O(1) computation of 1 ^ 2 ^ ... ^ n
long long f(long long n) {
    if (n < 0) return 0;
    long long rem = n % 4;
    if (rem == 0) return n;
    if (rem == 1) return 1;
    if (rem == 2) return n + 1;
    return 0;
}