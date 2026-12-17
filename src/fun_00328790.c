#include "symbols.h"

typedef struct { short x, y; unsigned short n; } A;
typedef struct { char pad[12]; short x, y; char pad2[198]; unsigned short cnt; } B;

int FUN_00328790(A *a, B *b) {
    b->x += -(-a->x);
    b->y += -(-a->y);
    b->cnt = b->cnt + 1;
    if (b->cnt >= a->n) {
        b->cnt = 0;
        return 0x403;
    }
    return 0x103;
}
