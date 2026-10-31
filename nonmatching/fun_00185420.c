/* NON-MATCHING best attempt: best 84.2%: g_sides base hoisted above the loop guard (target computes it after blez), switch layout differs (target has dead 'move v0,zero; b' block). Tried byte-pointer p, separate g_9bdb55 count symbol, index recompute, default return 0/1 */
#include "symbols.h"

typedef struct F185420Inner { char pad[0x498]; unsigned flags; } F185420Inner;
typedef struct F185420Obj { char pad[0x10]; F185420Inner *inner; } F185420Obj;
typedef struct F185420Arg { char pad[0xdc]; unsigned dc; char pad2[0x498 - 0xe0]; unsigned flags; } F185420Arg;

extern unsigned char g_9bdb55[];

/* FUN_00185420 0x185420, 208 bytes */
int FUN_00185420(F185420Arg *arg)
{
    int off;
    int i;
    int n;
    F185420Obj *obj;
    unsigned char *p;
    Side *side;

    if (arg->flags & 0x800000) {
        off = ((arg->dc & 0xc) >> 2) * sizeof(Side);
        n = *(g_9bdb55 + off);
        {
            for (i = 0, p = (unsigned char *)&g_sides[(arg->dc & 0xc) >> 2]; i < n; i++, p++) {
                side = &g_sides[(arg->dc & 0xc) >> 2];
                obj = (F185420Obj *)side->memberPtr[p[0x28]];
                if (obj != 0 && (obj->inner->flags & 0x800000)) {
                    switch (i) {
                    case 1:
                        return 0;
                    case 0:
                        return 1;
                    default:
                        return 1;
                    }
                }
            }
        }
    }
    return 1;
}
