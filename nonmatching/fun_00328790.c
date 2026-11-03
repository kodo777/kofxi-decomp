/* NON-MATCHING best attempt: best 92.2%: same size; regs differ (ours a2/v1 vs target v0/v1, bnez vs bnezl). Tried += order, early return, if/else r, locals for dx/dy; result-var form gives right size but wrong regs */
#include "symbols.h"

typedef struct { short x, y; unsigned short n; } A;
typedef struct { char pad[12]; short x, y; char pad2[198]; unsigned short cnt; } B;

int FUN_00328790(A *a, B *b) {
    int r = 0x103;
    b->x = a->x + b->x;
    b->y = a->y + b->y;
    b->cnt = b->cnt + 1;
    if (b->cnt >= a->n) {
        b->cnt = 0;
        r = 0x403;
    }
    return r;
}
