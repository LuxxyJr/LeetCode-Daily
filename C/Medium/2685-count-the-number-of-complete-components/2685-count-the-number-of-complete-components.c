#include <string.h>

static int find_root(int* parent, int x) {
    int r = x;
    while (parent[r] >= 0) r = parent[r];
    while (parent[x] >= 0) {
        int nxt = parent[x];
        parent[x] = r;
        x = nxt;
    }
    return r;
}

int countCompleteComponents(int n, int** edges, int edgesSize, int* edgesColSize) {
    (void)edgesColSize;
    int parent[50];
    int edge_cnt[50];
    memset(parent, -1, (size_t)n * sizeof(int));
    memset(edge_cnt, 0, (size_t)n * sizeof(int));

    for (int i = 0; i < edgesSize; i++) {
        int u = find_root(parent, edges[i][0]);
        int v = find_root(parent, edges[i][1]);
        if (u != v) {
            if (parent[u] > parent[v]) {
                int tmp = u;
                u = v;
                v = tmp;
            }
            parent[u] += parent[v];
            edge_cnt[u] += edge_cnt[v] + 1;
            parent[v] = u;
        } else {
            edge_cnt[u]++;
        }
    }

    int complete = 0;
    for (int i = 0; i < n; i++) {
        if (parent[i] < 0) {
            long long k = -(long long)parent[i];
            if (edge_cnt[i] == (int)(k * (k - 1) / 2)) {
                complete++;
            }
        }
    }
    return complete;
}