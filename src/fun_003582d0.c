#include "symbols.h"

extern int g_1d11db8;
void pool_freeBlockCoalesce(int p);
void scene_TitleMenu(int p);
void scene_ChallengeSelectEnter(int p);
void save_startAutoSaveFlow(int p);

/* scene_NewChallengerAllUnlockedWait 0x3582D0, 128 bytes */
/* desc: Waits for the all-unlocked notice to finish, then leaves for challenge select or the title menu. */
void scene_NewChallengerAllUnlockedWait(int p)
{
    if (*(signed char *)&g_9ba220 != 0) {
        pool_freeBlockCoalesce(g_1d11db8);
        if (g_gameMode == 7) {
            scene_setNext(scene_ChallengeSelectEnter);
        } else {
            scene_setNext(scene_TitleMenu);
        }
        scene_change(save_startAutoSaveFlow, p);
    }
}
