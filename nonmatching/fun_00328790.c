/* NON-MATCHING best attempt: best 99.0%: early-return form if (b->cnt >= a->n) { b->cnt = 0; return 0x403; } return 0x103; fixes the branch (bnezl + li 0x103 in delay slot, 80 bytes; preinit r was 92%, if(<) return 0x103 first was 80.8%). Only diff left: addu v0,v1,v0 vs target addu v0,v0,v1 in both x/y adds. a->x + b->x gives right load order (a first) but swapped addu operands; b->x += a->x swaps addu right but loads b first (97.8%). Untried: temp short t = a->x; b->x = b->x + t; / b->x = (short)(b->x + a->x); / int locals */
#include "symbols.h"

typedef struct { short x, y; unsigned short n; } A;
typedef struct { char pad[12]; short x, y; char pad2[198]; unsigned short cnt; } B;

int FUN_00328790(A *a, B *b) {
    b->x = a->x + b->x;
    b->y = a->y + b->y;
    b->cnt = b->cnt + 1;
    if (b->cnt >= a->n) {
        b->cnt = 0;
        return 0x403;
    }
    return 0x103;
}
