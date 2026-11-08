/* NON-MATCHING best attempt: best 96.0%: pass-4 retry: i = 0 before the n > 0 test (delay slot), one side pointer p walking the order bytes and side->memberPtr[p[0x28]] fix the whole loop; left: the switch tail (target: beql i==1 -> 0, beqz i==0, b to the shared 'return 1', then a dead 'move v0,zero; b' block; ours 8 bytes longer). Tried switch case orders 1/0 and 0/1, with/without default, goto, break, if-chain (worse) | earlier: g_sides base hoisted above the loop guard (target computes it after blez), switch layout differs (target has dead 'move v0,zero; b' block). Tried byte-pointer p, separate g_9bdb55 count symbol, index recompute, default return 0/1 */
#include "symbols.h"

typedef struct F185420Inner { char pad[0x498]; unsigned flags; } F185420Inner;
typedef struct F185420Obj { char pad[0x10]; F185420Inner *inner; } F185420Obj;
typedef struct F185420Arg { char pad[0xdc]; unsigned dc; char pad2[0x498 - 0xe0]; unsigned flags; } F185420Arg;


/* FUN_00185420 0x185420, 208 bytes */

/* FUN_00185420 0x185420, 208 bytes */
int FUN_00185420(F185420Arg *arg)
{
    int i;
    int n;
    unsigned int s;
    F185420Obj *obj;
    unsigned char *p;
    Side *side;

    if (arg->flags & 0x800000) {
        s = (arg->dc & 0xc) >> 2;
        n = g_sides[s].b05;
        i = 0;
        if (n > 0) {
            side = &g_sides[s];
            p = (unsigned char *)side;
            do {
                obj = (F185420Obj *)side->memberPtr[p[0x28]];
                if (obj != 0 && (obj->inner->flags & 0x800000)) {
                    switch (i) {
                    case 0:
                        return 1;
                    case 1:
                        return 0;
                    }
                    return 1;
                }
                i++;
                p++;
            } while (i < n);
        }
    }
    return 1;
}
