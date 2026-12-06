#include <stdlib.h>

static int cmp_int(const void* a, const void* b) {
    int x = *(const int*)a;
    int y = *(const int*)b;
    return (x > y) - (x < y);
}

int** fourSum(int* nums, int numsSize, int target, int* returnSize, int** returnColumnSizes) {
    *returnSize = 0;
    *returnColumnSizes = NULL;
    if (numsSize < 4) return NULL;

    qsort(nums, (size_t)numsSize, sizeof(int), cmp_int);

    int cap = 256;
    int cnt = 0;
    int* pool = (int*)malloc((size_t)cap * 4 * sizeof(int));
    int** res = (int**)malloc((size_t)cap * sizeof(int*));
    int* cols = (int*)malloc((size_t)cap * sizeof(int));

    long long t = (long long)target;
    int n = numsSize;

    for (int i = 0; i < n - 3; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) continue;

        long long min1 = (long long)nums[i] + nums[i + 1] + nums[i + 2] + nums[i + 3];
        if (min1 > t) break;

        long long max1 = (long long)nums[i] + nums[n - 3] + nums[n - 2] + nums[n - 1];
        if (max1 < t) continue;

        for (int j = i + 1; j < n - 2; j++) {
            if (j > i + 1 && nums[j] == nums[j - 1]) continue;

            long long base2 = (long long)nums[i] + nums[j];
            long long min2 = base2 + nums[j + 1] + nums[j + 2];
            if (min2 > t) break;

            long long max2 = base2 + nums[n - 2] + nums[n - 1];
            if (max2 < t) continue;

            int lo = j + 1;
            int hi = n - 1;
            while (lo < hi) {
                long long sum = base2 + (long long)nums[lo] + nums[hi];
                if (sum == t) {
                    if (cnt == cap) {
                        cap <<= 1;
                        int* np = (int*)realloc(pool, (size_t)cap * 4 * sizeof(int));
                        int** nr = (int**)realloc(res, (size_t)cap * sizeof(int*));
                        int* nc = (int*)realloc(cols, (size_t)cap * sizeof(int));
                        pool = np;
                        res = nr;
                        cols = nc;
                        for (int k = 0; k < cnt; k++) {
                            res[k] = pool + (size_t)k * 4;
                        }
                    }
                    int* dst = pool + (size_t)cnt * 4;
                    dst[0] = nums[i];
                    dst[1] = nums[j];
                    dst[2] = nums[lo];
                    dst[3] = nums[hi];
                    res[cnt] = dst;
                    cols[cnt] = 4;
                    cnt++;

                    int lv = nums[lo];
                    int hv = nums[hi];
                    while (lo < hi && nums[lo] == lv) lo++;
                    while (lo < hi && nums[hi] == hv) hi--;
                } else if (sum < t) {
                    lo++;
                } else {
                    hi--;
                }
            }
        }
    }

    if (cnt == 0) {
        free(cols);
        free(res);
        free(pool);
        return NULL;
    }

    *returnSize = cnt;
    *returnColumnSizes = cols;
    return res;
}