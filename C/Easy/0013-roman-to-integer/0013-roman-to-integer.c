int romanToInt(char* s) {
    static const int val[128] = {
        ['I'] = 1,
        ['V'] = 5,
        ['X'] = 10,
        ['L'] = 50,
        ['C'] = 100,
        ['D'] = 500,
        ['M'] = 1000
    };

    int total = 0;
    int prev = 0;
    const unsigned char* p = (const unsigned char*)s;

    while (*p) {
        int cur = val[*p++];
        total += (cur > prev) ? (cur - (prev << 1)) : cur;
        prev = cur;
    }

    return total;
}