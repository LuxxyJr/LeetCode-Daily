#include <string.h>

char* longestPalindrome(char* s) {
    int n = (int)strlen(s);
    if (n <= 1) return s;

    int best_start = 0;
    int best_len = 1;

    for (int i = 0; i < n; i++) {
        int l = i, r = i;
        while (l >= 0 && r < n && s[l] == s[r]) {
            l--;
            r++;
        }
        int len = r - l - 1;
        if (len > best_len) {
            best_len = len;
            best_start = l + 1;
        }

        l = i;
        r = i + 1;
        while (l >= 0 && r < n && s[l] == s[r]) {
            l--;
            r++;
        }
        len = r - l - 1;
        if (len > best_len) {
            best_len = len;
            best_start = l + 1;
        }
    }

    s[best_start + best_len] = '\0';
    return s + best_start;
}