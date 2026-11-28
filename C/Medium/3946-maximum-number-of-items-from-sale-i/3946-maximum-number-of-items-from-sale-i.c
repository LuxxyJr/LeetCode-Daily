#include <stdlib.h>

int maximumSaleItems(int** items, int itemsSize, int* itemsColSize, int budget) {
    (void)itemsColSize;
    int min_price = items[0][1];
    for (int i = 1; i < itemsSize; i++) {
        if (items[i][1] < min_price) {
            min_price = items[i][1];
        }
    }

    int* dp = (int*)calloc((size_t)budget + 1, sizeof(int));

    for (int i = 0; i < itemsSize; i++) {
        int fi = items[i][0];
        int pi = items[i][1];
        int gain = 1;
        for (int j = 0; j < itemsSize; j++) {
            if (i != j && items[j][0] % fi == 0) {
                gain++;
            }
        }
        if (pi <= budget) {
            for (int c = budget; c >= pi; c--) {
                int v = dp[c - pi] + gain;
                if (v > dp[c]) {
                    dp[c] = v;
                }
            }
        }
    }

    int ans = 0;
    for (int c = 0; c <= budget; c++) {
        int total = dp[c] + (budget - c) / min_price;
        if (total > ans) {
            ans = total;
        }
    }

    free(dp);
    return ans;
}