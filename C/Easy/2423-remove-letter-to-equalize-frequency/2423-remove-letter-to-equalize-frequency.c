#include <stdbool.h>

bool equalFrequency(char* word) {
    int f[26] = {0};

    for (int i = 0; word[i]; i++)
        f[word[i] - 'a']++;

    for (int i = 0; i < 26; i++) {
        if (!f[i]) continue;
        f[i]--;

        int x = 0, ok = 1;
        for (int j = 0; j < 26; j++) {
            if (f[j]) {
                if (!x) x = f[j];
                else if (x != f[j]) {
                    ok = 0;
                    break;
                }
            }
        }

        f[i]++;
        if (ok) return true;
    }

    return false;
}
