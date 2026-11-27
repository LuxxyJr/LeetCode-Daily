int lengthOfLongestSubstring(char* s) {
    int last[128] = {0};
    int max_len = 0;
    int start = 0;
    const unsigned char* ptr = (const unsigned char*)s;
    const unsigned char* cur = ptr;

    while (*cur) {
        unsigned char c = *cur;
        int prev_plus_one = last[c];
        if (prev_plus_one > start) {
            start = prev_plus_one;
        }
        int pos = (int)(cur - ptr) + 1;
        last[c] = pos;
        int win = pos - start;
        if (win > max_len) {
            max_len = win;
        }
        cur++;
    }

    return max_len;
}