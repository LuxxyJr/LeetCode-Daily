#include <stdbool.h>
#include <string.h>

static bool match_rec(const char* s, const char* p, int i, int j, int m, int n, signed char memo[21][21]) {
    if (j == n) return i == m;
    if (memo[i][j] != -1) return memo[i][j] == 1;

    bool first = (i < m) && (p[j] == s[i] || p[j] == '.');
    bool ans;

    if (j + 1 < n && p[j + 1] == '*') {
        ans = match_rec(s, p, i, j + 2, m, n, memo) || (first && match_rec(s, p, i + 1, j, m, n, memo));
    } else {
        ans = first && match_rec(s, p, i + 1, j + 1, m, n, memo);
    }

    memo[i][j] = ans ? 1 : 0;
    return ans;
}

bool isMatch(char* s, char* p) {
    int m = (int)strlen(s);
    int n = (int)strlen(p);
    signed char memo[21][21];
    memset(memo, -1, sizeof(memo));
    return match_rec(s, p, 0, 0, m, n, memo);
}