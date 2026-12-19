/* NON-MATCHING best attempt: best 94.6% (was 93.3%): introduce int r; r=0 after first branch; combine conditions into if (b08 !=0 && b0a==0) { body; r=1; } return r; now size 156 matches and branches go shared return0; remaining target beqzl/bnezl with move zero delay vs ours beqz/bnez (regs v1 vs v0). */
#include "symbols.h"
#include "challenge.h"

/* FUN_00353f20 0x353F20, 160 bytes */
int FUN_00353f20(int arg)
{
    int r;
    if (g_challenge.b0b & 3) {
        challenge_resetUiState();
        scene_change(challenge_closeBarsTask, arg);
        gfx_setFadeColors(0, 0, 0);
        return 1;
    }
    r = 0;
    if (g_challenge.b08 != 0 && g_challenge.b0a == 0) {
        challenge_resetUiState();
        scene_change(challenge_closeBarsTask, arg);
        r = 1;
    }
    return r;
}
