#include <string.h>

int lengthOfLongestSubstring(char* s) {
    int last[128];
    memset(last, -1, sizeof(last));

    int best = 0;
    int left = 0;
    int idx = 0;

    while (s[idx] != '\0') {
        unsigned char ch = (unsigned char)s[idx];
        if (last[ch] >= left) {
            left = last[ch] + 1;
        }
        last[ch] = idx;
        int cur = idx - left + 1;
        if (cur > best) {
            best = cur;
        }
        idx++;
    }

    return best;
}