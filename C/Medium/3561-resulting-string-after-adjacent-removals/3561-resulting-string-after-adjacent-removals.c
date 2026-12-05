char* resultingString(char* s) {
    int top = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        char c = s[i];
        if (top > 0) {
            char prev = s[top - 1];
            int diff = prev - c;
            if (diff == 1 || diff == -1 || diff == 25 || diff == -25) {
                top--;
                continue;
            }
        }
        s[top++] = c;
    }
    s[top] = '\0';
    return s;
}