#include "symbols.h"

extern char g_9ba218;
void FUN_00329560(int a);

/* FUN_003294c0 0x3294C0, 160 bytes */
void FUN_003294c0(int a)
{
    int r = 0;
    if ((unsigned)g_9ba228 > 200) {
        r = FUN_00176930();
    }
    if (*(signed char *)&g_9ba220 != 0 || r != 0) {
        g_9ba218 = r;
        scene_change(FUN_00329560, a);
        side_setReady();
    }
    if (*(signed char *)&g_9bb578 != 0) {
        g_9ba228 = g_9ba228 + 1;
    }
}
