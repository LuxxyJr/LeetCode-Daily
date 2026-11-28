#include <stdlib.h>

char* intToRoman(int num) {
    static const char* const M[4] = {"", "M", "MM", "MMM"};
    static const char* const C[10] = {"", "C", "CC", "CCC", "CD", "D", "DC", "DCC", "DCCC", "CM"};
    static const char* const X[10] = {"", "X", "XX", "XXX", "XL", "L", "LX", "LXX", "LXXX", "XC"};
    static const char* const I[10] = {"", "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX"};

    const char* s_m = M[num / 1000];
    const char* s_c = C[(num % 1000) / 100];
    const char* s_x = X[(num % 100) / 10];
    const char* s_i = I[num % 10];

    char* res = (char*)malloc(16);
    char* p = res;

    while (*s_m) *p++ = *s_m++;
    while (*s_c) *p++ = *s_c++;
    while (*s_x) *p++ = *s_x++;
    while (*s_i) *p++ = *s_i++;
    *p = '\0';

    return res;
}