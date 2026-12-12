/* NON-MATCHING best attempt: best 93.3%: D rule: target needs both b08==0 and b0a!=0 to branch to ONE shared return-0 block (move v0,zero; b end), copied into the slot (beqzl/bnezl) and retargeted to the epilogue (rule 2 copy + b-retarget); ours lays the b08 return-0 block inline as fall-through, so the b08 branch is inverted (bnez to the b0a test, nop slot = rule 3: its target head is not taken) and no shared block exists. 20261212 tries: goto zero shared label for both (91.8%: b08 beqzl ok, but the zero block is laid after the body and the b0a bnez to it gets nop+extra b), b08 goto zero + if(!b0a){body;return 1;} zero: (91.8%, same), opt_repositioncode on (29.9%, reorders blocks). Untried: switch(b08){case 0:}, do{}while(0) break, r variable with single return at end via goto, no_branch_likely (would lose both likely) */
#include "symbols.h"
#include "challenge.h"

/* FUN_00353f20 0x353F20, 160 bytes */
int FUN_00353f20(int arg)
{
    if (g_challenge.b0b & 3) {
        challenge_resetUiState();
        scene_change(challenge_closeBarsTask, arg);
        gfx_setFadeColors(0, 0, 0);
        return 1;
    }
    if (g_challenge.b08 == 0) {
        return 0;
    }
    if (g_challenge.b0a == 0) {
        challenge_resetUiState();
        scene_change(challenge_closeBarsTask, arg);
        return 1;
    }
    return 0;
}
