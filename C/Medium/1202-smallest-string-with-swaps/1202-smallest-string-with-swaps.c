#include <stdint.h>
#include <stdlib.h>
#include <string.h>

char* smallestStringWithSwaps(char* s, int** pairs, int pairsSize, int* pairsColSize) {
    (void)pairsColSize;
    int n = 0;
    while (s[n]) n++;
    if (n <= 1 || pairsSize == 0) return s;

    int parent[100000];
    int comp_id[100000];
    memset(parent, -1, (size_t)n * sizeof(int));

    for (int i = 0; i < pairsSize; i++) {
        int u = pairs[i][0];
        int v = pairs[i][1];
        while (parent[u] >= 0) {
            int p = parent[u];
            if (parent[p] >= 0) parent[u] = parent[p];
            u = p;
        }
        while (parent[v] >= 0) {
            int p = parent[v];
            if (parent[p] >= 0) parent[v] = parent[p];
            v = p;
        }
        if (u != v) {
            if (parent[u] > parent[v]) {
                int tmp = u;
                u = v;
                v = tmp;
            }
            parent[u] += parent[v];
            parent[v] = u;
        }
    }

    int num_comps = 0;
    for (int i = 0; i < n; i++) {
        if (parent[i] <= -2) {
            comp_id[i] = num_comps++;
        }
    }
    if (num_comps == 0) return s;

    int* freq = (int*)calloc((size_t)num_comps * 26, sizeof(int));
    uint32_t* mask = (uint32_t*)calloc((size_t)num_comps, sizeof(uint32_t));

    for (int i = 0; i < n; i++) {
        int p = parent[i];
        if (p == -1) continue;
        int root = i;
        if (p >= 0) {
            root = p;
            while (parent[root] >= 0) {
                root = parent[root];
            }
            parent[i] = root;
        }
        int cid = comp_id[root];
        int c = s[i] - 'a';
        freq[cid * 26 + c]++;
        mask[cid] |= (1u << c);
    }

    for (int i = 0; i < n; i++) {
        int p = parent[i];
        if (p == -1) continue;
        int root = (p <= -2) ? i : p;
        int cid = comp_id[root];
        uint32_t m = mask[cid];
        int c = __builtin_ctz(m);
        if (--freq[cid * 26 + c] == 0) {
            mask[cid] = m ^ (1u << c);
        }
        s[i] = (char)('a' + c);
    }

    free(mask);
    free(freq);
    return s;
}