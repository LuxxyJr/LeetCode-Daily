#include <stdlib.h>

int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    *returnSize = 0;
    *returnColumnSizes = NULL;
    if (numsSize < 3) return NULL;

    int min_v = nums[0];
    int max_v = nums[0];
    for (int i = 1; i < numsSize; i++) {
        int v = nums[i];
        if (v < min_v) min_v = v;
        if (v > max_v) max_v = v;
    }

    if (min_v > 0 || max_v < 0) return NULL;

    int span = max_v - min_v + 1;
    int* cnts = (int*)calloc((size_t)span, sizeof(int));
    for (int i = 0; i < numsSize; i++) {
        cnts[nums[i] - min_v]++;
    }

    int n = 0;
    for (int v = min_v; v <= max_v; v++) {
        int c = cnts[v - min_v];
        if (c > 0) {
            int keep = (v == 0) ? (c < 3 ? c : 3) : (c < 2 ? c : 2);
            while (keep--) {
                nums[n++] = v;
            }
        }
    }
    free(cnts);

    if (n < 3) return NULL;

    int cap = 2048;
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