char* longestCommonPrefix(char** strs, int strsSize) {
    char* base = strs[0];
    int idx = 0;

    for (;; idx++) {
        char ch = base[idx];
        if (!ch) break;
        for (int s = 1; s < strsSize; s++) {
            if (strs[s][idx] != ch) {
                base[idx] = '\0';
                return base;
            }
        }
    }

    return base;
}