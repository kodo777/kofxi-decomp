#include "symbols.h"
extern void FUN_002fd030(void);
#include "menuctx.h"

extern int g_36e100;
extern char g_125f080[];
extern char *g_9eb7e8;
extern char *g_9eb7c0;
extern char *g_9eb7e0;
extern char *g_9eb7f0;

/* sys_setMemoryLayout 0x1A4610, 304 bytes */
/* desc: Carves the base heap pointer into mode-dependent sub-buffers (modes 0/2 vs 1) and initialises the menu context. */
void sys_setMemoryLayout(int mode)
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
        gfx_initMenuLoadImages();
        FUN_001272d8(g_menuCtx, 0, 0xE30);
        break;
    }
}
