#include "symbols.h"

extern char g_9b4830;
extern void side_setReady(void);
extern void FUN_0031f4c0(void);

/* scene_CntDemoBLoop 0x170C20, 80 bytes */
void scene_CntDemoBLoop(int a)
{
    if (g_9b4830 != 0) {
        side_setReady();
        scene_change(FUN_00170c70, a);
    }
    FUN_0031f4c0();
}
