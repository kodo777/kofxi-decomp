#include "symbols.h"

extern unsigned char g_4155c8;
extern void side_setReady(void);

/* scene_AttractRankingLoop 0x1300E0, 80 bytes */
void scene_AttractRankingLoop(int a)
{
    if (g_4155c8 != 0) {
        side_setReady();
        scene_change(FUN_00130130, a);
    }
}
