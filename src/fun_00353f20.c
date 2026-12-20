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
    if (g_challenge.b08 != 0) {
        if (g_challenge.b0a == 0) {
            challenge_resetUiState();
            scene_change(challenge_closeBarsTask, arg);
            return 1;
        }
        return 0;
    }
    return 0;
}
