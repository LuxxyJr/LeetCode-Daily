#include <stdlib.h>

char** letterCombinations(char* digits, int* returnSize) {
    static const char* const map[10] = {
        "", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"
    };
    static const int lens[10] = {0, 0, 3, 3, 3, 3, 3, 4, 3, 4};

    int n = 0;
    int total = 1;
    while (digits[n]) {
        total *= lens[digits[n] - '0'];
        n++;
    }

    *returnSize = total;
    char** res = (char**)malloc((size_t)total * sizeof(char*));
    char* pool = (char*)malloc((size_t)total * (size_t)(n + 1));

    for (int idx = 0; idx < total; idx++) {
        char* cur = pool + (size_t)idx * (size_t)(n + 1);
        int rem = idx;
        for (int i = n - 1; i >= 0; i--) {
            int d = digits[i] - '0';
            int k = lens[d];
            cur[i] = map[d][rem % k];
            rem /= k;
        }
        cur[n] = '\0';
        res[idx] = cur;
    }

    return res;
}
