/* NON-MATCHING best attempt: best 76.1% (saved attempt kept). This round: #define P ((long long*)g_1dde510) array macro + opt_foldconstants off like matched sibling 0x20bbd0 (32.0%: array global gives %hi(sym+off) per store, so the base must be a pointer local); local long long *p with p[i] / ((int*)p)[i] + foldconstants off (67.1%, base v0, stack args a8-a11 reloaded for the second block where target loads once and keeps them in t0/a0/v1/v0); saved p++/q++ shape + 'y = a1*16+0x7000; y -= 0x8000;' split as in matched 0x31eb30 (73.7%, 632 vs 612 bytes, base v1 not t4). Next: keep a8..a11 in locals loaded once at the top, or a struct type for the packet */
#include "symbols.h"
#include "ee_hw.h"

extern char g_1dde510[];
extern __int128 g_1dde500;
extern __int128 g_1dde5d0;

/* FUN_0032e0f0 0x32E0F0, 624 bytes */
void FUN_0032e0f0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11)
{
    long long *p = (long long *)g_1dde510;
    int *q;
    int y;
    *p++ = 0x1000000000000004LL;
    *p++ = 14;
    *p++ = 0;
    *p++ = 0x3f;
    *p++ = 0x2007d00665423480LL;
    *p++ = 6;
    *p++ = 0x60;
    *p++ = 20;
    *p++ = 5;
    *p++ = 8;
    *p++ = 0x60ab400000008001LL;
    *p++ = 0x513513LL;
    q = (int *)p;
    *q++ = a4;
    *q++ = a5;
    *q++ = 0;
    *q++ = 0;
    *q++ = a8;
    *q++ = a9;
    *q++ = a10;
    *q++ = a11;
    *q++ = a0 * 16 + 0x6c00;
    if (g_9cb280) {
        y = (((a1 * 16 + 0x7000 - 0x8000) * 0x1c0) / 480 + 0x8000) & -16;
    } else {
        y = a1 * 16 + 0x7000;
    }
    *q++ = y;
    *q++ = -0x57cd;
    *q++ = 0;
    *q++ = a6;
    *q++ = a7;
    *q++ = 0;
    *q++ = 0;
    *q++ = a8;
    *q++ = a9;
    *q++ = a10;
    *q++ = a11;
    *q++ = a2 * 16 + 0x6c00;
    if (g_9cb280) {
        y = (((a3 * 16 + 0x7000 - 0x8000) * 0x1c0) / 480 + 0x8000) & -16;
    } else {
        y = a3 * 16 + 0x7000;
    }
    *q++ = y;
    *q++ = -0x57cd;
    *q++ = 0;
    g_1dde500 = 0;
    *(int *)&g_1dde500 = 0x1000000c;
    g_1dde5d0 = 0;
    *(int *)&g_1dde5d0 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1dde500);
    while (EE_HW_R32(D2_CHCR) & 0x100)
        ;
}
