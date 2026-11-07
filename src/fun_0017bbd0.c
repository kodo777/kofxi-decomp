#include "symbols.h"

extern void FUN_0017bca0(int a);

/* FUN_0017bbd0 0x17BBD0, 208 bytes */
void FUN_0017bbd0(int a)
{
    if (!((unsigned int)g_9ba228 <= 0x5AAU)) {
        FUN_0019b800(-1);
        FUN_001788c0(268.0f, 416.0f, 15.5f, 512.0f, s_366230, g_9bd538, 0, 1, -1, 0);
    }
    if ((signed char)g_9bb578 != 0) {
        g_9ba228 = g_9ba228 + 1;
    }
    if ((signed char)g_9ba220 != 0) {
        scene_change(FUN_0017bca0, a);
        FUN_001a0cf0();
    }
}
