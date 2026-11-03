/* NON-MATCHING best attempt: best 92.2%: if/else r form (r=0x103 in then, cnt=0;r=0x403 in else) gives right regs and cnt reload but beqzl+b instead of bnezl (84 bytes, 80.8%); r preinit forms keep r in v0 so temps go to a2/v1 (91-92%). b->cnt++ with < compare reloads cnt as target. Load order a->x then b->x needs a->x + b->x form. Untried: ternary return, goto, do{}while(0) */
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
