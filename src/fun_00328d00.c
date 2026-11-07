#include "symbols.h"

/* FUN_00328d00 0x328D00, 160 bytes */
extern void FUN_00328da0(int);

void FUN_00328d00(int arg)
{
    int r = 0;
    if ((unsigned)g_9ba228 > 200) {
        r = FUN_00176930();
    }
    if (*(volatile signed char *)&g_9ba220 != 0 || r != 0) {
        scene_change(FUN_00328da0, arg);
        side_setReady();
    }
    if (*(signed char *)&g_9bb578 != 0) {
        g_9ba228 += 1;
    }
}
