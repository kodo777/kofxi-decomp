#include "symbols.h"

extern int g_1d11db8;
void pool_freeBlockCoalesce(int p);
void scene_TitleMenu(int p);
void FUN_003540b0(int p);
void FUN_002ff690(int p);

/* FUN_003582d0 0x3582D0, 128 bytes */
void FUN_003582d0(int p)
{
    if (*(signed char *)&g_9ba220 != 0) {
        pool_freeBlockCoalesce(g_1d11db8);
        if (g_gameMode == 7) {
            scene_setNext(FUN_003540b0);
        } else {
            scene_setNext(scene_TitleMenu);
        }
        scene_change(FUN_002ff690, p);
    }
}
