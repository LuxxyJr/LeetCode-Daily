#include <stdlib.h>
#include <string.h>

char* convert(char* s, int numRows) {
    int n = (int)strlen(s);
    if (numRows <= 1 || numRows >= n) {
        return s;
    }

    char* buf = (char*)malloc((size_t)n + 1);
    int w = 0;
    int stride = (numRows - 1) << 1;

    for (int row = 0; row < numRows; row++) {
        int i = row;
        int jump_a = stride - (row << 1);
        int jump_b = row << 1;

        if (jump_a == 0 || jump_b == 0) {
            while (i < n) {
                buf[w++] = s[i];
                i += stride;
            }
        } else {
            while (i < n) {
                buf[w++] = s[i];
                i += jump_a;
                if (i >= n) break;
                buf[w++] = s[i];
                i += jump_b;
            }
        }
    }

    buf[w] = '\0';
    return buf;
}