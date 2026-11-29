#include "symbols.h"

extern int pad_isAnyActiveButtonPressed(void);
extern char g_9ba218;

/* FUN_0017b0e0 0x17B0E0, 160 bytes */
void FUN_0017b0e0(int arg)
{
    int r = 0;

    if ((unsigned)g_9ba228 > 200) {
        r = pad_isAnyActiveButtonPressed();
    }
    if (*(signed char *)&g_9ba220 != 0 || r != 0) {
        g_9ba218 = r;
        scene_change(FUN_0017b180, arg);
        side_setReady();
    }
    if (*(signed char *)&g_9bb578 != 0) {
        g_9ba228++;
    }
}
