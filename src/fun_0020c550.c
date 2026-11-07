#include "symbols.h"

extern void FUN_0020c440();
extern void FUN_0010cee0();
extern void FUN_00102810();

/* FUN_0020c550 0x20C550, 176 bytes */
void FUN_0020c550(void)
{
    int i;
    int n;
    __int128 *p;
    for (i = 0; i < 3; i++) {
        FUN_0020c440(i, i + 1);
    }
    p = g_1c0a488;
    *p = 0;
    n = g_1c0a480 - p;
    *(int *)p = n + 0x0FFFFFFF;
    g_1c0a488[n] = 0;
    *(int *)&g_1c0a488[n] = 0x70000000;
    FUN_0010cee0(0, n * 16, p);
    FUN_00102810(g_9be688, g_1c0a488);
}
