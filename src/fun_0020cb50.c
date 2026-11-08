#include "symbols.h"

extern void FUN_0020c760();
extern void FUN_0010cee0();
extern void FUN_00102810();

/* FUN_0020cb50 0x20CB50, 240 bytes */
void FUN_0020cb50(int a, int b, unsigned short *list)
{
    int n;
    __int128 *p;
    int base = (int)&g_700000c0;
    g_1c0a488 = (__int128 *)base;
    g_1c0a480 = (__int128 *)(base + 16);
    if (*list != 0xffff) {
        do {
            FUN_0020c760(a, b, *list);
            list++;
            a += 16;
        } while (*list != 0xffff);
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
