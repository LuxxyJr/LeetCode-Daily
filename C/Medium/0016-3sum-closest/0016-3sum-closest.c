#include <stdlib.h>

int threeSumClosest(int* nums, int numsSize, int target) {
    int cnt[2001] = {0};
    for (int i = 0; i < numsSize; i++) {
        cnt[nums[i] + 1000]++;
    }

    int a[500];
    int n = 0;
    for (int v = 0; v <= 2000; v++) {
        int c = cnt[v];
        int val = v - 1000;
        while (c-- > 0) {
            a[n++] = val;
        }
    }

    int best = a[0] + a[1] + a[2];
    int best_diff = best > target ? best - target : target - best;

    for (int i = 0; i < n - 2; i++) {
        int x = a[i];
        if (i > 0 && x == a[i - 1]) continue;

        int min_sum = x + a[i + 1] + a[i + 2];
        if (min_sum >= target) {
            int d = min_sum - target;
            if (d < best_diff) {
                best_diff = d;
                best = min_sum;
            }
            break;
        }

        int max_sum = x + a[n - 2] + a[n - 1];
        if (max_sum <= target) {
            int d = target - max_sum;
            if (d < best_diff) {
                best_diff = d;
                best = max_sum;
            }
            continue;
        }

        int lo = i + 1;
        int hi = n - 1;
        while (lo < hi) {
            int sum = x + a[lo] + a[hi];
            if (sum == target) {
                return target;
            }
            if (sum < target) {
                int d = target - sum;
                if (d < best_diff) {
                    best_diff = d;
                    best = sum;
                }
                lo++;
            } else {
                int d = sum - target;
                if (d < best_diff) {
                    best_diff = d;
                    best = sum;
                }
                hi--;
            }
        }
    }

    return best;
}