#include "symbols.h"
extern void fx_resetScreenDimState_2(void);
extern void snd_loadActiveCharaBanks(void);
extern void scene_GamePlayFightSetup(void);

/* desc: Picks a random stage if needed and restarts the fight loading scene after practice options change. */
void practice_reloadFight(void)
{
    practice_pickRandomStage();
    fx_resetScreenDimState_2();
    scene_setCurrent((int)scene_GamePlayFightSetup);
    g_9e95c8 = 1;
    g_1dde8d8 = 0;
    g_1dde8d0 = 0;
    snd_loadActiveCharaBanks();
    practice_clearInputPlayFlags();
}
