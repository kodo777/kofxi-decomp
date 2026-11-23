/* NON-MATCHING best attempt: best 87.6%: FUN_001014c8 takes 8 args (..,0,0,8,2) - the old 4-arg hack prototype was wrong; clamp is a ternary r = (r > 255) ? 255 : r (gives target's bnez/b/move s2 shape; (r<256)?r:255 flips polarity); ORs as r | ((b<<16)|0x80000000|(g<<8)) and sr/15 | ((sb/15<<16)|(sg/15<<8)). Remaining: target adds tint (+tr/+tg/+tb) right before each clamp while ours hoists the adds; loop regs differ. Interleaving compute+clamp per channel was worse (65.4%). */
#include "symbols.h"

extern void FUN_001017f0(void *, void *);
extern void FUN_00101150(int, int);

/* FUN_0032dc80 0x32DC80, 608 bytes */
void FUN_0032dc80(unsigned short *pal, unsigned int tint)
{
    int sr, sg, sb;
    int i;
    int tg, tr, tb;
    int r, g, b;
    unsigned int c;
    unsigned short *src;
    unsigned int *dst;

    if (g_1da4780 != (int)pal || tint != g_1dcf398) {
        tr = (tint & 0xff0000) >> 16;
        tg = (tint & 0xff00) >> 8;
        tb = tint & 0xff;
        g_1dde4c0[0] = 0;
        sr = 0;
        sg = 0;
        sb = 0;
        src = pal + 1;
        dst = &g_1dde4c0[1];
        for (i = 1; i < 16; i++) {
            c = *src;
            r = ((c >> 10 & 0x1f) * 255) / 31 + tr;
            g = ((c >> 5 & 0x1f) * 255) / 31 + tg;
            b = ((c & 0x1f) * 255) / 31 + tb;
            r = (r > 255) ? 255 : r;
            g = (g > 255) ? 255 : g;
            b = (b > 255) ? 255 : b;
            sr += r;
            sb += b;
            sg += g;
            *dst = r | ((b << 16) | 0x80000000 | (g << 8));
            src++;
            dst++;
        }
        g_1dde4c0[0] = (sr / 15) | (((sb / 15) << 16) | ((sg / 15) << 8));
        FUN_001014c8(g_1dde700, 16000, 1, 0, 0, 0, 8, 2);
        FUN_0010cee0(0);
        FUN_001017f0(g_1dde700, g_1dde4c0);
        FUN_00101150(0, 0);
        g_1da4780 = (int)pal;
        g_1dcf398 = tint;
    }
}
