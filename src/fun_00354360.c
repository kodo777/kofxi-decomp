#include "symbols.h"
#include "challenge.h"

/* pause_challengeRetryPage 0x354360, 144 bytes */
/* desc: pause page that retries the challenge after the retry prompt */
void pause_challengeRetryPage(void)
{
    fx_resetScreenDimState_2();
    scene_setCurrent((int)scene_GamePlayFightSetup);
    snd_loadActiveCharaBanks();
    practice_clearInputPlayFlags();
    challenge_resetForRetry();
    if (g_challenge.b00 == 0x13) {
        g_challenge.b0a = 0xC;
        side_setChallengeCpuTripleChara();
    }
    pause_close();
    g_9bdad8 = 1 << (g_9e9720 ^ 1);
}
