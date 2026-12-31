#define g_1dc0370 g_1dc0370_symbols_h
#include "symbols.h"
#undef g_1dc0370
extern int g_1dc0370;   /* a plain int here, as in FUN_00207cf0: the target sign-extends the value it just stored */

#define W(n) (((int *)g_1dc0370)[n])

/* gfx_drawFadeQuad 0x31e820, 512 bytes */
/* desc: Draws the full-screen quad with the four corner colours set by gfx_setFadeColors and waits for the transfer. */
void gfx_drawFadeQuad(void)
{
    int i;

    g_1dc0370 = (int)g_700000d0;
    ((long *)g_1dc0370)[0] = (unsigned __int128)0x8026400000008001UL;
    ((long *)g_1dc0370)[1] = 0x51515151;
    g_1dc0370 = *(volatile int *)&g_1dc0370 + 16;
    for (i = 0; i < 4; i++) {
        int c = (&g_1da2a00)[i];
        int r = (c & 0xff0000) >> 16;
        int g = (c & 0xff00) >> 8;
        int b = c & 0xff;
        int x = (i & 1) ? 0x280 : 0;
        int y = (i > 1) ? 0x1c0 : 0;

        W(0) = r;
        W(1) = g;
        W(2) = b;
        W(3) = 0x80;
        g_1dc0370 += 16;
        W(0) = x * 16 + 0x6c00;
        W(1) = y * 16 + 0x7200;
        W(2) = 0;
        W(3) = 0;
        g_1dc0370 += 16;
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
