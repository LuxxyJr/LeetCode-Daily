#include <limits.h>

int myAtoi(char* s) {
    const unsigned char* p = (const unsigned char*)s;
    while (*p == ' ') p++;

    int neg = 0;
    if (*p == '-') {
        neg = 1;
        p++;
    } else if (*p == '+') {
        p++;
    }

    while (*p == '0') p++;

    unsigned int acc = 0u;
    const unsigned int cap = neg ? 2147483648u : 2147483647u;
    const unsigned int cap_div = cap / 10u;
    const unsigned int cap_rem = cap % 10u;

    while ((unsigned int)(*p - '0') < 10u) {
        unsigned int d = (unsigned int)(*p - '0');
        if (acc > cap_div || (acc == cap_div && d >= cap_rem)) {
            return neg ? INT_MIN : INT_MAX;
        }
        acc = acc * 10u + d;
        p++;
    }

    return neg ? (int)(0u - acc) : (int)acc;
}