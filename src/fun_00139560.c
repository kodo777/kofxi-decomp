#include "symbols.h"

extern unsigned char g_1dcf360;

/* scene_OrderSelectWaitExit 0x139560, 80 bytes */
/* desc: order select step that waits on two idle flags before moving to the exit step */
void scene_OrderSelectWaitExit(int a)
{
    if (g_415d28 == 0 && g_1dcf360 == 0xFF) {
        scene_change(scene_OrderSelectExit, a);
    }
}
