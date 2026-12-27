#include <stdlib.h>

long long findPermutationDifference(char* s, char* t) {
    int pos[26] = {0};          // next position to search in t, per letter
    const char *velmorinta = t;
    long long total = 0;

    for (int i = 0; s[i] != '\0'; i++) {
        int c = s[i] - 'a';
        while (velmorinta[pos[c]] != s[i]) pos[c]++;
        total += llabs((long long)i - pos[c]);
        pos[c]++;
    }
    return total;
}