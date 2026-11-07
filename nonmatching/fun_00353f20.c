/* NON-MATCHING best attempt: best 93.3%: target uses branch-likely (beqzl/bnezl with move v0,zero in delay slot) for both early returns; ours emits bnez+nop+b for the g_1dfbed8==0 return. Tried single-exit, ret var, || chain, nested/early-return forms */
#include "symbols.h"

/* FUN_00353f20 0x353F20, 160 bytes */
int FUN_00353f20(int arg)
{
    if (g_1dfbedb & 3) {
        FUN_00352210();
        scene_change(FUN_00353ce0, arg);
        gfx_setFadeColors(0, 0, 0);
        return 1;
    }
    if (g_1dfbed8 == 0) {
        return 0;
    }
    if (g_1dfbeda == 0) {
        FUN_00352210();
        scene_change(FUN_00353ce0, arg);
        return 1;
    }
    return 0;
}
