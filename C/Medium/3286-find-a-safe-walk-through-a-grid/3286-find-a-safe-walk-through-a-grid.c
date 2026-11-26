
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int id, health;
} Node;

bool findSafeWalk(int** grid, int gridSize, int* gridColSize, int health) {
    int m = gridSize, n = gridColSize[0];
    int N = m * n;

    int *best = calloc(N, sizeof(int));
    Node *heap = malloc((4 * N + 1) * sizeof(Node));
    int size = 0;

    int initial = health - grid[0][0];

    if (initial <= 0) {
        free(best);
        free(heap);
        return false;
    }

    best[0] = initial;

    heap[++size] = (Node){0, initial};

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (size) {
        Node cur = heap[1];
        heap[1] = heap[size--];

        int i = 1;

        while (1) {
            int l = i * 2, r = l + 1, mx = i;

            if (l <= size && heap[l].health > heap[mx].health) mx = l;
            if (r <= size && heap[r].health > heap[mx].health) mx = r;

            if (mx == i) break;

            Node t = heap[i];
            heap[i] = heap[mx];
            heap[mx] = t;
            i = mx;
        }

        int u = cur.id, h = cur.health;

        if (h < best[u]) continue;

        if (u == N - 1) {
            free(best);
            free(heap);
            return true;
        }

        int row = u / n, col = u % n;

        for (int k = 0; k < 4; k++) {
            int nr = row + dr[k], nc = col + dc[k];

            if (nr < 0 || nr >= m || nc < 0 || nc >= n)
                continue;

            int v = nr * n + nc;
            int nh = h - grid[nr][nc];

            if (nh > 0 && nh > best[v]) {
                best[v] = nh;

                int j = ++size;
                heap[j] = (Node){v, nh};

                while (j > 1 && heap[j].health > heap[j / 2].health) {
                    Node t = heap[j];
                    heap[j] = heap[j / 2];
                    heap[j / 2] = t;
                    j /= 2;
                }
            }
        }
    }



    free(best);
    free(heap);
    return false;
}
