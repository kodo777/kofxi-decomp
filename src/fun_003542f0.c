#include "symbols.h"
#include "challenge.h"

/* fun_003542f0 0x3542F0, 112 bytes */
/* desc: pause page that restarts the current challenge's fight */
void pause_challengeRestartPage(void)
{
    fx_resetScreenDimState_2();
    scene_setCurrent((int)scene_GamePlayFightSetup);
    snd_loadActiveCharaBanks();
    practice_clearInputPlayFlags();
    challenge_resetForRestart();
    if (g_challenge.b00 == 0x13) {
        g_challenge.b0a = 0xC;
        side_setChallengeCpuTripleChara();
    }
    pause_close();
}
