#include "symbols.h"

typedef struct S13 {
    short x;
} S13;

/* desc: Tests whether another object is attacking from the facing side and, if so, runs the guard decision against it. */
int com_checkAttackThreat(void *unused, char *self, char *other, int *out) {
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
    if (com_updateGuardDecision(self, c)) {
        return 1;
    }
    return 0;
}
