/* NON-MATCHING best attempt: best 97.5%: v from a[0] | (a[1]<<16) then t from a[2] (no lo local) fixes a[2] in v1 but now a[0]/a[1] swap (target a2 holds a[0], a1 holds a[1]); dead 'move a0,v0' at 0x1451c0 still missing (ours 176 bytes). 2026-11-25: no_branch_likely pragma 86.8% (target uses beqzl, the pragma is wrong here); (a[1]<<16)|a[0] 97.4; v from a[0], t, then v |= a[1]<<16 97.0; plus instead of or 96.3; inverted if (!(mask)) {dispatch} else {F;dispatch} 89.5 but 180 bytes: it keeps a dead delay-slot copy (bnezl to the F block), so the dead move comes from branch-target block layout */
#include "symbols.h"

extern int side_getPointActor(int p);
extern int actor_getOwnerActor(int obj);
extern void obj_dispatchFlagHandlers(int obj, int v);

/* FUN_00145130 0x145130, 192 bytes */
int FUN_00145130(unsigned short *a, int obj)
{
    int o;
    int v = a[0] | (a[1] << 16);
    unsigned short t = a[2];
    if (*(unsigned char *)(obj + 1080) & 2) {
        o = obj;
        switch (t) {
        case 0:
            break;
        case 1:
            o = side_getPointActor(*(int *)(obj + 220));
            break;
        }
        if (*(int *)(obj + 220) & 0x1e03c00) {
            o = actor_getOwnerActor(o);
            obj_dispatchFlagHandlers(o, v);
        } else {
            obj_dispatchFlagHandlers(o, v);
        }
    }
    return 3;
}
