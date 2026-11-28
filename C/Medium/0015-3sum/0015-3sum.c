#include <stdlib.h>

static int cmp_i32(const void* a, const void* b) {
    int va = *(const int*)a;
    int vb = *(const int*)b;
    return (va > vb) - (va < vb);
}

int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    *returnSize = 0;
    *returnColumnSizes = NULL;
    if (numsSize < 3) return NULL;

    qsort(nums, (size_t)numsSize, sizeof(int), cmp_i32);

    int cap = 256;
    int cnt = 0;
    int** res = (int**)malloc((size_t)cap * sizeof(int*));
    int* cols = (int*)malloc((size_t)cap * sizeof(int));

    int last = numsSize - 1;
    for (int i = 0; i < numsSize - 2; i++) {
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
                if (cnt == cap) {
                    cap <<= 1;
                    res = (int**)realloc(res, (size_t)cap * sizeof(int*));
                    cols = (int*)realloc(cols, (size_t)cap * sizeof(int));
                }
                int* trip = (int*)malloc(3 * sizeof(int));
                trip[0] = a;
                trip[1] = nums[lo];
                trip[2] = nums[hi];
                res[cnt] = trip;
                cols[cnt] = 3;
                cnt++;

                int v_lo = nums[lo];
                int v_hi = nums[hi];
                while (lo < hi && nums[lo] == v_lo) lo++;
                while (lo < hi && nums[hi] == v_hi) hi--;
            }
        }
    }

    *returnSize = cnt;
    *returnColumnSizes = cols;
    return res;
}