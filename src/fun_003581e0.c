#include "symbols.h"

extern int g_1d11db8;
extern int pool_freeBlockCoalesce(int a);
extern void scene_ChallengeSelectEnter(int);
extern void save_startAutoSaveFlow(int);
extern void scene_TitleMenu(int);

/* scene_NewChallengerWait 0x3581E0, 240 bytes */
/* desc: Waits for the notice to finish, then shows the next pending or all-unlocked notice or leaves for the next scene. */
void scene_NewChallengerWait(int arg0)
{
    if ((signed char)g_9ba220 != 0) {
        pool_freeBlockCoalesce(g_1d11db8);
        if (g_9e9718 != 0) {
            scene_change(scene_NewChallenger, arg0);
            return;
        }
        if ((g_9bec80 & 0x3FFF) == 0x3FFF && scene_GalleryIsAllUnlocked() != 0) {
            scene_change(scene_NewChallengerAllUnlocked, arg0);
            return;
        }
        if (g_gameMode == 7) {
            scene_setNext(scene_ChallengeSelectEnter);
        } else {
            scene_setNext(scene_TitleMenu);
        }
        scene_change(save_startAutoSaveFlow, arg0);
    }
}
