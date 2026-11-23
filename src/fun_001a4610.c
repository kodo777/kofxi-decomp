#include "symbols.h"
#include "menuctx.h"

extern int g_36e100;
extern char g_125f080[];
extern char *g_9eb7e8;
extern char *g_9eb7c0;
extern char *g_9eb7e0;
extern char *g_9eb7f0;
extern void FUN_002fd030(void);
extern void FUN_001a45a0(void);

/* FUN_001a4610 0x1A4610, 304 bytes */
void FUN_001a4610(int mode)
{
    g_36e100 = mode;
    switch (mode) {
    case 0:
    case 2:
        g_9eb7e8 = g_125f080;
        g_9eb7d8 = g_9eb7e8 + 0x300000;
        g_1c0a478 = (__int128 *)(g_9eb7d8 + 0x200000);
        g_1c0a468 = (__int128 *)((char *)g_1c0a478 + 0x80000);
        g_1c0a488 = (__int128 *)((char *)g_1c0a468 + 0x80000);
        g_1c0a490 = (int)((char *)g_1c0a488 + 0x100000);
        g_9eb7c0 = (char *)g_1c0a490 + 0x100000;
        FUN_002fd030();
        break;
    case 1:
        g_1c0a490 = (int)g_125f080;
        g_1c0a488 = (__int128 *)((char *)g_1c0a490 + 0xA0200);
        g_menuCtx = (MenuCtx *)((char *)g_1c0a488 + 0xA0200);
        g_9eb7f0 = (char *)g_menuCtx + 0x10000;
        g_9eb7e0 = g_9eb7f0 + 0x300000;
        FUN_001a45a0();
        FUN_001272d8(g_menuCtx, 0, 0xE30);
        break;
    }
}
