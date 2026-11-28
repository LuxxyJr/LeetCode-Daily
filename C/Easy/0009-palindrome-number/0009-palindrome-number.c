#include <stdbool.h>

bool isPalindrome(int x) {
    if ((unsigned int)x >= 10u) {
        if (x < 0 || x % 10 == 0) return false;
    } else {
        return x >= 0;
    }

    unsigned int ux = (unsigned int)x;
    unsigned int half = 0u;

    while (ux > half) {
        half = half * 10u + ux % 10u;
        ux /= 10u;
    }

    return ux == half || ux == half / 10u;
}