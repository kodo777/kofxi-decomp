/* NON-MATCHING best attempt: best 99.0%: addu operand order (v0,a1 vs a1,v0) and lui/lw order of g_9be688 vs g_1c0a490 in FUN_00102810 call; tried volatile casts, temp order, operand swap */
#include "symbols.h"

extern volatile int g_1cb0c30; /* 0x1CB0C30 */
extern void FUN_0020c0f0();

#define BUF (*(volatile int *)&g_1c0a490)

/* FUN_003012f0 0x3012F0, 176 bytes */
void FUN_003012f0(void)
{
    __int128 *p;
    char *q;
    int a;
    p = (__int128 *)BUF;
    *p = 0;
    *(int *)p = g_1cb0c30 * 10 + 0x10000000;
    q = g_1cb0c30 * 160 + (char *)BUF;
    *(__int128 *)(q + 16) = 0;
    *(int *)(q + 16) = 0x70000000;
    FUN_0010cee0(0);
    p = (__int128 *)BUF;
    a = *(volatile int *)&g_9be688;
    FUN_00102810(a, p);
    while (g_1000a000 & 0x100) {
    }
    FUN_0020c0f0();
}
