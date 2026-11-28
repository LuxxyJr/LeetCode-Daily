#include <stdlib.h>

char* intToRoman(int num) {
    static const char m_tab[4][4] = {"", "M", "MM", "MMM"};
    static const char c_tab[10][5] = {"", "C", "CC", "CCC", "CD", "D", "DC", "DCC", "DCCC", "CM"};
    static const char x_tab[10][5] = {"", "X", "XX", "XXX", "XL", "L", "LX", "LXX", "LXXX", "XC"};
    static const char i_tab[10][5] = {"", "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX"};

    char* out = (char*)malloc(16);
    char* w = out;

    int d1000 = num / 1000;
    num %= 1000;
    int d100 = num / 100;
    num %= 100;
    int d10 = num / 10;
    int d1 = num % 10;

    for (const char* r = m_tab[d1000]; *r; ++r) *w++ = *r;
    for (const char* r = c_tab[d100]; *r; ++r) *w++ = *r;
    for (const char* r = x_tab[d10]; *r; ++r) *w++ = *r;
    for (const char* r = i_tab[d1]; *r; ++r) *w++ = *r;
    *w = '\0';

    return out;
}