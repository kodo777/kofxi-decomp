#include "symbols.h"

extern void side_setReady(void);

/* scene_ModeSetupLoop 0x130E30, 64 bytes */
void scene_ModeSetupLoop(int a)
{
    side_setReady();
    scene_change(scene_ModeSetupExit, a);
}
