/* NON-MATCHING best attempt: best 93.3%: b08==0 return still bnez+nop+b instead of beqzl (b0a one is bnezl). Retry 3 more: non-volatile byte reads (no change, 93.3%), else-block with r=0 shared return var (86.7%, both lose branch-likely), negated top if (!(b0b&3)) body first (worse, layout flips). Untried: goto to shared return label, switch(b08){case 0:}, do{}while(0) break */
#include "symbols.h"
#include "challenge.h"

/* FUN_00353f20 0x353F20, 160 bytes */
int FUN_00353f20(int arg)
{
    if (g_challenge.b0b & 3) {
        FUN_00352210();
        scene_change(FUN_00353ce0, arg);
        gfx_setFadeColors(0, 0, 0);
        return 1;
    }
    if (g_challenge.b08 == 0) {
        return 0;
    }
    if (g_challenge.b0a == 0) {
        FUN_00352210();
        scene_change(FUN_00353ce0, arg);
        return 1;
    }
    return 0;
}
