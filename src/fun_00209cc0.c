#include "symbols.h"

extern int FUN_0012a0f8(char *s);

int FUN_00209cc0(char *a, char *b) {
    int len = FUN_0012a0f8(b);
    int i;
    for (; *a != 0; a++) {
        if (*a == *b) {
            i = 0;
            if (len > 0) {
                do {
                    if (a[i] != b[i] || a[i] == 0) break;
                    i++;
                } while (i < len);
            }
            if (i == len) return 1;
        }
    }
    return *a != 0;
}
