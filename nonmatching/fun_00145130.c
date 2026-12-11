/* NON-MATCHING best attempt: best 97.8%: regs fixed (not a scheduler rule issue): side_getPointActor declared locally as (p, hi, lo) and called with a[1], a[0] (target leaves a1=a[1], a2=a[0] live at the jal 0x18a010; the call's arg preference decides colouring and makes a[0] load first). Only diff left: dead 'move a0,v0' at 0x1451c0 (else block head kept after the beqzl copy; ours drops it, 176 vs 180 bytes); rule part: not scheduling but branch-likely copy/delete, the else block seems to have had a second predecessor. 2026-12-12 tried with no gain: early return on the flag test 91.8 (separate li v0,3); return 3 inside if 91.8; single call with if (mask) o=owner(o) 88.8 (no tail dup); dispatch(owner(o),v) inline, p=o copy in else: both 97.8 */
#include "symbols.h"

extern int side_getPointActor(int p, int hi, int lo);
extern int actor_getOwnerActor(int obj);
extern void obj_dispatchFlagHandlers(int obj, int v);

/* FUN_00145130 0x145130, 192 bytes */
int FUN_00145130(unsigned short *a, int obj)
{
    int o;
    unsigned short lo = a[0];
    unsigned short hi = a[1];
    int v = lo | (hi << 16);
    unsigned short t = a[2];
    if (*(unsigned char *)(obj + 1080) & 2) {
        o = obj;
        switch (t) {
        case 0:
            break;
        case 1:
            o = side_getPointActor(*(int *)(obj + 220), hi, lo);
            break;
        }
        if (*(int *)(obj + 220) & 0x1e03c00) {
            obj_dispatchFlagHandlers(actor_getOwnerActor(o), v);
        } else {
            obj_dispatchFlagHandlers(o, v);
        }
    }
    return 3;
}
