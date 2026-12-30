#include "symbols.h"
#include "challenge.h"

/* challenge_finishIfDecided 0x353F20, 160 bytes */
/* desc: At the end of a round, switches the task to challenge_closeBarsTask and returns 1 if the challenge is decided or its
 * remaining count is used up, otherwise returns 0. */
int challenge_finishIfDecided(int arg)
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
