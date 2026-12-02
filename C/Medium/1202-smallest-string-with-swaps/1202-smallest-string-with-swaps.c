#include <stdlib.h>
#include <string.h>

static int dsu_find(int* parent, int x) {
    int r = x;
    while (parent[r] != r) {
        r = parent[r];
    }
    while (parent[x] != r) {
        int nxt = parent[x];
        parent[x] = r;
        x = nxt;
    }
    return r;
}

char* smallestStringWithSwaps(char* s, int** pairs, int pairsSize, int* pairsColSize) {
    (void)pairsColSize;
    int n = (int)strlen(s);
    if (n <= 1 || pairsSize == 0) {
        char* out = (char*)malloc((size_t)n + 1);
        memcpy(out, s, (size_t)n + 1);
        return out;
    }

    int* parent = (int*)malloc((size_t)n * sizeof(int));
    int* sz = (int*)malloc((size_t)n * sizeof(int));
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        sz[i] = 1;
    }

    for (int i = 0; i < pairsSize; i++) {
        int a = dsu_find(parent, pairs[i][0]);
        int b = dsu_find(parent, pairs[i][1]);
        if (a != b) {
            if (sz[a] < sz[b]) {
                int tmp = a;
                a = b;
                b = tmp;
            }
            parent[b] = a;
            sz[a] += sz[b];
        }
    }

    int* freq = (int*)calloc((size_t)n * 26, sizeof(int));
    for (int i = 0; i < n; i++) {
        int root = dsu_find(parent, i);
        freq[root * 26 + (s[i] - 'a')]++;
    }

    char* ans = (char*)malloc((size_t)n + 1);
    for (int i = 0; i < n; i++) {
        int root = dsu_find(parent, i);
        int* f = freq + root * 26;
        for (int c = 0; c < 26; c++) {
            if (f[c] > 0) {
                f[c]--;
                ans[i] = (char)('a' + c);
                break;
            }
        }
    }
    ans[n] = '\0';

    free(freq);
    free(sz);
    free(parent);
    return ans;
}