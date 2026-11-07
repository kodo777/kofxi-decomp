#include "symbols.h"

extern int FUN_00176930(void);
extern void FUN_00329310(int);
extern char g_9ba218;

/* FUN_00329270 0x329270, 160 bytes */
void FUN_00329270(int arg)
{
    int r = 0;

    if ((unsigned)g_9ba228 > 200) {
        r = FUN_00176930();
    }
    if (*(signed char *)&g_9ba220 != 0 || r != 0) {
        g_9ba218 = r;
        scene_change(FUN_00329310, arg);
        side_setReady();
    }
    if (*(signed char *)&g_9bb578 != 0) {
        g_9ba228++;
    }
}
