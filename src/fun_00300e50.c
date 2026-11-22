#include "symbols.h"

extern int g_9e97b0;
extern void scene_MainMenu_D(void);
extern void FUN_002fe150(int a, void (*cb)(void));

/* FUN_00300e50 0x300E50, 96 bytes */
void FUN_00300e50(void)
{
    FUN_001a4610(2);
    if (g_9e97b0 == 0) {
        FUN_002fe150(0x1f, scene_MainMenu_D);
    } else {
        FUN_002fe270(0x17, 0, (void (*)(void))(int)scene_MainMenu_D);
    }
}
