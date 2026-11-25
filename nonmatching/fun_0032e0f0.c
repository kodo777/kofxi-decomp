/* NON-MATCHING best attempt: best 76.1%: sequential packet writes through a pointer (long long *p; *p++ = ... x12, then int *q = (int*)p; *q++ = ...) keep the base in a register like the target (was 53.1% with char* b + offsets, which folds); left: base gets v1 not t4, q becomes a second base (v1+0x60) where target uses one, stack-arg load order/regs, and a1*16+0x7000-0x8000 folds to -0x1000 (target keeps addiu 0x7000 then -0x8000). Tried: opt_propagation off pragma (52.6%, reloads stack args), one int *p with p+=2 for the dwords (65.3% with y hoisted, 71.2% with y per-branch); next try one pointer of a struct/union type, or a temp for (a1*16+0x7000) only in the true branch */
#include "symbols.h"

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
    while (*(volatile unsigned int *)0x1000a000 & 0x100)
        ;
}
