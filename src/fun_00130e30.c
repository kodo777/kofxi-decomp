#include "symbols.h"

extern void side_setReady(void);

/* scene_ModeSetupLoop 0x130E30, 64 bytes */
/* desc: handler set by scene_ModeSetup; readies sides and changes to the exit handler */
void scene_ModeSetupLoop(int a)
{
    side_setReady();
    scene_change(scene_ModeSetupExit, a);
}
