#include <stdlib.h>

#define RANGE_MIN (-100000)
#define RANGE_MAX 100000
#define RANGE_SIZE 200001

int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    *returnSize = 0;
    *returnColumnSizes = NULL;
    if (numsSize < 3) return NULL;

    int* cnts = (int*)calloc(RANGE_SIZE, sizeof(int));
    for (int i = 0; i < numsSize; i++) {
        cnts[nums[i] - RANGE_MIN]++;
    }

    int n = 0;
    for (int v = RANGE_MIN; v <= RANGE_MAX; v++) {
        int c = cnts[v - RANGE_MIN];
        if (c > 0) {
            int keep = (v == 0) ? (c < 3 ? c : 3) : (c < 2 ? c : 2);
            while (keep--) {
                nums[n++] = v;
            }
        }
    }
    free(cnts);

    if (n < 3) return NULL;

    int cap = 128;
    int out_cnt = 0;
    int* pool = (int*)malloc((size_t)cap * 3 * sizeof(int));
    int* cols = (int*)malloc((size_t)cap * sizeof(int));

    int last = n - 1;
    for (int i = 0; i < n - 2; i++) {
        int a = nums[i];
        if (a > 0) break;
        if (i > 0 && a == nums[i - 1]) continue;
        if (a + nums[i + 1] + nums[i + 2] > 0) break;
        if (a + nums[last - 1] + nums[last] < 0) continue;

        int lo = i + 1;
        int hi = last;
        int target = -a;

        while (lo < hi) {
            int sum = nums[lo] + nums[hi];
            if (sum < target) {
                lo++;
            } else if (sum > target) {
                hi--;
            } else {
                if (out_cnt == cap) {
                    cap <<= 1;
                    pool = (int*)realloc(pool, (size_t)cap * 3 * sizeof(int));
                    cols = (int*)realloc(cols, (size_t)cap * sizeof(int));
                }
                int* dst = pool + out_cnt * 3;
                dst[0] = a;
                dst[1] = nums[lo];
                dst[2] = nums[hi];
                cols[out_cnt] = 3;
                out_cnt++;

                int v_lo = nums[lo];
                int v_hi = nums[hi];
                while (lo < hi && nums[lo] == v_lo) lo++;
                while (lo < hi && nums[hi] == v_hi) hi--;
            }
        }
    }

    int** res = (int**)malloc((size_t)(out_cnt > 0 ? out_cnt : 1) * sizeof(int*));
    for (int k = 0; k < out_cnt; k++) {
        res[k] = pool + k * 3;
    }

    *returnSize = out_cnt;
    *returnColumnSizes = cols;
    return res;
}