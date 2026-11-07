#include "symbols.h"

typedef struct S13 {
    short x;
} S13;

extern int FUN_0013c2a0(void *a, void *b);

int FUN_0013c1e0(void *unused, char *self, char *other, int *out) {
    char *c;
    if (other == 0) {
        return 0;
    }
    c = *(char **)(other + 0x10);
    if (c == 0) {
        return 0;
    }
    if (!(*(int *)(c + 0x490) & 1)) {
        return 0;
    }
    if (*(unsigned char *)(self + 0x8c) & 2) {
        if (*(short *)self > *(short *)c) {
            return 0;
        }
    } else {
        if (*(short *)self < *(short *)c) {
            return 0;
        }
    }
    *out = 1;
    *(int *)(self + 0x23c) |= 4;
    if (FUN_0013c2a0(self, c)) {
        return 1;
    }
    return 0;
}
