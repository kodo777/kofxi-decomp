/* NON-MATCHING best attempt: best 97.5%: a[0]/a[2] get swapped regs (target a2 holds a[0], v1 holds a[2]; ours reversed) and target keeps a dead 'move a0,v0' at 0x1451c0 (else-block head copied into beqzl delay slot, original left). Retry 2026-11-20 also tried: t declared before lo, v from a[0] then t then v |= a[1]<<16 (97.0), (a[1]<<16)|lo (97.4), nested dispatch(F(o),v), single join call after if (88.4), ternary arg (worse), return 3 inside then-branch (91.4) */
#include "symbols.h"

extern int FUN_0018a010(int p);
extern int FUN_00142270(int obj);
extern void obj_dispatchFlagHandlers(int obj, int v);

/* FUN_00145130 0x145130, 192 bytes */
int FUN_00145130(unsigned short *a, int obj)
{
    int o;
    unsigned short lo = a[0];
    unsigned short t = a[2];
    int v = lo | (a[1] << 16);
    t = t;
    if (*(unsigned char *)(obj + 1080) & 2) {
        o = obj;
        switch (t) {
        case 0:
            break;
        case 1:
            o = FUN_0018a010(*(int *)(obj + 220));
            break;
        }
        if (*(int *)(obj + 220) & 0x1e03c00) {
            o = FUN_00142270(o);
            obj_dispatchFlagHandlers(o, v);
        } else {
            obj_dispatchFlagHandlers(o, v);
        }
    }
    return 3;
}
