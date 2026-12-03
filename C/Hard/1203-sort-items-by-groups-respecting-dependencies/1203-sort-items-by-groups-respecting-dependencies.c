#include <stdlib.h>

int* sortItems(int n, int m, int* group, int groupSize, int** beforeItems, int beforeItemsSize, int* beforeItemsColSize, int* returnSize) {
    (void)groupSize;
    (void)beforeItemsSize;
    *returnSize = 0;

    int* gid = (int*)malloc((size_t)n * sizeof(int));
    int num_groups = m;
    for (int i = 0; i < n; i++) {
        if (group[i] == -1) {
            gid[i] = num_groups++;
        } else {
            gid[i] = group[i];
        }
    }

    int total_edges = 0;
    for (int i = 0; i < n; i++) {
        total_edges += beforeItemsColSize[i];
    }

    int edge_cap = total_edges > 0 ? total_edges : 1;

    int* item_head = (int*)malloc((size_t)n * sizeof(int));
    int* item_indeg = (int*)calloc((size_t)n, sizeof(int));
    for (int i = 0; i < n; i++) item_head[i] = -1;

    int* item_to = (int*)malloc((size_t)edge_cap * sizeof(int));
    int* item_nxt = (int*)malloc((size_t)edge_cap * sizeof(int));
    int i_edge_cnt = 0;

    int* grp_head = (int*)malloc((size_t)num_groups * sizeof(int));
    int* grp_indeg = (int*)calloc((size_t)num_groups, sizeof(int));
    for (int i = 0; i < num_groups; i++) grp_head[i] = -1;

    int* grp_to = (int*)malloc((size_t)edge_cap * sizeof(int));
    int* grp_nxt = (int*)malloc((size_t)edge_cap * sizeof(int));
    int g_edge_cnt = 0;

    for (int v = 0; v < n; v++) {
        int gv = gid[v];
        int k = beforeItemsColSize[v];
        int* deps = beforeItems[v];
        for (int idx = 0; idx < k; idx++) {
            int u = deps[idx];
            item_to[i_edge_cnt] = v;
            item_nxt[i_edge_cnt] = item_head[u];
            item_head[u] = i_edge_cnt++;
            item_indeg[v]++;

            int gu = gid[u];
            if (gu != gv) {
                grp_to[g_edge_cnt] = gv;
                grp_nxt[g_edge_cnt] = grp_head[gu];
                grp_head[gu] = g_edge_cnt++;
                grp_indeg[gv]++;
            }
        }
    }

    int* grp_order = (int*)malloc((size_t)num_groups * sizeof(int));
    int g_front = 0, g_back = 0;
    for (int g = 0; g < num_groups; g++) {
        if (grp_indeg[g] == 0) {
            grp_order[g_back++] = g;
        }
    }
    while (g_front < g_back) {
        int u = grp_order[g_front++];
        for (int e = grp_head[u]; e != -1; e = grp_nxt[e]) {
            int v = grp_to[e];
            if (--grp_indeg[v] == 0) {
                grp_order[g_back++] = v;
            }
        }
    }

    int* ans = NULL;
    if (g_back == num_groups) {
        int* item_order = (int*)malloc((size_t)n * sizeof(int));
        int i_front = 0, i_back = 0;
        for (int i = 0; i < n; i++) {
            if (item_indeg[i] == 0) {
                item_order[i_back++] = i;
            }
        }
        while (i_front < i_back) {
            int u = item_order[i_front++];
            for (int e = item_head[u]; e != -1; e = item_nxt[e]) {
                int v = item_to[e];
                if (--item_indeg[v] == 0) {
                    item_order[i_back++] = v;
                }
            }
        }

        if (i_back == n) {
            int* bucket_cnt = (int*)calloc((size_t)num_groups, sizeof(int));
            for (int i = 0; i < n; i++) {
                bucket_cnt[gid[i]]++;
            }

            int* bucket_off = (int*)malloc((size_t)num_groups * sizeof(int));
            int* bucket_cur = (int*)malloc((size_t)num_groups * sizeof(int));
            int running = 0;
            for (int g = 0; g < num_groups; g++) {
                bucket_off[g] = running;
                bucket_cur[g] = running;
                running += bucket_cnt[g];
            }

            int* grouped_items = (int*)malloc((size_t)n * sizeof(int));
            for (int i = 0; i < n; i++) {
                int it = item_order[i];
                int g = gid[it];
                grouped_items[bucket_cur[g]++] = it;
            }

            ans = (int*)malloc((size_t)n * sizeof(int));
            int out_idx = 0;
            for (int i = 0; i < num_groups; i++) {
                int g = grp_order[i];
                int start = bucket_off[g];
                int end = start + bucket_cnt[g];
                for (int p = start; p < end; p++) {
                    ans[out_idx++] = grouped_items[p];
                }
            }
            *returnSize = n;

            free(grouped_items);
            free(bucket_cur);
            free(bucket_off);
            free(bucket_cnt);
        }

        free(item_order);
    }

    free(grp_order);
    free(grp_nxt);
    free(grp_to);
    free(grp_indeg);
    free(grp_head);
    free(item_nxt);
    free(item_to);
    free(item_indeg);
    free(item_head);
    free(gid);

    return ans;
}