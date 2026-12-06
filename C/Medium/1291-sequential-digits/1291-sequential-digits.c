#include <stdlib.h>

int* sequentialDigits(int low, int high, int* returnSize) {
    int buf[40];
    int cnt = 0;

    for (int len = 2; len <= 9; len++) {
        int max_start = 10 - len;
        for (int start = 1; start <= max_start; start++) {
            int num = start;
            int digit = start + 1;
            for (int k = 1; k < len; k++) {
                num = num * 10 + digit;
                digit++;
            }
            if (num >= low && num <= high) {
                buf[cnt++] = num;
            }
        }
    }

    *returnSize = cnt;
    if (cnt == 0) return NULL;

    int* ans = (int*)malloc((size_t)cnt * sizeof(int));
    for (int i = 0; i < cnt; i++) {
        ans[i] = buf[i];
    }
    return ans;
}