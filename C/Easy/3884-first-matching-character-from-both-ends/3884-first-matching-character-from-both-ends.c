int firstMatchingIndex(char* s) {
    const char* l = s;
    const char* r = s;
    while (*r) ++r;
    --r;

    while (l <= r) {
        if (*l == *r) return (int)(l - s);
        ++l;
        --r;
    }
    return -1;
}