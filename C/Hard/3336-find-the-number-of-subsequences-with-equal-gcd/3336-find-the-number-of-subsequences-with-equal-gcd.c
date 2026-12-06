#include <stdlib.h>

#define MOD 1000000007LL

static int gcd_int(int a, int b) {
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int subsequencePairCount(int* nums, int numsSize) {
    int max_v = 0;
    for (int i = 0; i < numsSize; i++) {
        if (nums[i] > max_v) max_v = nums[i];
    }

    long long* p2 = (long long*)malloc((size_t)(numsSize + 1) * sizeof(long long));
    long long* p3 = (long long*)malloc((size_t)(numsSize + 1) * sizeof(long long));
    p2[0] = 1;
    p3[0] = 1;
    for (int i = 1; i <= numsSize; i++) {
        p2[i] = (p2[i - 1] * 2) % MOD;
        p3[i] = (p3[i - 1] * 3) % MOD;
    }

    int* cnt_mult = (int*)calloc((size_t)(max_v + 1), sizeof(int));
    for (int i = 0; i < numsSize; i++) {
        int x = nums[i];
        for (int d = 1; d * d <= x; d++) {
            if (x % d == 0) {
                cnt_mult[d]++;
                if (d * d != x) {
                    cnt_mult[x / d]++;
                }
            }
        }
    }

    int stride = max_v + 1;
    long long* f = (long long*)calloc((size_t)stride * stride, sizeof(long long));

    for (int d1 = 1; d1 <= max_v; d1++) {
        int c1 = cnt_mult[d1];
        if (c1 == 0) continue;
        for (int d2 = d1; d2 <= max_v; d2++) {
            int c2 = cnt_mult[d2];
            if (c2 == 0) continue;

            int g = gcd_int(d1, d2);
            long long lcm_val = ((long long)d1 / g) * d2;
            int c12 = (lcm_val <= max_v) ? cnt_mult[(int)lcm_val] : 0;

            long long ways = (p3[c12] * p2[c1 + c2 - 2 * c12]) % MOD;
            long long val = (ways - p2[c1] - p2[c2] + 1) % MOD;
            if (val < 0) val += MOD;

            f[d1 * stride + d2] = val;
            if (d1 != d2) {
                f[d2 * stride + d1] = val;
            }
        }
    }

    long long* exact = (long long*)calloc((size_t)stride * stride, sizeof(long long));
    for (int g1 = max_v; g1 >= 1; g1--) {
        for (int g2 = max_v; g2 >= 1; g2--) {
            long long cur = f[g1 * stride + g2];
            for (int m1 = g1; m1 <= max_v; m1 += g1) {
                for (int m2 = g2; m2 <= max_v; m2 += g2) {
                    if (m1 == g1 && m2 == g2) continue;
                    cur -= exact[m1 * stride + m2];
                    if (cur < 0) cur += MOD;
                }
            }
            exact[g1 * stride + g2] = cur % MOD;
        }
    }

    long long ans = 0;
    for (int g = 1; g <= max_v; g++) {
        ans = (ans + exact[g * stride + g]) % MOD;
    }

    free(exact);
    free(f);
    free(cnt_mult);
    free(p3);
    free(p2);
    return (int)ans;
}