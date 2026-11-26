#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

static int cmp(const void *a, const void *b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int findMaxPathScore(int** edges, int m, int* edgesColSize, bool* online, int n, long long k) {
    int *head = malloc(n * sizeof(int));
    int *rhead = malloc(n * sizeof(int));
    int *to = malloc(m * sizeof(int));
    int *wt = malloc(m * sizeof(int));
    int *next = malloc(m * sizeof(int));
    int *rto = malloc(m * sizeof(int));
    int *rnext = malloc(m * sizeof(int));
    int *indeg = calloc(n, sizeof(int));
    int *q = malloc(n * sizeof(int));
    int *topo = malloc(n * sizeof(int));
    int *vals = malloc(m * sizeof(int));
    unsigned char *a = calloc(n, 1), *b = calloc(n, 1);

    for (int i = 0; i < n; i++) head[i] = rhead[i] = -1;

    for (int i = 0; i < m; i++) {
        int u = edges[i][0], v = edges[i][1], w = edges[i][2];
        to[i] = v;
        wt[i] = w;
        next[i] = head[u];
        head[u] = i;
        rto[i] = u;
        rnext[i] = rhead[v];
        rhead[v] = i;
        vals[i] = w;
    }

    int f = 0, r = 0;
    q[r++] = 0;
    a[0] = 1;

    while (f < r) {
        int u = q[f++];
        for (int e = head[u]; e != -1; e = next[e]) {
            int v = to[e];
            if (online[v] && !a[v]) a[v] = 1, q[r++] = v;
        }
    }

    f = r = 0;
    q[r++] = n - 1;
    b[n - 1] = 1;

    while (f < r) {
        int v = q[f++];
        for (int e = rhead[v]; e != -1; e = rnext[e]) {
            int u = rto[e];
            if (online[u] && !b[u]) b[u] = 1, q[r++] = u;
        }
    }

    if (!a[n - 1]) {
        free(head); free(rhead); free(to); free(wt); free(next);
        free(rto); free(rnext); free(indeg); free(q); free(topo);
        free(vals); free(a); free(b);
        return -1;
    }

    int cnt = 0;
    for (int i = 0; i < m; i++)
        if (a[edges[i][0]] && b[edges[i][1]] && online[edges[i][0]] && online[edges[i][1]])
            vals[cnt++] = wt[i];

    qsort(vals, cnt, sizeof(int), cmp);

    int uniq = 0;
    for (int i = 0; i < cnt; i++)
        if (!uniq || vals[i] != vals[uniq - 1])
            vals[uniq++] = vals[i];

    for (int i = 0; i < n; i++)
        if (a[i] && b[i] && online[i])
            for (int e = head[i]; e != -1; e = next[e])
                if (a[to[e]] && b[to[e]] && online[to[e]])
                    indeg[to[e]]++;

    f = r = 0;
    for (int i = 0; i < n; i++)
        if (a[i] && b[i] && online[i] && !indeg[i])
            q[r++] = i;

    int t = 0;
    while (f < r) {
        int u = q[f++];
        topo[t++] = u;
        for (int e = head[u]; e != -1; e = next[e]) {
            int v = to[e];
            if (a[v] && b[v] && online[v] && --indeg[v] == 0)
                q[r++] = v;
        }
    }

    long long *dist = malloc(n * sizeof(long long));
    int lo = 0, hi = uniq - 1, ans = -1;

    while (lo <= hi) {
        int mid = lo + ((hi - lo) >> 1), threshold = vals[mid];

        for (int i = 0; i < n; i++) dist[i] = LLONG_MAX;
        dist[0] = 0;

        for (int i = 0; i < t; i++) {
            int u = topo[i];
            if (dist[u] == LLONG_MAX || dist[u] > k) continue;
            if (u == n - 1) break;

            for (int e = head[u]; e != -1; e = next[e]) {
                int v = to[e], w = wt[e];
                if (!b[v] || w < threshold) continue;
                long long nd = dist[u] + w;
                if (nd < dist[v]) dist[v] = nd;
            }
        }

        if (dist[n - 1] <= k) {
            ans = threshold;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }

    free(head); free(rhead); free(to); free(wt); free(next);
    free(rto); free(rnext); free(indeg); free(q); free(topo);
    free(vals); free(a); free(b); free(dist);

    return ans;
}