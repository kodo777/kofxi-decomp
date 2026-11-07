#include "symbols.h"

void FUN_0017b650(int a);

/* FUN_0017b580 0x17B580, 208 bytes */
void FUN_0017b580(int arg)
{
    if ((signed char)g_9bb578 != 0) {
        FUN_0019b800(-1);
        FUN_001788c0(268.0f, 416.0f, 15.5f, 512.0f, s_366230, g_9bd538, 0, 1, -1, 0);
    }
    if (g_9bb690 > 3600 || (signed char)g_9ba220 == 1) {
        scene_change(FUN_0017b650, arg);
        FUN_001a0cf0();
    }
    g_9bb690 = g_9bb690 + 1;
}
