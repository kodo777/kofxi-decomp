#include "symbols.h"

extern int g_1d11de0;
extern int g_1d11de4;
extern int g_1d11de8;
extern char g_1d32000[];
extern char g_1d32040[];
extern char g_1d32080[];
extern int g_1d320c0;
extern void clearTable_1d34520(void);
extern void FUN_0030a780(void);
extern void FUN_0030a7e0(void);
extern void FUN_0030a910(void);
extern void FUN_0030a620(int *a, int n, int mask);

/* FUN_0030aa00 0x30AA00, 320 bytes */
void FUN_0030aa00(int *p)
{
    clearTable_1d34520();
    if (g_1d34738 != -1 && g_1d11de0 == 0) {
        g_1d320c0 = (int)g_1d32000;
        FUN_0030a780();
        FUN_0030a620(p, *p, 1 << g_1d34738);
        FUN_0030a910();
    }
    if (g_1d34740 != -1 && g_1d11de4 == 0) {
        g_1d320c0 = (int)g_1d32040;
        FUN_0030a780();
        FUN_0030a620(p, *p, 1 << g_1d34740);
        FUN_0030a910();
    }
    if (g_1d34748 != -1 && g_1d11de8 == 0) {
        g_1d320c0 = (int)g_1d32080;
        FUN_0030a780();
        FUN_0030a620(p, *p, 1 << g_1d34748);
        FUN_0030a910();
    }
    FUN_0030a7e0();
}
