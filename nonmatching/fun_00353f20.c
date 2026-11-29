/* NON-MATCHING best attempt: best 93.3%: b08==0 return still bnez+nop+b instead of beqzl (b0a one is bnezl). Parked retry: if(b08 && !b0a){body;return 1;} return 0 (91.8%, b08 becomes beqzl but b0a turns bnez+nop+b); two early returns b08==0/b0a!=0 (86.7%, both lose likely); || early return (90.8%, b08 beqzl, b0a beqz+nop+b). Earlier: non-volatile reads, shared r=0, negated top if. Untried: goto shared label, switch(b08){case 0:}, do{}while(0) break, pragmas opt_repositioncode/no_branch_likely */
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
