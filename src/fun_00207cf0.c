#define g_1dc0370 g_1dc0370_symbols_h
#include "symbols.h"
#undef g_1dc0370
extern int g_1dc0370;   /* a plain int here (not volatile, not a pointer): the target sign-extends the value it just stored */

#define W(n) (((int *)g_1dc0370)[n])

/* FUN_00207cf0 0x207CF0, 544 bytes */
void FUN_00207cf0(short *a, short *b, unsigned char c, unsigned char d, unsigned char e, unsigned char f)
{
    int i;

    g_1dc0370 = (int)g_700000d0;
    ((long *)g_1dc0370)[0] = (unsigned __int128)0x8026400000008001UL;
    ((long *)g_1dc0370)[1] = 0x51515151;
    g_1dc0370 = *(volatile int *)&g_1dc0370 + 16;
    for (i = 0; i < 4; i++) {
        W(0) = c;
        W(1) = d;
        W(2) = e;
        W(3) = f;
        g_1dc0370 += 16;
        W(0) = *a * 16 + 0x6c00;
        W(1) = g_9cb280 ? (int)(*b * 16 + 0x7100 - 0x8000u) * 448 / 480 + 0x8000 : *b * 16 + 0x7100;
        W(2) = -22477;
        W(3) = 0;
        g_1dc0370 += 16;
        a++;
        b++;
    }
    g_700000c0 = 0;
    *(int *)&g_700000c0 = 0x10000009;
    g_70000160 = 0;
    *(int *)&g_70000160 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_700000c0);
    while (g_1000a000 & 0x100)
        ;
}
