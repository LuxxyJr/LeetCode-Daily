#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static void radix_sort_u32(uint32_t* src, uint32_t* tmp, int n) {
    uint32_t* a = src;
    uint32_t* b = tmp;

    for (int shift = 0; shift < 32; shift += 8) {
        size_t cnt[256] = {0};
        for (int i = 0; i < n; i++) {
            cnt[(a[i] >> shift) & 0xFFU]++;
        }
        size_t off[256];
        size_t sum = 0;
        for (int k = 0; k < 256; k++) {
            off[k] = sum;
            sum += cnt[k];
        }
        for (int i = 0; i < n; i++) {
            uint32_t v = a[i];
            unsigned bucket = (unsigned)((v >> shift) & 0xFFU);
            b[off[bucket]++] = v;
        }
        uint32_t* swp = a;
        a = b;
        b = swp;
    }
}

static inline int lower_bound_u32(const uint32_t* arr, int len, uint32_t target) {
    int lo = 0, hi = len;
    while (lo < hi) {
        int mid = lo + ((hi - lo) >> 1);
        if (arr[mid] < target) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo;
}

int* arrayRankTransform(int* arr, int arrSize, int* returnSize) {
    *returnSize = arrSize;
    if (arrSize <= 0) {
        return NULL;
    }

    uint32_t* keys = (uint32_t*)malloc((size_t)arrSize * sizeof(uint32_t));
    uint32_t* buf = (uint32_t*)malloc((size_t)arrSize * sizeof(uint32_t));
    int* ans = (int*)malloc((size_t)arrSize * sizeof(int));

    for (int i = 0; i < arrSize; i++) {
        keys[i] = ((uint32_t)arr[i]) ^ 0x80000000U;
    }

    radix_sort_u32(keys, buf, arrSize);

    int uniq_cnt = 0;
    for (int i = 0; i < arrSize; i++) {
        if (i == 0 || keys[i] != keys[i - 1]) {
            buf[uniq_cnt++] = keys[i];
        }
    }

    for (int i = 0; i < arrSize; i++) {
        uint32_t k = ((uint32_t)arr[i]) ^ 0x80000000U;
        ans[i] = lower_bound_u32(buf, uniq_cnt, k) + 1;
    }

    free(buf);
    free(keys);
    return ans;
}