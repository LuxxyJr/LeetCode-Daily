#include <limits.h>

int reverse(int x) {
    unsigned int ux = (x < 0) ? (0u - (unsigned int)x) : (unsigned int)x;
    if (ux < 10u) return x;

    const unsigned int limit = (x < 0) ? 2147483648u : 2147483647u;
    const unsigned int max_div = limit / 10u;
    const unsigned int max_rem = limit % 10u;

    unsigned int rev = ux % 10u;
    ux /= 10u;

    while (ux >= 10u) {
        unsigned int d = ux % 10u;
        ux /= 10u;
        if (rev > max_div || (rev == max_div && d > max_rem)) return 0;
        rev = rev * 10u + d;
    }

    if (rev > max_div || (rev == max_div && ux > max_rem)) return 0;
    rev = rev * 10u + ux;

    return (x < 0) ? (int)(0u - rev) : (int)rev;
}