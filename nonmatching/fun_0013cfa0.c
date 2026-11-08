/* NON-MATCHING best attempt: best ~85%: structure/switch order (0,1,2) matches; only reg alloc differs (target r=v1 and loop idx t0, count reloaded into a0; ours uses a2/a4/v1 temps and a missing delay-slot lbu). Tried decl order, pointer vs index loop, case orders */
#include "symbols.h"
#include "actor.h"

extern int FUN_0013e7f0(void *o, int a);
extern void FUN_00140740(int a, void *o);

/* FUN_0013cfa0 0x13CFA0, 288 bytes */
void FUN_0013cfa0(Actor *o)
{
    int n;
    unsigned char *c;
    unsigned char *q;
    Side *s;
    int r;

    r = 0;
    s = &g_sides[(o->id & 0xc) >> 2];
    if (s->b05 > 0) {
        q = (unsigned char *)s;
        c = q + 5;
        n = 0;
        do {
            if (*((unsigned char *)o + 0x25d) == q[0x28]) {
                r = n;
                break;
            }
            n++;
            q++;
        } while (n < *c);
    }
    switch (r) {
    case 0:
        break;
    case 1:
        if (FUN_0013e7f0(o, 0)) {
            o->i214 = 1;
            FUN_00140740(9, o);
        }
        break;
    case 2:
        if (FUN_0013e7f0(o, 1)) {
            o->i214 = 1;
            FUN_00140740(10, o);
        }
        break;
    }
}
