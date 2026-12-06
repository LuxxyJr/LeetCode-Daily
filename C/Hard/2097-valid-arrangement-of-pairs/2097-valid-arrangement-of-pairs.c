#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static inline uint32_t mix32(uint32_t x) {
    x ^= x >> 16;
    x *= 0x7feb352dU;
    x ^= x >> 15;
    x *= 0x846ca68bU;
    x ^= x >> 16;
    return x;
}

static inline int get_id(uint64_t* ht, uint32_t mask, uint32_t key, int* n_verts) {
    uint32_t h = mix32(key) & mask;
    for (;;) {
        uint64_t slot = ht[h];
        if (slot == 0) {
            int id = (*n_verts)++;
            ht[h] = ((uint64_t)(uint32_t)(id + 1) << 32) | (uint64_t)key;
            return id;
        }
        if ((uint32_t)slot == key) {
            return (int)(slot >> 32) - 1;
        }
        h = (h + 1) & mask;
    }
}

int** validArrangement(int** pairs, int pairsSize, int* pairsColSize, int* returnSize, int** returnColumnSizes) {
    (void)pairsColSize;
    int m = pairsSize;
    int max_v = 2 * m + 1;

    uint32_t cap = 1;
    while (cap < (uint32_t)(max_v * 2)) cap <<= 1;
    uint32_t mask = cap - 1;
    uint64_t* ht = (uint64_t*)calloc(cap, sizeof(uint64_t));

    size_t arena_ints = (size_t)m * 2 + (size_t)max_v * 2 + (size_t)m * 2 + (size_t)(m + 2) * 2 + (size_t)m;
    int* arena = (int*)malloc(arena_ints * sizeof(int));
    int* cur_ptr = arena;

    int* u_arr = cur_ptr; cur_ptr += m;
    int* v_arr = cur_ptr; cur_ptr += m;
    int* head = cur_ptr; cur_ptr += max_v;
    int* deg = cur_ptr; cur_ptr += max_v;
    int* to = cur_ptr; cur_ptr += m;
    int* nxt = cur_ptr; cur_ptr += m;
    int* v_stk = cur_ptr; cur_ptr += (m + 2);
    int* e_stk = cur_ptr; cur_ptr += (m + 2);
    int* rev = cur_ptr;

    int n_verts = 0;
    for (int i = 0; i < m; i++) {
        int* p = pairs[i];
        u_arr[i] = get_id(ht, mask, (uint32_t)p[0], &n_verts);
        v_arr[i] = get_id(ht, mask, (uint32_t)p[1], &n_verts);
    }

    memset(head, -1, (size_t)n_verts * sizeof(int));
    memset(deg, 0, (size_t)n_verts * sizeof(int));

    for (int e = 0; e < m; e++) {
        int u = u_arr[e];
        int v = v_arr[e];
        to[e] = v;
        nxt[e] = head[u];
        head[u] = e;
        deg[u]++;
        deg[v]--;
    }

    int start = u_arr[0];
    for (int v = 0; v < n_verts; v++) {
        if (deg[v] == 1) {
            start = v;
            break;
        }
    }

    uint8_t* used = (uint8_t*)calloc((size_t)m, sizeof(uint8_t));
    int rev_cnt = 0;
    int top = 0;
    v_stk[top] = start;
    e_stk[top] = -1;
    top++;

    while (top > 0) {
        int u = v_stk[top - 1];
        int e = head[u];
        while (e != -1 && used[e]) {
            e = nxt[e];
        }
        head[u] = e;

        if (e != -1) {
            used[e] = 1;
            head[u] = nxt[e];
            v_stk[top] = to[e];
            e_stk[top] = e;
            top++;
        } else {
            top--;
            int pe = e_stk[top];
            if (pe != -1) {
                rev[rev_cnt++] = pe;
            }
        }
    }

    int* pool = (int*)malloc((size_t)m * 2 * sizeof(int));
    int** res = (int**)malloc((size_t)m * sizeof(int*));
    int* cols = (int*)malloc((size_t)m * sizeof(int));

    for (int i = 0; i < m; i++) {
        int e = rev[m - 1 - i];
        int* dst = pool + i * 2;
        dst[0] = pairs[e][0];
        dst[1] = pairs[e][1];
        res[i] = dst;
        cols[i] = 2;
    }

    *returnSize = m;
    *returnColumnSizes = cols;

    free(used);
    free(arena);
    free(ht);

    return res;
}