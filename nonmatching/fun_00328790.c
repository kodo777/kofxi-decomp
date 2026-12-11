/* NON-MATCHING best attempt: best 99.0%: branch part of the D rule is already satisfied (bnezl with li 0x103 moved from the one-predecessor fall-through target, 80 bytes); the remaining diff is not D at all: in the x/y adds the target loads a first (v1) but emits addu v0,v0(b),v1(a), while CW b198 always loads the LEFT operand of the + first and emits addu v0,v1,v0. Tried 2026-12-11, all 97.8% (b loaded first, addu still swapped): short temp t=a->x; b->x=b->x+t / b->x=(short)(b->x+a->x) / short *p=&b->x; p[0]=p[0]+a->x / for(i<2) (&b->x)[i]+=(&a->x)[i]. b->x -= -a->x (64%, adds negu+sext) DOES load a first with b in v0, so a heavier right subtree gets evaluated first. Next: make the a-operand heavier without extra code, e.g. (int)a->x, a->x as unsigned short cast back to short, a via its own A* local / volatile, a->x read through a nested struct/array */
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
