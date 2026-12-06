#include <stdbool.h>

bool isValid(char* s) {
    char stack[10000];
    int top = 0;

    for (char* p = s; *p; p++) {
        char c = *p;
        if (c == '(') {
            stack[top++] = ')';
        } else if (c == '[') {
            stack[top++] = ']';
        } else if (c == '{') {
            stack[top++] = '}';
        } else {
            if (top == 0 || stack[--top] != c) {
                return false;
            }
        }
    }

    return top == 0;
}