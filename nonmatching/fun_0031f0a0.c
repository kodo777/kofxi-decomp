/* NON-MATCHING best attempt: best 85.7%: target hoists li a1=0x6c00/a2=-1 to top of function (before first stores), ours loads them later; tried t=(int)(128*f) placement (start/after a48/after a50), a58/a5c order, local consts; fp mul placement after a48 best */
#include "symbols.h"

extern __int128 g_1da2a20, g_1da2a80;
extern long g_1da2a30, g_1da2a38;
extern int g_1da2a40, g_1da2a44, g_1da2a48, g_1da2a4c, g_1da2a50, g_1da2a54, g_1da2a58, g_1da2a5c;
extern int g_1da2a60, g_1da2a64, g_1da2a68, g_1da2a6c, g_1da2a70, g_1da2a74, g_1da2a78, g_1da2a7c;

/* FUN_0031f0a0 0x31F0A0, 336 bytes */
void FUN_0031f0a0(float f)
{
    int t;
    g_1da2a20 = 0;
    *(int *)&g_1da2a20 = 0x10000005;
    g_1da2a30 = 0x4023400000008001L;
    g_1da2a38 = 0x5151;
    g_1da2a40 = 0;
    g_1da2a44 = 0;
    g_1da2a48 = 0;
    t = (int)(128.0f * f);
    g_1da2a50 = 0x6c00;
    g_1da2a54 = 0x7200;
    g_1da2a58 = -1;
    g_1da2a5c = 0;
    g_1da2a60 = 0;
    g_1da2a64 = 0;
    g_1da2a68 = 0;
    g_1da2a70 = 0x9400;
    g_1da2a4c = t;
    g_1da2a6c = t;
    g_1da2a74 = 0x8e00;
    g_1da2a78 = -1;
    g_1da2a7c = 0;
    g_1da2a80 = 0;
    *(int *)&g_1da2a80 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1da2a20);
    while (g_1000a000 & 0x100) {
    }
}
