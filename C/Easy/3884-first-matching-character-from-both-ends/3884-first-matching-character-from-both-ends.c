int firstMatchingIndex(char* s) {
    int n = 0;
    while (s[n]) n++;

    int limit = (n - 1) >> 1;
    for (int i = 0; i <= limit; i++) {
        if (s[i] == s[n - 1 - i]) {
            return i;
        }
    }
    return -1;
}