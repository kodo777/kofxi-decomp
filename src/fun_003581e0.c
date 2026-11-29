#include "symbols.h"

extern int g_1d11db8;
extern int pool_freeBlockCoalesce(int a);
extern void scene_ChallengeSelectEnter(int);
extern void FUN_002ff690(int);
extern void scene_TitleMenu(int);

/* FUN_003581e0 0x3581E0, 240 bytes */
void FUN_003581e0(int arg0)
{
    if ((signed char)g_9ba220 != 0) {
        pool_freeBlockCoalesce(g_1d11db8);
        if (g_9e9718 != 0) {
            scene_change(FUN_00358030, arg0);
            return;
        }
        if ((g_9bec80 & 0x3FFF) == 0x3FFF && scene_GalleryIsAllUnlocked() != 0) {
            scene_change(FUN_00358140, arg0);
            return;
        }
        if (g_gameMode == 7) {
            scene_setNext(scene_ChallengeSelectEnter);
        } else {
            scene_setNext(scene_TitleMenu);
        }
        scene_change(FUN_002ff690, arg0);
    }
}
