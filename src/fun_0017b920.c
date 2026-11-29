#include "symbols.h"

extern signed char g_9ba218;

/* FUN_0017b920 0x17B920, 160 bytes */
void FUN_0017b920(int arg)
{
    int v = 0;

    if ((unsigned int)g_9ba228 > 200) {
        v = pad_isAnyActiveButtonPressed();
    }
    if ((signed char)g_9ba220 != 0 || v != 0) {
        g_9ba218 = v;
        scene_change(FUN_0017b9c0, arg);
        side_setReady();
    }
    if ((signed char)g_9bb578 != 0) {
        g_9ba228 += 1;
    }
}
