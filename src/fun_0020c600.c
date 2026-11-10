#include "symbols.h"

extern void FUN_0020c440();
extern void FUN_0010cee0();
extern void FUN_00102810();

/* FUN_0020c600 0x20C600, 352 bytes */
void FUN_0020c600(int arg)
{
    int i;
    int n;
    int d;
    unsigned char *q;
    __int128 *p;

    i = 0;
    if (g_1c0a450[0] != 0) {
        q = g_1c0a450;
        do {
            FUN_0020c440(i, *q);
            q++;
            i++;
        } while (*q != 0);
    }
    if (arg == 0) {
        p = g_1c0a478;
        d = (int)g_1c0a470 - (int)p;
        *p = 0;
        n = d / 16;
        *(int *)p = n + 0x0FFFFFFF;
        g_1c0a478[n] = 0;
        *(int *)&g_1c0a478[n] = 0x70000000;
        FUN_0010cee0(0, n * 16, p);
        FUN_00102810(g_9be688, g_1c0a478);
    } else {
        p = g_1c0a468;
        d = (int)g_1c0a460 - (int)p;
        *p = 0;
        n = d / 16;
        *(int *)p = n + 0x0FFFFFFF;
        g_1c0a468[n] = 0;
        *(int *)&g_1c0a468[n] = 0x70000000;
        FUN_0010cee0(0, n * 16, p);
        FUN_00102810(g_9be688, g_1c0a468);
    }
}
