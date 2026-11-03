/* NON-MATCHING best attempt: best 99.8%: only 'slt at,v0,v1; bnez at' vs ours 'slt v0,v0,v1; bnez v0' in the dir>=0 branch; tried if/else, return-ordering, goto, ternary (xori variants worse) */
#include "symbols.h"

int FUN_00181f40(char *a) {
    char *p;
    signed char dir;
    unsigned char fl;
    int v;

    *(unsigned int *)(a + 0x530) |= 0x20000;
    p = *(char **)(a + 0x51c);
    if (p == 0) {
        return 1;
    }
    v = *(int *)(p + 0x18);
    if (v < 0) {
        dir = -1;
    } else {
        dir = 1;
    }
    fl = *(unsigned char *)(p + 0x8c);
    if (fl & 2) {
        dir = -dir;
    }
    if ((fl & 0x80) && v != 0) {
        dir = -dir;
    }
    if (dir < 0) {
        if (*(short *)p >= g_9bdb1e) {
            return 1;
        }
    } else {
        if (g_9bdb1c < *(short *)p) {
            goto no;
        }
        return 1;
    }
no:
    return 0;
}
