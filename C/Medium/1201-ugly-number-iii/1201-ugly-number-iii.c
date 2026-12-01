static long long gcd_ll(long long x, long long y) {
    while (y) {
        long long t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static long long lcm_ll(long long x, long long y) {
    return (x / gcd_ll(x, y)) * y;
}

int nthUglyNumber(int n, int a, int b, int c) {
    long long la = a, lb = b, lc = c;
    long long ab = lcm_ll(la, lb);
    long long bc = lcm_ll(lb, lc);
    long long ac = lcm_ll(la, lc);
    long long abc = lcm_ll(ab, lc);

    long long lo = 1, hi = 2000000000LL;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        long long cnt = mid / la + mid / lb + mid / lc
                      - mid / ab - mid / bc - mid / ac
                      + mid / abc;
        if (cnt < n) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return (int)lo;
}