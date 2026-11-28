#include <stdlib.h>

typedef struct {
    int price, cnt;
} Node;

int cmp(const void *a, const void *b) {
    const Node *x = a, *y = b;
    return (x->price > y->price) - (x->price < y->price);
}

int maximumSaleItems(int** items, int itemsSize, int* itemsColSize, int budget) {
    int n = itemsSize;
    int *freq = calloc(n + 1, sizeof(int));
    int *div = calloc(n + 1, sizeof(int));
    Node *a = malloc(n * sizeof(Node));

    int minPrice = 1000000000;

    for (int i = 0; i < n; i++) {
        freq[items[i][0]]++;
        if (items[i][1] < minPrice)
            minPrice = items[i][1];
    }

    for (int i = 1; i <= n; i++)
        for (int j = i; j <= n; j += i)
            div[i] += freq[j];

    for (int i = 0; i < n; i++) {
        a[i].price = items[i][1];
        a[i].cnt = div[items[i][0]] - 1;
    }

    qsort(a, n, sizeof(Node), cmp);

    long long rem = budget, bonus = 0;

    for (int i = 0; i < n; i++) {
        long long p = a[i].price;

        if (p >= 2LL * minPrice || rem < p)
            break;

        long long take = a[i].cnt;
        if (take > rem / p)
            take = rem / p;

        bonus += take;
        rem -= take * p;
    }

    long long ans = 2 * bonus + rem / minPrice;

    free(freq);
    free(div);
    free(a);

    return (int)ans;
}